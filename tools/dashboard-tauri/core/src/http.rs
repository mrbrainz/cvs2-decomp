//! Loopback-only HTTP mode (same router as the Tauri protocol). Mirrors match_dashboard.py's Handler:
//! refuses foreign Host names (DNS rebinding) and cross-site Origins, no CORS.
use crate::server::{handle, Mode, Response};
use std::io::{BufRead, BufReader, Read, Write};
use std::net::{SocketAddr, TcpListener, TcpStream};
use std::sync::Arc;

fn reason(code: u16) -> &'static str {
    match code {
        200 => "OK",
        204 => "No Content",
        202 => "Accepted",
        308 => "Permanent Redirect",
        400 => "Bad Request",
        403 => "Forbidden",
        404 => "Not Found",
        409 => "Conflict",
        500 => "Internal Server Error",
        501 => "Not Implemented",
        502 => "Bad Gateway",
        503 => "Service Unavailable",
        _ => "OK",
    }
}

fn write_response(s: &mut TcpStream, r: &Response, head_only: bool) -> std::io::Result<()> {
    let mut h = format!("HTTP/1.1 {} {}\r\nContent-Type: {}\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\n", r.status, reason(r.status), r.content_type);
    h += &format!("Content-Security-Policy: {}\r\nContent-Length: {}\r\nConnection: close\r\n", r.csp(), r.body.len());
    if let Some(l) = r.location {
        h += &format!("Location: {l}\r\n");
    }
    h += "\r\n";
    s.write_all(h.as_bytes())?;
    if !head_only {
        s.write_all(&r.body)?;
    }
    s.flush()
}

fn serve_one(mut stream: TcpStream, mode: &Mode, port: u16) -> std::io::Result<()> {
    stream.set_read_timeout(Some(std::time::Duration::from_secs(10)))?;
    let mut reader = BufReader::new(stream.try_clone()?);
    let mut line = String::new();
    reader.read_line(&mut line)?;
    let mut parts = line.split_whitespace();
    let (method, target) = (parts.next().unwrap_or("").to_string(), parts.next().unwrap_or("/").to_string());
    let (mut host, mut origin, mut length, mut ctype) = (None, None, 0usize, None);
    loop {
        let mut h = String::new();
        if reader.read_line(&mut h)? == 0 || h == "\r\n" || h == "\n" {
            break;
        }
        if let Some((k, v)) = h.split_once(':') {
            let v = v.trim().to_string();
            match k.to_ascii_lowercase().as_str() {
                "host" => host = Some(v),
                "origin" => origin = Some(v),
                "content-length" => length = v.parse().unwrap_or(0),
                "content-type" => ctype = Some(v),
                _ => {}
            }
        }
    }
    let allowed = [format!("127.0.0.1:{port}"), format!("localhost:{port}")];
    let origin_ok = origin.as_deref().map_or(true, |o| allowed.iter().any(|a| a == o.split("//").last().unwrap_or("")));
    let refuse = |need_origin: bool| host.as_deref().map_or(true, |h| !allowed.iter().any(|a| a == h)) || !origin_ok || (need_origin && origin.is_none());
    let empty = |code| Response { status: code, content_type: "text/plain", body: vec![], script_src: "'unsafe-inline'", location: None };
    let head_only = method == "HEAD";
    // Read before any refusal: closing a socket with unread data resets it, and the client may lose the answer.
    let mut body = vec![];
    if method == "POST" && (1..=1_000_000).contains(&length) {
        body = vec![0u8; length];
        reader.read_exact(&mut body).ok();
    }
    let resp = match method.as_str() {
        "GET" | "HEAD" if refuse(false) => empty(403),
        "GET" | "HEAD" => {
            let m = if head_only { "GET" } else { method.as_str() };
            std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| handle(mode, m, &target)))
                .unwrap_or_else(|_| Response { status: 503, content_type: "application/json", body: br#"{"error":"Panic"}"#.to_vec(), script_src: "'unsafe-inline'", location: None })
        }
        "POST" if refuse(true) => empty(403),
        "POST" => {
            crate::server::handle_with_body(mode, "POST", &target, ctype.as_deref(), &body)
        }
        _ => empty(501),
    };
    write_response(&mut stream, &resp, head_only)
}

/// Bind 127.0.0.1:port (port 0 = any free port; falls back to a free port when busy) and serve forever on threads.
pub fn serve(mode: Arc<Mode>, port: u16) -> std::io::Result<(SocketAddr, std::thread::JoinHandle<()>)> {
    let listener = TcpListener::bind(("127.0.0.1", port)).or_else(|_| TcpListener::bind(("127.0.0.1", 0)))?;
    let addr = listener.local_addr()?;
    let handle = std::thread::spawn(move || {
        for stream in listener.incoming().flatten() {
            let mode = mode.clone();
            std::thread::spawn(move || {
                let _ = serve_one(stream, &mode, addr.port());
            });
        }
    });
    Ok((addr, handle))
}
