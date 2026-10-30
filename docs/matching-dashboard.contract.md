# Portable dashboard data contract 1.0 (R43)

This is a portable boundary, validated offline. Since R45 both adapters emit it
on `GET /api/v1/snapshot` and `GET /api/v1/targets?id=` (see the dashboard guide);
the page still reads the legacy routes, which are unchanged.
No external tool integration, distribution or plugin support is claimed.

The executable field schema is `tools/match_dashboard_contract.py`: its `obj`
declarations list required fields first and optional fields second. All objects
are closed public allowlists; unexpected fields are rejected, never forwarded.
The wholly invented examples and invalid mutations are in
`docs/matching-dashboard.fixtures.json`. They contain no project/disc inventory.
Run `python3 -m unittest discover -s tools -p 'test_match_dashboard_contract.py'`.

## Envelope, identity and capabilities

Both documents require `contract_version: "1.0"`, `kind` (`snapshot` or
`target_detail`), `project`, offset-aware ISO `generated_at`, `capabilities` and
`panels`. Detail additionally requires `target_id`; snapshot must omit it.
Project requires stable `id`, display `name`, `platform` (public label), nullable
`revision`, IANA `timezone`, and `links` (possibly empty). Revision is opaque,
not necessarily Git; null means unknown. Links are `{label,url}` with public
HTTP(S) URLs, no credentials. Generation time is not measurement time.

Capabilities is a map from the following optional panel names to availability:
`progress`, `targets`, `attempts`, `workers`, `runs`, `events`, `evidence`.
Omitted capability means undeclared/unknown, never unsupported. Every declared
capability requires a same-name panel with matching state, and vice versa.
Panel fields: `state`, nullable `items`, `provenance`; optional `reason`,
`truncated` (boolean), `total` (count quantity). `total` counts rows before
truncation/filtering for that panel, not project functions. It cannot be below
returned row count. Producers must disclose truncation and filtering in
limitations; omitted total means unknown. Lists are at most 20,000 records.

| State | Required payload | Meaning |
|---|---|---|
| available | non-null value or items | Measured; 0 is a real zero, [] a real empty result |
| unsupported | null + reason | Producer does not implement this capability/measurement |
| unavailable | null + reason | Supported but currently inaccessible/failed |
| unknown | null + reason | Not established or not recorded |

Numeric quantities are `{state,value,reason?}` with these same rules. Values are
finite nonnegative numbers; counts are integers, excluding booleans. Optional
fields may be omitted when undeclared; explicit unsupported/unavailable/unknown
is preferred when the distinction matters. Null is allowed only where declared
(e.g. revision, time, source unit); there it means unknown. A zero denominator
means an empty known scope: show counts and **no percentage**, never divide by
zero. Unknown denominator also has no percentage; it does not hide a known
numerator. No coercion of strings, NaN, booleans or missing values to zero.

## Progress and target identity

Progress items are scopes `{id,label,meaning,metrics}`. Scopes are arbitrary
(e.g. engine, optional-code); neither game/library nor disjoint/additive scopes
are required. Never sum overlapping scopes without explicit producer meaning.
Metrics are `{id,label,unit,value,denominator,meaning,provenance}`. Unit is
`functions` or `bytes` and applies to **both** quantities. Numerator <= known
denominator. Metric IDs are unique within a scope and scope IDs within the
panel. Count metrics are inventories/subsets, not signed deltas or rates.
Signed pace/change belongs in a later explicit metric extension, not a negative
inventory. Byte progress requires measured byte evidence, never multiplication
of function counts by an assumed size. No synthetic denominator reconciliation.

Targets require `{id,name,source_unit,source,workflow,evidence}`; optional
`address`, `size_bytes`, `scores`, `links`. IDs are opaque, project-namespaced by
project.id, stable across rename, source move, rebuild and queue cycles. Producer
must persist a mapping if its upstream identifiers change. Duplicate names are
allowed. Source unit is an opaque stable unit ID (or null); never parse ID/name
as a filesystem path, TU/function pair or address. Addresses are optional text
quantities (include address space in meaning/display where needed); sizes are
byte counts. No assumption of ELF, ROM order or numeric addresses. Target detail's
available targets panel contains exactly its requested target. Not found is an
HTTP concern, not an empty successful detail pretending the target exists.

Source is `{state,provenance}` with `assembly`, `implemented`, `unknown`.
Implemented means a source definition exists according to the producer; it does
not assert object equality. Workflow is independent `{state,phase?,owner?,since?}`:
`idle`, `queued`, `working`, `submitted`, `verifying`, `integrating`, `integrated`,
`blocked`, `parked`, `excluded`, `unknown`. Phase is a public label, not a fixed
model/tier pipeline. Assembly can be working. Zero candidate diff can coexist
with assembly and submitted work. Integrated workflow is a recorded transition,
not proof of current source state or commit ancestry. No cross-state inference.

