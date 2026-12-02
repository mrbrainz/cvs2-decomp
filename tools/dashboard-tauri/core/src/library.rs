//! Game vs library classification: reads config/library_tus.txt, the one list every tool shares
//! (Python: tools/library.py). Keep no copy of it here; tools/test_library.py fails on one.
use regex::Regex;
use std::collections::BTreeSet;
use std::path::Path;

pub const FILE: &str = "config/library_tus.txt";

pub struct Library {
    tus: BTreeSet<String>,
    fns: Option<Regex>,
}

impl Library {
    /// Parse <root>/config/library_tus.txt: TU names, one per line; "fn REGEX" lines match function
    /// names at their start; "#" starts a comment. A missing or unreadable file classes everything as game,
    /// which shows as library TUs counted in the game totals.
    pub fn load(root: &Path) -> Library {
        Library::parse(&std::fs::read_to_string(root.join(FILE)).unwrap_or_default())
    }

    pub fn parse(text: &str) -> Library {
        let (mut tus, mut fns) = (BTreeSet::new(), vec![]);
        for line in text.lines() {
            let line = line.split('#').next().unwrap_or("").trim();
            if let Some(f) = line.strip_prefix("fn ") {
                fns.push(format!("(?:{})", f.trim()));
            } else if !line.is_empty() {
                tus.insert(line.to_string());
            }
        }
        let fns = (!fns.is_empty()).then(|| Regex::new(&format!("^(?:{})", fns.join("|"))).ok()).flatten();
        Library { tus, fns }
    }

    /// src/<tu>.c is library code.
    pub fn tu(&self, tu: &str) -> bool {
        self.tus.contains(tu)
    }

    /// A function name that is library code wherever it sits (mixed TUs such as svm, adns).
    pub fn function(&self, name: &str) -> bool {
        self.fns.as_ref().map_or(false, |r| r.is_match(name))
    }

    /// The file has "fn" lines, so mixed TUs split per function.
    pub fn has_functions(&self) -> bool {
        self.fns.is_some()
    }

    /// Either the TU or the function is library code.
    pub fn target(&self, tu: &str, name: &str) -> bool {
        self.tu(tu) || self.function(name)
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parses_names_functions_and_comments() {
        let lib = Library::parse("# head\nadx_1 # trailing\n\nsprint\nfn SVM_|_?sce[A-Z_]\n");
        assert!(lib.tu("adx_1") && lib.tu("sprint") && !lib.tu("adx") && !lib.tu("game_tu"));
        assert!(lib.function("SVM_Init") && lib.function("_sceGsFoo") && !lib.function("scene_draw"));
        assert!(lib.target("game", "sceCdRead") && !lib.target("game", "pl_move"));
    }

    #[test]
    fn repo_file_matches_python_reader() {
        let root = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../..");
        let lib = Library::load(&root);
        assert!(lib.tu("sprint") && lib.tu("crt0") && !lib.tu("pl_2BD270"), "config/library_tus.txt not read");
    }
}
