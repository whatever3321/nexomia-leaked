use std::path::PathBuf;
use std::sync::Mutex;
use serde_json::{json, Value};
use tauri::{AppHandle, Manager, State};

const PROTOCOL_VERSION: &str = "2025-06-18";
const DEFAULT_PORT_FROM_FRONTEND: u16 = 1337;
const RSCRIPTS_KEY: &str = "rsc_live_<redacted>";
const UA_HUBS: &str = "Nexomia (+https://nexomia.win)";
const TOOL_NAME_UNKNOWN: &str = "<unknown>";

pub struct McpState {
    pub running: Mutex<bool>,
    pub port: Mutex<u16>,
    pub token: Mutex<Option<String>>,
    pub disabled: Mutex<Vec<String>>,
}

pub struct ToolDef {
    pub name: &'static str,
    pub description: &'static str,
    pub params: &'static [(&'static str, &'static str)],
}

pub const TOOLS_0x1402a6b70: &[ToolDef] = &[
    ToolDef {
        name: "list-clients",
        description: "List running Roblox clients with pid, user, session, game and memory info",
        params: &[],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Execute Lua source on a connected, injected Roblox client",
        params: &[("<unknown>", "Client process id from list-clients"), ("<unknown>", "Lua source to execute")],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Inject into running Roblox clients",
        params: &[],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Get game, place and session info for a client",
        params: &[("<unknown>", "Client process id, defaults to the playing client")],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Capture a live frame thumbnail of a Roblox window as a PNG image",
        params: &[("<unknown>", "Client process id, defaults to the first running client")],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Read recent Roblox console output",
        params: &[
            ("<unknown>", "Client process id, defaults to the first running client"),
            ("<unknown>", "Max lines to return, default 100, max 200"),
        ],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Terminate a Roblox client process by pid",
        params: &[("<unknown>", "Client process id from list-clients")],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Search script hubs for Lua scripts",
        params: &[
            ("<unknown>", "Search text"),
            ("<unknown>", "Subset of rscripts, scriptblox, robloxscripts, haxhell. Defaults to all."),
            ("<unknown>", "Max scripts to return, default 10, max 25"),
        ],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "List saved script ids and items",
        params: &[],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "<unknown>",
        params: &[
            ("<unknown>", "Numeric Roblox place id"),
            ("<unknown>", "Optional server job id or private link code"),
            ("<unknown>", "Optional vault account id, defaults to the active account"),
        ],
    },
    ToolDef {
        name: TOOL_NAME_UNKNOWN,
        description: "Open the Roblox app",
        params: &[],
    },
];

fn endpoint_urls(port: u16) -> (String, String) {
    (format!("http://127.0.0.1:{}/mcp", port), format!("http://127.0.0.1:{}/sse", port))
}

pub async fn serve_0x140626660(app: AppHandle, state: &McpState) -> Result<(), String> {
    let port = *state.port.lock().unwrap();
    let listener = tokio::net::TcpListener::bind(("127.0.0.1", port))
        .await
        .map_err(|_| "could not start mcp server".to_string())?;
    *state.running.lock().unwrap() = true;
    loop {
        let (stream, _) = listener.accept().await.map_err(|e| format!("Error: {}", e))?;
        let app = app.clone();
        tokio::spawn(async move {
            let _ = handle_connection_0x1402962ab(app, stream).await;
        });
    }
}

async fn handle_connection_0x1402962ab(app: AppHandle, stream: tokio::net::TcpStream) -> Result<(), String> {
    let (path, headers, body) = read_http_request_unresolved(stream).await?;
    let state = app.state::<McpState>();
    let expected = state.token.lock().unwrap().clone();
    if let Some(t) = expected {
        let auth = headers.iter().find(|(k, _)| k.eq_ignore_ascii_case("authorization")).map(|(_, v)| v.clone());
        if auth.as_deref() != Some(&format!("Bearer {}", t)) {
            return Err("invalid session token".into());
        }
    }
    match path.as_str() {
        "/mcp" => {
            let reply = handle_jsonrpc_0x14029bb80(&app, &body).await;
            write_http_response_unresolved("application/json", reply.to_string()).await
        }
        "/sse" => write_http_response_unresolved("text/event-stream", String::new()).await,
        _ => Err("<unknown>".into()),
    }
}

async fn read_http_request_unresolved(
    stream: tokio::net::TcpStream,
) -> Result<(String, Vec<(String, String)>, Vec<u8>), String> {
    let _ = stream;
    Err("<unknown>".into())
}

async fn write_http_response_unresolved(content_type: &str, body: String) -> Result<(), String> {
    let _ = (content_type, body);
    Ok(())
}