Evidence is an array of `{id,level,result,provenance,target_id?,commit?,links?}`.
Level is `source`, `candidate`, `object`, `full_build`, or `integration`; result
is `passed`, `failed`, `unknown`. These are independent statements, not a rank
that implicitly passes lower levels. A full build claim must identify its
measured revision/source and limitations; a commit string alone is not evidence
of byte equality. Empty evidence means no recorded evidence, not failed checks.
Old evidence remains dated at its own revision, never promoted to current HEAD.

## Scores, attempts and activity

Scores require `kind`, `unit`, `direction`, quantity `value`, `meaning`, `tool`,
and `provenance`. Meaning describes the comparator and what its number actually
measures. No implicit normalization or percentage conversion is allowed.

| Kind | Unit | Direction | Valid available value |
|---|---|---|---|
| line_diff | lines | lower | integer >=0, differing comparator lines |
| byte_diff | bytes | lower | integer >=0, differing bytes |
| similarity | percent | higher | finite 0..100, producer-defined similarity |
| custom | public unit label | lower/higher/none | finite >=0, meaning/tool required |

Only compare best/latest scores with the same kind/unit/direction/tool/meaning
and comparable revisions/inputs. A line diff of 0 is comparator success, not an
integration; similarity 100 is not automatically byte equality. Custom scores
must describe their range and zero in meaning; unsupported signed scores need a
future extension, not silent remapping. Unknown scores use an unknown quantity.

Attempts require `{id,target_id,kind,time,scores,provenance}`; optional run/worker
IDs, outcome, model, tier, cost, duration_s, tokens_in/out. Kind is call/cpu/summary/
other; summaries are not additional calls and must not double-count costs/tokens.
Cost is `{currency,amount}` (explicit currency, quantity); duration is seconds,
tokens counts. Unknown cost != free; partial sums must disclose unknown coverage.
Models/tiers/outcomes are opaque public labels, not required vendor features.

Workers require `{id,state,provenance}`, optional target/run IDs, owner,
heartbeat_at and workflow. State active/idle/stale/unknown is recorded activity;
heartbeat freshness never proves process death. Runs require `{id,kind,state,
provenance}`, optional started_at/ended_at, stop_reason, target_ids. State is
active/stopped/unknown; stopped needs upstream terminal evidence, not timeout.
Events require `{id,kind,time,provenance}`, optional target/run/worker IDs, message,
commit and evidence. Event kinds and run kinds are opaque labels. IDs within each
panel are unique and stable for deduplication. Times are offset-aware or null;
events/attempts are returned oldest to newest; producers disclose capped windows.
References may point outside a filtered/windowed panel, so validation does not
reject dangling references or infer nonexistent records. A detail response may
carry attempts/events without workers or runs. No lifecycle/control operations.

## Provenance, safety and validation

Every panel, metric, score and evidence carries provenance:
`{source,measured_at,revision,freshness,limitations,stale_after_s?}`. Source is a
public method label, never a private path. Measured time/revision may be null;
freshness is fresh/stale/unknown and must be unknown when time is unknown.
`stale_after_s` describes the producer policy if one exists; no global timeout is
invented. A consumer can age a measurement using that policy without changing
its measurement time. Fresh means recent observation, not verified correctness.
Empty limitations is explicit no recorded limitations; partial windows, missing
history, inventory disagreements, fallback data and build age must be stated.
Per-record provenance overrides no panel provenance: each remains its own claim.

Validation is structural and semantic, not a proof of truthful measurements.
`validate(document)` returns a deep-copied `{document,errors}`. Wrong version,
kind, project, envelope type/time or extra envelope fields raise `ContractError`:
keep the last good document and show a compatibility/data error. Invalid panel
records, metrics, scores, availability or extra fields reject **that panel**,
remove its capability and report a keyed error, preserving unrelated valid
panels. Consumers must display the error and retain/label any last-good panel as
stale; do not render a rejected panel as empty/zero or silently hide the failure.
The validator does not manage last-good UI state; that belongs to R46. It is not
wired into the legacy server in R43. `loads(payload)` performs strict JSON decoding and rejects duplicate
object keys and nonstandard NaN/Infinity before validation. Payload byte limits
belong at ingestion; the validator bounds arrays and public text (1,000 chars).

Producers must construct allowlisted public objects, sanitize free text, and
omit secrets **before** calling validation. No tokens/credentials, local absolute
paths, source/assembly/binary content, manifests, drafts, logs, command lines,
raw nested recovery data or private URL query secrets. The validator rejects
undeclared fields but cannot detect secrets disguised as a valid name/message.
Only user-approved public links/owners/model labels are publishable. Links must
never become automatic fetches or file reads; UI must escape all text and allow
only HTTP(S) navigation. Sanitization is not permission to export copyrighted
content. No real project records are included in the fixture.

## Version and HTTP compatibility policy

Version is an exact string, not a floating number. Only `1.0` is accepted; unknown
versions (including 1.1), fields, units and score combinations fail explicitly.
A future minor version may add fields/capabilities but needs explicit validator
support; changing meanings/removing fields requires a major version. Never
reinterpret a legacy unversioned response as v1 by guessing.

