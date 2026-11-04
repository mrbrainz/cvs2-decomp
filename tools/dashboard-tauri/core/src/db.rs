//! Read-only view of try/matching/matching.db (tools/match_db.py read paths). Never writes;
//! the connection is `mode=ro`, so WAL readers coexist with the live matching writers.
use crate::util::Obj;
use rusqlite::{params_from_iter, types::ValueRef, Connection, OpenFlags};
use serde_json::{json, Value};
use std::collections::{BTreeMap, HashSet};
use std::path::{Path, PathBuf};

pub const ATTEMPT_COLS: [&str; 15] = [
    "run_id", "session_id", "kind", "target", "owner", "tier", "model", "tokens_in", "tokens_out", "cost_usd", "wall_s",
    "diff_before", "diff_after", "outcome", "limitations",
];
/// LogCache keeps max_bytes // 300 rows (4 MiB window).
pub const ATTEMPT_WINDOW: usize = 4 * 1024 * 1024 / 300;

pub const PIPELINE_STATES: [&str; 12] = [
    "open", "all", "candidate", "parked", "available", "claimed", "running", "submitted", "blocked", "rejected", "integrated",
    "excluded",
];

#[derive(Clone, Debug)]
pub struct Store {
    pub dir: PathBuf,
    pub db: PathBuf,
}

impl Store {
    pub fn new(root: &Path) -> Store {
        let dir = root.join("try/matching");
        Store { db: dir.join("matching.db"), dir }
    }

    pub fn exists(&self) -> bool {
        self.db.is_file()
    }

    pub fn connect(&self) -> rusqlite::Result<Connection> {
        let con = Connection::open_with_flags(&self.db, OpenFlags::SQLITE_OPEN_READ_ONLY | OpenFlags::SQLITE_OPEN_NO_MUTEX)?;
        con.busy_timeout(std::time::Duration::from_secs(30))?;
        Ok(con)
    }
}

fn cell(r: ValueRef) -> Value {
    match r {
        ValueRef::Null | ValueRef::Blob(_) => Value::Null,
        ValueRef::Integer(i) => json!(i),
        ValueRef::Real(f) => crate::util::json_f(f),
        ValueRef::Text(t) => Value::String(String::from_utf8_lossy(t).into_owned()),
    }
}

fn parse(s: Option<String>) -> Option<Value> {
    s.and_then(|s| serde_json::from_str(&s).ok())
}

/// match_db.task_from_row for queued=1 targets, in target order.
pub fn load_tasks(store: &Store) -> anyhow::Result<Vec<(String, Value)>> {
    if !store.exists() {
        anyhow::bail!("matching store missing");
    }
    let con = store.connect()?;
    let mut st = con.prepare(
        "SELECT target,status,owner,token,worker_pid,commit_sha,phase_json,history_json,extra_json \
         FROM targets WHERE queued=1 ORDER BY target",
    )?;
    let rows = st.query_map([], |r| {
        let target: String = r.get(0)?;
        let extra: Option<String> = r.get(8)?;
        let extra = parse(extra).unwrap_or_else(|| json!({}));
        let mut t = Obj::new();
        if let Some(o) = extra.as_object() {
            for (k, v) in o {
                if !k.starts_with('_') {
                    t.insert(k.clone(), v.clone());
                }
            }
        }
        t.insert("status".into(), cell(r.get_ref(1)?));
        let hist: String = r.get(7)?;
        t.insert("history".into(), serde_json::from_str(&hist).unwrap_or(json!([])));
        for (key, idx) in [("owner", 2), ("token", 3), ("worker_pid", 4), ("commit", 5)] {
            let v = cell(r.get_ref(idx)?);
            if !v.is_null() {
                t.insert(key.into(), v);
            }
        }
        let phase: Option<String> = r.get(6)?;
        if let Some(p) = parse(phase) {
            t.insert("phase".into(), p);
        }
        if let Some(nulls) = extra.get("_null").and_then(Value::as_array) {
            for k in nulls.iter().filter_map(Value::as_str) {
                t.entry(k.to_string()).or_insert(Value::Null);
            }
        }
        Ok((target, Value::Object(t)))
    })?;
    Ok(rows.collect::<Result<_, _>>()?)
}

