//! Native read-only backend for the CVS2 matching dashboard (R148).
//! Same payload shapes as tools/match_dashboard*.py; `server::handle` is the single router used by
//! the loopback HTTP mode and the Tauri custom protocol, so the unmodified pages work in both.
pub mod backlog;
pub mod contract;
pub mod control;
pub mod cvs2_contract;
pub mod db;
pub mod errlog;
pub mod fingerprint;
pub mod gallery;
pub mod hdpipe;
pub mod http;
pub mod library;
pub mod pipeline;
pub mod progress;
pub mod runtime;
pub mod server;
pub mod snapshot;
pub mod telemetry;
pub mod util;