Current GET `/api/status?range=...&run=...`, `/api/target?name=TU/FN`, page and
launcher remain unchanged. Their existing shapes/filters/404 and loopback Host/
Origin checks remain authoritative. R43 adds no route, parameter or network IO.
When migration occurs, introduce explicit versioned GET routes (reserved design:
`/api/v1/snapshot`, `/api/v1/targets?id=<opaque URL-encoded ID>`), preserve legacy
routes until the bundled consumer migrates and compatibility tests pass; no
silent replacement. Unsupported requested version returns 406 JSON with supported
versions; malformed query 400, unknown target 404, unavailable envelope 503.
A supported envelope with isolated panel errors can return 200 and explicit
keyed errors; never label invalid data zero. Final route/error-envelope wiring
belongs to R44–R46. Retain GET-only, no-store, JSON content type, nosniff, same
origin/loopback guards and no arbitrary repository-file serving. Contract fields
alone do not relax those controls.

## Current assumption inventory and destination

Audit scope: current snapshot/detail helpers, progress/runs providers and every
renderer/filter in `matching-dashboard.html`; legacy lifecycle stays local.

| Current assumptions | Future owner |
|---|---|
| CVS2 title/eyebrow, PS2 SLUS identity, checkout-local help/launcher wording | Presentation configuration + project identity from CVS2 adapter |
| build/SLUS_202.46.elf, config/cvs2.yaml, ELF32 little endian, STT_FUNC, 0x100000..0x36B080, splat offsets +0xFFF80 | CVS2 inventory adapter; no generic ELF requirement |
| src/*.c, per-TU comments, INCLUDE_ASM regex/removals, LIB regex, crt0 uncounted, symbol/YAML disagreement | CVS2 inventory/provenance adapter; arbitrary scopes/metrics in presentation |
| game/library/whole ELF headline order, library dimming and kept-asm policy, function-only percentages | Presentation config choosing scope/metric IDs, explanations and emphasis |
| ROM/address ordering, required hex numeric addresses, TU grouping, target.split('/'), TU/FN query regex, function@address annotation IDs | CVS2 identity/source-unit mapping adapter; optional address/order/group presentation configuration |
| try/matching queue/attempt files, supervisor directories/run-name regex, hand-matches.json/STATUS.md, cached git subprocesses/.git paths | CVS2 read-only adapter; generic validator never opens these |
| Queue claimed/running/verified/integrated statuses, gate cycle, recovery/park clearing, phase stages, owner/model/tier and token accounting | CVS2 activity adapter maps independent workflow/evidence/attempts, preserving limitations |
| MATCH/diff=N parsing, zero candidate, smallest diff best/latest, 1..8 near band, diff-only sparks and nearest ranking | CVS2 score adapter retains raw line semantics; presentation config chooses compatible ranking/near band/chart labels |
| R29 hex run IDs, legacy group, call/cpu vs summary count rules, latest run/20 runs/200 attempts/300 timeline/50 task events/4MiB cap | CVS2 telemetry adapter, explicit window/count provenance; generic IDs opaque |
| USD-only spend, unknown coverage and known-zero CPU costs | Adapter quantities/currency + presentation formatting, never assume free |
| Europe/London today, 24 hourly pace, first-parent game INCLUDE_ASM patches, commit subject count regex | CVS2 history adapter computes named source evidence; project timezone/config selects calendar and presentation |
| 120-second heartbeat/log-age heuristic, active queue workers, stopped summary/done log, filesystem evidence presence | CVS2 activity/evidence adapter; reported freshness is not process liveness/build proof |
| Hand matched/close/functional, integrated/scratch scopes, legacy-unverified provenance, queue overlap | CVS2 annotation adapter as separate evidence; presentation config labels, no additive progress |
| Monolithic progress/activity/now/recent-match/tiers/counts shapes; gates/reasons/commits/evidence availability detail; fixed status badges/filter enums | Adapter converts legacy concepts; generic presentation selects declared panels/capabilities, independent states and metrics |
| Same-chart line-diff assumption; map matched/asm/queued/active/matched-today conflation and integration-date dot | Adapter emits separate source/workflow/evidence/events; presentation composes overlays without promoting candidate success |
| Fixed page tabs, stable keyed polling, storage/hash navigation, bounded map paint, reduced motion, light/dark palette, text alternatives | Reusable presentation behavior; project labels/scope choices in config, no contract requirement for a canvas |
| Loopback sockets/checkout hash/macOS launcher, read-only route guards, sanitized legacy allowlists | Local host implementation retained; no plugin/distribution extraction in R43 |

R44 must reconcile current source state and evidence without manufacturing byte
counts, addresses, build verification or IDs from display names. R45 will test a
second wholly synthetic producer; this fixture is contract acceptance only.


R84 local matching controls are an opt-in CVS2 adapter extension outside this
portable contract. They do not add lifecycle fields or operations to contract 1.0.
The generic JSON adapter exposes no local-run routes. Default matching behavior
remains read-only; see the dashboard guide for the loopback/session-token controls.

The CVS2-only seed action `/api/local-run/seed` shares the opt-in matching-control
guards. It adds fresh game targets to the local queue without model calls; it
is not a portable contract operation.
