# docs/ index

| Path | Contents |
|---|---|
| [../.github/CONTRIBUTING.md](../.github/CONTRIBUTING.md) | Guide for human contributors: build from your own disc, pick a ticket, send a change |
| site/ | Project github.io page (CSS only, no game art); deployed by the manual `pages` workflow |
| HISTORY.md, archive/ | Session handoffs; dated older history and completed tickets |
| ownership.md | Full file lists for the CONTEXT.md Ownership rows |
| backlogs.html, *-backlog.js, matching-roadmap.js, tech-debt.js, backlog-workflow.md | Backlog board and ticket data (`tools/backlog.mjs`) |
| TECH_DEBT.md | Tech-debt notes |
| parallel-matching.md, matching-worker.md, scratch-lifecycle.md | Matching workflow, worker brief, scratch policy |
| matching-swarm.md | Orchestrator + matcher-subagent swarm: rules, lean worker profile, token ledger and evaluation |
| [matching/mwcc-findings.md](matching/mwcc-findings.md) | Public write-up: how MWCC 2.4.1 for PS2 behaves, with small examples (D50). Notes for m2c, decomp-permuter and objdiff, not filed there: [matching/mwcc-upstream-issues.md](matching/mwcc-upstream-issues.md) |
| matching/ | Matching write-ups: attempts schema, lessons, near-miss, twins, backends, benchmarks, struct-view results, PLW cleanup survey (plw-cleanup.md), readability pilot (readability.md) |
| matching-dashboard.*, hand-matches.json | Dashboard guide, contract, fixtures; hand-match data |
| cvs2-pro-survey.md | Survey of Capcom vs SNK 2 Pro patch: data vs code diff and plugin design |
| mechanics.md, chardata.md, assets.md | RE findings: game mechanics, character data, asset formats |
| hd-pipeline.md | HD art pipeline: coordinator, LAN workers, recipes, validation, review, two-Mac pilot (P132); recipe packs (P125) |
| plugins.md | Plugins: plugin.json format, install dir, launcher-managed enabled list, render scale and filter settings (P199), gameplay plugins (P147) |
| pro-rules.md | CvS2 PRO pack: every decoded code/data/AFS change with addresses, and how each runs in the native port (P147) |
| native-port.md | Native source port plan (P130): ILP32/wasm32 pointer decision and spike, PS2Recomp service map, asm library TU map |
| hd-art-gallery.md | HD art gallery in the dashboard app (`/gallery/`, page hd-gallery.html): export originals, where upscaled files go (P126/P127) |
| title-model-p78.md | Guest title mesh and material routing, flip-760 evidence, native comparison |
| title-fade-p79.md | Title fade timing, prior-frame fixture, legal text, and aligned comparison |
| title-projection-p81.md | Guest title projection and draw-state evidence, native visual placement result, remaining pixel gap |
| title-color-p82.md | Guest AMO vertex colors, GS title draw and sampler evidence, aligned RGB comparison |
| images/ | Diagrams and UI mockups |

Add new docs here with one line.