/// match_db.attempts_since(path, 0): attempts.jsonl-shaped rows in insertion order.
pub fn attempts(store: &Store) -> anyhow::Result<Vec<Value>> {
    if !store.exists() {
        return Ok(vec![]);
    }
    let con = store.connect()?;
    let sql = format!(
        "SELECT rowid,attempt_id,created_at,extra_json,{} FROM attempts ORDER BY rowid",
        ATTEMPT_COLS.join(",")
    );
    let mut st = con.prepare(&sql)?;
    let rows = st.query_map([], |r| {
        let extra = parse(r.get::<_, Option<String>>(3)?).unwrap_or_else(|| json!({}));
        let mut extra = extra.as_object().cloned().unwrap_or_default();
        let keys = extra.remove("_keys");
        let mut row = Obj::new();
        for (i, c) in ATTEMPT_COLS.iter().enumerate() {
            if *c == "session_id" {
                continue;
            }
            let v = cell(r.get_ref(4 + i)?);
            let present = match &keys {
                Some(Value::Array(k)) => k.iter().any(|x| x.as_str() == Some(c)),
                _ => !v.is_null(),
            };
            if present {
                row.insert((*c).into(), v);
            }
        }
        for (k, v) in extra {
            row.insert(k, v);
        }
        row.insert("attempt_id".into(), cell(r.get_ref(1)?));
        row.insert("time".into(), cell(r.get_ref(2)?));
        row.insert("session".into(), cell(r.get_ref(4 + 1)?));
        Ok(Value::Object(row))
    })?;
    Ok(rows.collect::<Result<_, _>>()?)
}

/// match_db.ladder_load: (target, record) pairs in SQL order.
pub fn ladder_load(store: &Store, targets: Option<&HashSet<String>>) -> anyhow::Result<Vec<(String, Value)>> {
    if !store.exists() {
        return Ok(vec![]);
    }
    let con = store.connect()?;
    let mut st = con.prepare(
        "SELECT target,tiers_json,sent_fps_json,extra_json FROM targets \
         WHERE tiers_json IS NOT NULL OR extra_json LIKE '%\"_ladder\"%'",
    )?;
    let rows = st.query_map([], |r| {
        Ok((r.get::<_, String>(0)?, r.get::<_, Option<String>>(1)?, r.get::<_, Option<String>>(2)?, r.get::<_, Option<String>>(3)?))
    })?;
    let mut out = vec![];
    for row in rows {
        let (target, tiers, sent, extra) = row?;
        if targets.map_or(false, |t| !t.contains(&target)) {
            continue;
        }
        let extra = parse(extra).unwrap_or_else(|| json!({}));
        let ex = extra.get("_ladder").cloned().unwrap_or_else(|| json!({}));
        let get = |k: &str| ex.get(k).cloned().unwrap_or(Value::Null);
        let mut rec = Obj::new();
        rec.insert("target".into(), json!(target));
        rec.insert("best".into(), get("best"));
        rec.insert("best_score".into(), get("best_score"));
        rec.insert("tiers".into(), parse(tiers).unwrap_or_else(|| json!({})));
        rec.insert("sent".into(), parse(sent).unwrap_or_else(|| json!([])));
        rec.insert("gate".into(), get("gate"));
        rec.insert("done".into(), ex.get("done").cloned().unwrap_or(json!(false)));
        rec.insert("current".into(), get("current"));
        if let Some(o) = ex.as_object() {
            for (k, v) in o {
                if !["best", "best_score", "gate", "done", "current"].contains(&k.as_str()) {
                    rec.insert(k.clone(), v.clone());
                }
            }
        }
        out.push((target, Value::Object(rec)));
    }
    Ok(out)
}

pub fn ladder_recent(store: &Store, limit: i64) -> anyhow::Result<Vec<String>> {
    if !store.exists() {
        return Ok(vec![]);
    }
    let con = store.connect()?;
    let mut st = con.prepare("SELECT target FROM targets WHERE tiers_json IS NOT NULL ORDER BY updated_at DESC, target LIMIT ?")?;
    let rows = st.query_map([limit], |r| r.get::<_, String>(0))?;
    Ok(rows.collect::<Result<_, _>>()?)
}