pub async fn handle_jsonrpc_0x14029bb80(app: &AppHandle, body: &[u8]) -> Value {
    let req: Value = match serde_json::from_slice(body) {
        Ok(v) => v,
        Err(e) => return json!({ "jsonrpc": "2.0", "error": { "message": format!("parse error: {}", e) } }),
    };
    let id = req.get("id").cloned().unwrap_or(Value::Null);
    let method = req.get("method").and_then(Value::as_str).unwrap_or_default();
    let result = match method_kind_unresolved(method) {
        MethodKind::Initialize => Ok(json!({
            "protocolVersion": PROTOCOL_VERSION,
            "serverInfo": "<unknown>",
        })),
        MethodKind::ListTools => Ok(json!({
            "tools": TOOLS_0x1402a6b70.iter().map(|t| json!({
                "name": t.name,
                "description": t.description,
                "inputSchema": { "type": "object" },
            })).collect::<Vec<_>>()
        })),
        MethodKind::CallTool => {
            let params = req.get("params").cloned().unwrap_or(Value::Null);
            match params.get("name").and_then(Value::as_str) {
                None => Err("missing tool name".to_string()),
                Some(name) => call_tool_0x14029f4f0(app, name, params.get("arguments").cloned().unwrap_or(Value::Null)).await,
            }
        }
        MethodKind::Unknown => Err(format!("unknown method: {}", method)),
    };
    match result {
        Ok(r) => json!({ "jsonrpc": "2.0", "id": id, "result": r }),
        Err(e) => json!({ "jsonrpc": "2.0", "id": id, "error": { "message": e } }),
    }
}

enum MethodKind {
    Initialize,
    ListTools,
    CallTool,
    Unknown,
}

fn method_kind_unresolved(method: &str) -> MethodKind {
    let _ = method;
    MethodKind::Unknown
}

fn int_arg_0x1402b3830(args: &Value, key: &str) -> Result<i64, String> {
    args.get(key).and_then(Value::as_i64).ok_or_else(|| format!("missing integer argument: {}", key))
}

fn str_arg_0x1402b3da0(args: &Value, key: &str) -> Result<String, String> {
    args.get(key)
        .and_then(Value::as_str)
        .map(String::from)
        .ok_or_else(|| format!("missing string argument: {}", key))
}

pub async fn call_tool_0x14029f4f0(app: &AppHandle, name: &str, args: Value) -> Result<Value, String> {
    let state = app.state::<McpState>();
    if state.disabled.lock().unwrap().iter().any(|d| d == name) {
        return Err("command disabled".into());
    }
    let tool = TOOLS_0x1402a6b70.iter().find(|t| t.name == name).ok_or_else(|| format!("unknown tool: {}", name))?;
    match tool.description {
        "List running Roblox clients with pid, user, session, game and memory info" => {
            let pids = crate::bridge::list_roblox_processes_0x140246460().await;
            if pids.is_empty() {
                return Err("no Roblox clients running".into());
            }
            Ok(json!(pids))
        }
        "Execute Lua source on a connected, injected Roblox client" => {
            let pid = int_arg_0x1402b3830(&args, "<unknown>")?;
            if pid <= 0 {
                return Err("invalid pid".into());
            }
            let source = str_arg_0x1402b3da0(&args, "<unknown>")?;
            if source.is_empty() {
                return Err("empty script content".into());
            }
            if source.len() > SCRIPT_LIMIT_UNRESOLVED {
                return Err("script content too large".into());
            }
            execute_via_bridge_unresolved(app, pid as u32, &source).await
        }
        "Read recent Roblox console output" => Err("no console output captured yet".into()),
        "Search script hubs for Lua scripts" => {
            let q = str_arg_0x1402b3da0(&args, "<unknown>")?;
            if q.trim().is_empty() {
                return Err("empty search query".into());
            }
            search_hubs_0x1407794f0(&q).await
        }
        _ => Err("session not ready".into()),
    }
}

const SCRIPT_LIMIT_UNRESOLVED: usize = usize::MAX;

async fn execute_via_bridge_unresolved(app: &AppHandle, pid: u32, source: &str) -> Result<Value, String> {
    let _ = (app, pid, source);
    Err("client pid not found".into())
}

async fn search_hubs_0x1407794f0(query: &str) -> Result<Value, String> {
    let client = reqwest::Client::builder().user_agent(UA_HUBS).build().map_err(|e| e.to_string())?;
    let mut out = Vec::new();
    for (hub, base) in [
        ("rscripts", "https://api.rscripts.net"),
        ("scriptblox", "https://scriptblox.com"),
        ("robloxscripts", "https://robloxscripts.com"),
        ("haxhell", "https://haxhell.com"),
    ] {
        let key = if hub == "rscripts" { Some(RSCRIPTS_KEY) } else { None };
        match hub_request_unresolved(&client, base, key, query).await {
            Ok(v) => out.push(v),
            Err(e) => return Err(format!("Script Hub: {}", e)),
        }
    }
    Ok(Value::Array(out))
}