/// match_db.runs_list: newest first, settings/summary parsed.
pub fn runs_list(store: &Store, purpose: Option<&str>, limit: i64) -> anyhow::Result<Vec<Value>> {
    if !store.exists() {
        return Ok(vec![]);
    }
    let con = store.connect()?;
    let mut sql = String::from(
        "SELECT run_id,purpose,owner,pid,status,settings_json,summary_json,started_at,finished_at,stop_reason FROM runs WHERE 1=1",
    );
    let mut args: Vec<String> = vec![];
    if let Some(p) = purpose {
        sql += " AND purpose=?";
        args.push(p.into());
    }
    sql += " ORDER BY rowid DESC LIMIT ?";
    args.push(limit.to_string());
    let mut st = con.prepare(&sql)?;
    let mut rows = st.query(params_from_iter(args.iter().enumerate().map(|(i, a)| {
        if i + 1 == args.len() {
            rusqlite::types::Value::Integer(a.parse().unwrap_or(20))
        } else {
            rusqlite::types::Value::Text(a.clone())
        }
    })))?;
    let mut out = vec![];
    while let Some(r) = rows.next()? {
        let mut d = Obj::new();
        for (i, name) in ["run_id", "purpose", "owner", "pid", "status"].iter().enumerate() {
            d.insert((*name).into(), cell(r.get_ref(i)?));
        }
        let settings = parse(r.get::<_, Option<String>>(5)?).unwrap_or_else(|| json!({}));
        let summary = parse(r.get::<_, Option<String>>(6)?).unwrap_or(Value::Null);
        d.insert("started_at".into(), cell(r.get_ref(7)?));
        d.insert("finished_at".into(), cell(r.get_ref(8)?));
        d.insert("stop_reason".into(), cell(r.get_ref(9)?));
        d.insert("settings".into(), settings);
        d.insert("summary".into(), summary);
        out.push(Value::Object(d));
    }
    Ok(out)
}

pub fn meta_get(store: &Store, key: &str) -> Option<String> {
    if !store.exists() {
        return None;
    }
    store.connect().ok()?.query_row("SELECT value FROM meta WHERE key=?", [key], |r| r.get(0)).ok()
}

pub struct PipelineRows {
    pub total: i64,
    pub counts: BTreeMap<String, i64>,
    pub rows: Vec<Value>,
}

/// match_db.pipeline_rows. `limit` None = all rows.
pub fn pipeline_rows(store: &Store, q: &str, status: &str, tu: &str, sort: &str, limit: Option<i64>) -> anyhow::Result<PipelineRows> {
    if !store.exists() {
        return Ok(PipelineRows { total: 0, counts: BTreeMap::new(), rows: vec![] });
    }
    let con = store.connect()?;
    let base = "(queued=1 OR tiers_json IS NOT NULL)";
    let mut counts = BTreeMap::new();
    {
        let mut st = con.prepare(&format!("SELECT status,COUNT(*) FROM targets WHERE {base} GROUP BY status"))?;
        for r in st.query_map([], |r| Ok((r.get::<_, String>(0)?, r.get::<_, i64>(1)?)))? {
            let (k, v) = r?;
            counts.insert(k, v);
        }
    }
    let mut wh = vec![base.to_string()];
    let mut args: Vec<String> = vec![];
    match status {
        "open" => wh.push("status NOT IN ('integrated','excluded')".into()),
        "candidate" => wh.push("best_diff=0 AND status!='integrated'".into()),
        "parked" => wh.push("parked_reason IS NOT NULL".into()),
        "all" | "" => {}
        s => {
            wh.push("status=?".into());
            args.push(s.into());
        }
    }
    if !tu.is_empty() {
        wh.push("tu=?".into());
        args.push(tu.into());
    }
    if !q.is_empty() {
        wh.push("(target LIKE ? ESCAPE '\\' OR COALESCE(owner,'') LIKE ? ESCAPE '\\')".into());
        let like = format!("%{}%", q.replace('\\', "\\\\").replace('%', "\\%").replace('_', "\\_"));
        args.push(like.clone());
        args.push(like);
    }
    let w = wh.join(" AND ");
    let total: i64 = con.query_row(&format!("SELECT COUNT(*) FROM targets WHERE {w}"), params_from_iter(args.iter()), |r| r.get(0))?;
    let order = match sort {
        "name" => "target",
        "near" => "CASE WHEN best_diff>0 THEN 0 ELSE 1 END, best_diff, target",
        _ => "CASE WHEN status IN ('claimed','running') OR json_extract(extra_json,'$._ladder.current') IS NOT NULL THEN 0 WHEN best_diff=0 AND status!='integrated' THEN 1 \
               WHEN best_diff>0 THEN 2 ELSE 3 END, COALESCE(best_diff,1e9), target",
    };
    let mut sql = format!(
        "SELECT target,tu,fn,status,owner,heartbeat_at,best_diff,parked_reason,tiers_json,extra_json,\
         integration_failed_json,commit_sha FROM targets WHERE {w} ORDER BY {order}"
    );
    if let Some(l) = limit {
        sql += &format!(" LIMIT {l}");
    }
    let names = ["target", "tu", "fn", "status", "owner", "heartbeat_at", "best_diff", "parked_reason", "tiers_json", "extra_json", "integration_failed_json", "commit_sha"];
    let mut st = con.prepare(&sql)?;
    let mut rows = st.query(params_from_iter(args.iter()))?;
    let mut out = vec![];
    while let Some(r) = rows.next()? {
        let mut d = Obj::new();
        for (i, n) in names.iter().enumerate() {
            d.insert((*n).into(), cell(r.get_ref(i)?));
        }
        out.push(Value::Object(d));
    }
    Ok(PipelineRows { total, counts, rows: out })
}

/// match_db.attempt_stages: {target: {stage: lowest diff_after or None}}.
pub fn attempt_stages(store: &Store, targets: &[String]) -> anyhow::Result<BTreeMap<String, BTreeMap<String, Option<i64>>>> {
    let mut out: BTreeMap<String, BTreeMap<String, Option<i64>>> = BTreeMap::new();
    if !store.exists() || targets.is_empty() {
        return Ok(out);
    }
    let con = store.connect()?;
    for chunk in targets.chunks(500) {
        let marks = vec!["?"; chunk.len()].join(",");
        let sql = format!("SELECT target,kind,tier,diff_after FROM attempts WHERE target IN ({marks}) AND kind IN ('cpu','call')");
        let mut st = con.prepare(&sql)?;
        let mut rows = st.query(params_from_iter(chunk.iter()))?;
        while let Some(r) = rows.next()? {
            let target: String = r.get(0)?;
            let kind: String = r.get(1)?;
            let tier: Option<String> = r.get(2)?;
            let stage = if kind == "call" {
                Some("t4")
            } else {
                match tier.as_deref() {
                    Some("tier0") => Some("t0"),
                    Some("twin-repair") => Some("t1"),
                    Some("cpu-repair") => Some("t2"),
                    Some("permuter") => Some("t3"),
                    _ => None,
                }
            };
            let Some(stage) = stage else { continue };
            let d = cell(r.get_ref(3)?);
            let score: Option<i64> = match &d {
                Value::String(s) if s == "MATCH" => Some(0),
                Value::String(s) => s.strip_prefix("diff=").filter(|x| !x.is_empty() && x.chars().all(|c| c.is_ascii_digit())).and_then(|x| x.parse().ok()),
                Value::Number(n) if n.as_f64() == Some(0.0) => Some(0),
                Value::Number(n) => n.as_i64(),
                _ => None,
            };
            let cur = out.entry(target).or_default();
            match cur.get(stage) {
                None => {
                    cur.insert(stage.into(), score);
                }
                Some(existing) => {
                    if score.is_some() && (existing.is_none() || score < *existing) {
                        cur.insert(stage.into(), score);
                    }
                }
            }
        }
    }
    Ok(out)
}