async fn hub_request_unresolved(
    client: &reqwest::Client,
    base: &str,
    key: Option<&str>,
    query: &str,
) -> Result<Value, String> {
    let _ = (client, base, key, query);
    Err("Error: <unknown>".into())
}

fn home_dir() -> Result<PathBuf, String> {
    dirs::home_dir().ok_or_else(|| "home not found".to_string())
}

fn provider_config_path_0x14061fcb0(provider: &str) -> Result<PathBuf, String> {
    let home = home_dir()?;
    let parts: &[&str] = match provider {
        "opencode" => &[".config", "opencode", "opencode.json"],
        "claude-desktop" => &["Claude", "claude_desktop_config.json"],
        "cursor" => &["mcp.json"],
        "windsurf" => &["windsurf", "mcp_config.json"],
        "claude-code" => &["<unknown>"],
        _ => return Err("unknown provider".into()),
    };
    Ok(join_unresolved(home, parts))
}

fn join_unresolved(home: PathBuf, parts: &[&str]) -> PathBuf {
    parts.iter().fold(home, |p, c| p.join(c))
}

fn merge_entry_unresolved(cfg: &mut Value, provider: &str, url: &str, bearer: &str) {
    let _ = (cfg, provider, url, bearer);
}

fn remove_entry_unresolved(cfg: &mut Value, name: &str) -> bool {
    let _ = (cfg, name);
    false
}

#[tauri::command]
pub async fn q7w2e8r4(state: State<'_, McpState>, provider: String) -> Result<(), String> {
    let path = provider_config_path_0x14061fcb0(&provider)?;
    let port = *state.port.lock().unwrap();
    let token = state.token.lock().unwrap().clone().unwrap_or_default();
    let (mcp_url, _sse_url) = endpoint_urls(port);
    let mut cfg: Value = std::fs::read(&path)
        .ok()
        .and_then(|b| serde_json::from_slice(&b).ok())
        .unwrap_or_else(|| json!({}));
    merge_entry_unresolved(&mut cfg, &provider, &mcp_url, &format!("Bearer {}", token));
    if let Some(dir) = path.parent() {
        std::fs::create_dir_all(dir).map_err(|e| format!("Error: {}", e))?;
    }
    std::fs::write(&path, serde_json::to_vec_pretty(&cfg).unwrap()).map_err(|e| format!("Error: {}", e))
}

#[tauri::command]
pub async fn c2r4m6v8(provider: String) -> Result<(), String> {
    let path = provider_config_path_0x14061fcb0(&provider)?;
    let mut cfg: Value = std::fs::read(&path)
        .ok()
        .and_then(|b| serde_json::from_slice(&b).ok())
        .ok_or("not connected")?;
    if !remove_entry_unresolved(&mut cfg, "nexomia") {
        return Err("not connected".into());
    }
    std::fs::write(&path, serde_json::to_vec_pretty(&cfg).unwrap()).map_err(|e| format!("Error: {}", e))
}

#[tauri::command]
pub async fn b7i9n3s5() -> Result<Value, String> {
    let mut out = serde_json::Map::new();
    for p in ["opencode", "claude-code", "claude-desktop", "cursor", "windsurf"] {
        let installed = provider_config_path_0x14061fcb0(p).map(|x| x.exists()).unwrap_or(false);
        out.insert(p.into(), json!(installed));
    }
    Ok(Value::Object(out))
}

#[tauri::command]
pub async fn z9x3c6v8(state: State<'_, McpState>) -> Result<Value, String> {
    Ok(json!({ "running": *state.running.lock().unwrap(), "port": *state.port.lock().unwrap() }))
}

#[tauri::command]
pub async fn m5n8b4v3(state: State<'_, McpState>, rotate: Option<bool>) -> Result<Value, String> {
    let mut t = state.token.lock().unwrap();
    if rotate.unwrap_or(false) || t.is_none() {
        *t = Some(new_token_unresolved());
    }
    Ok(json!({ "token": t.clone() }))
}

fn new_token_unresolved() -> String {
    String::from("<unknown>")
}

#[tauri::command]
pub async fn a4p6o8r2(app: AppHandle, state: State<'_, McpState>, port: u32) -> Result<(), String> {
    if port == 0 || port > 65535 {
        return Err("invalid port".into());
    }
    *state.port.lock().unwrap() = port as u16;
    let _ = app;
    Ok(())
}
