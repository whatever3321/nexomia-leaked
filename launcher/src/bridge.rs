use std::collections::HashMap;
use std::sync::Mutex;
use futures_util::{SinkExt, StreamExt};
use serde::Serialize;
use tauri::{AppHandle, Emitter, State};
use tokio_tungstenite::tungstenite::Message;

#[derive(Serialize, Clone, Default)]
pub struct jflnqoq1 {
    pub pid: u32,
    pub running: bool,
    pub state: String,
    #[serde(rename = "userId")]
    pub user_id: Option<u64>,
    pub username: Option<String>,
    #[serde(rename = "displayName")]
    pub display_name: Option<String>,
    #[serde(rename = "avatarUrl")]
    pub avatar_url: Option<String>,
    #[serde(rename = "clientPidExecute")]
    pub client_pid_execute: bool,
    pub injected: bool,
    pub error: Option<String>,
    #[serde(rename = "checkedAtMs")]
    pub checked_at_ms: u64,
    #[serde(rename = "sessionKind")]
    pub session_kind: Option<String>,
    #[serde(rename = "placeId")]
    pub place_id: Option<u64>,
    #[serde(rename = "memoryMb")]
    pub memory_mb: Option<u64>,
    #[serde(rename = "openedAtMs")]
    pub opened_at_ms: Option<u64>,
}

pub struct Bridges {
    pub sockets: Mutex<HashMap<u32, tokio::sync::mpsc::UnboundedSender<Message>>>,
    pub autoexec: Mutex<HashMap<u32, bool>>,
}

pub async fn list_roblox_processes_0x140246460() -> Vec<u32> {
    let out = tokio::process::Command::new("tasklist")
        .args(["/FI", "IMAGENAME eq RobloxPlayerBeta.exe", "/NH", "/FO", "CSV"])
        .output()
        .await;
    let mut pids = Vec::new();
    if let Ok(out) = out {
        for line in String::from_utf8_lossy(&out.stdout).lines() {
            let cols: Vec<&str> = line.split("\",\"").collect();
            if cols.len() > 1 {
                if let Ok(pid) = cols[1].trim_matches('"').parse::<u32>() {
                    pids.push(pid);
                }
            }
        }
    }
    pids
}

pub async fn roblox_command_lines_0x1400dda30() -> Vec<(u32, String)> {
    let out = tokio::process::Command::new("wmic")
        .args([
            "process",
            "where",
            "name='RobloxPlayerBeta.exe'",
            "get",
            "ProcessId,CommandLine",
            "/format:csv",
        ])
        .output()
        .await;
    let mut rows = Vec::new();
    if let Ok(out) = out {
        for line in String::from_utf8_lossy(&out.stdout).lines().skip(1) {
            let mut parts = line.rsplitn(2, ',');
            let pid = parts.next().and_then(|p| p.trim().parse::<u32>().ok());
            let rest = parts.next().unwrap_or_default();
            if let Some(pid) = pid {
                let cmd = rest.splitn(2, ',').nth(1).unwrap_or_default().to_string();
                rows.push((pid, cmd));
            }
        }
    }
    rows
}

fn last_place_id_0x140273150(json: &serde_json::Value) -> Option<u64> {
    for key in ["lastplaceid", "LastPlaceID", "LastPlaceId", "lastPlaceId"] {
        if let Some(v) = json.get(key) {
            if let Some(n) = v.as_u64().or_else(|| v.as_str().and_then(|s| s.parse().ok())) {
                return Some(n);
            }
        }
    }
    None
}

fn user_id_0x1402787a0(json: &serde_json::Value) -> Option<u64> {
    for key in ["userID", "UserID", "userId", "UserId", "debugUserId", "DebugUserId"] {
        if let Some(v) = json.get(key) {
            if let Some(n) = v.as_u64().or_else(|| v.as_str().and_then(|s| s.parse().ok())) {
                return Some(n);
            }
        }
    }
    None
}

fn mem_prof_storage_0x140268380() -> Result<Vec<serde_json::Value>, String> {
    let base = std::env::var("LOCALAPPDATA").map_err(|_| "no %localappdata%".to_string())?;
    let dir = std::path::Path::new(&base).join("Roblox").join("LocalStorage");
    let mut out = Vec::new();
    if let Ok(rd) = std::fs::read_dir(&dir) {
        for e in rd.flatten() {
            let name = e.file_name().to_string_lossy().to_string();
            if name.starts_with("memProfStorage") && name.ends_with(".json") {
                if let Ok(text) = std::fs::read_to_string(e.path()) {
                    if let Ok(v) = serde_json::from_str(&text) {
                        out.push(v);
                    }
                }
            }
        }
    }
    Ok(out)
}

async fn user_profile_0x140277b00(client: &reqwest::Client, user_id: u64) -> (Option<String>, Option<String>) {
    let url = format!("https://users.roblox.com/v1/users/{}", user_id);
    match client.get(url).send().await {
        Ok(r) => match r.json::<serde_json::Value>().await {
            Ok(v) => (
                v.get("name").and_then(|x| x.as_str()).map(String::from),
                v.get("displayName").and_then(|x| x.as_str()).map(String::from),
            ),
            Err(_) => (None, None),
        },
        Err(_) => (None, None),
    }
}

async fn headshot_0x140276ab0(client: &reqwest::Client, user_id: u64) -> Option<String> {
    let url = format!(
        "https://thumbnails.roblox.com/v1/users/avatar-headshot?userIds={}&size=150x150&format=Png&isCircular=false",
        user_id
    );
    let v: serde_json::Value = client.get(url).send().await.ok()?.json().await.ok()?;
    v.get("data")?.get(0)?.get("imageUrl")?.as_str().map(String::from)
}

#[tauri::command]
pub async fn e6f9g4h1(bridges: State<'_, Bridges>) -> Result<Vec<jflnqoq1>, String> {
    let client = reqwest::Client::new();
    let pids = list_roblox_processes_0x140246460().await;
    let storage = mem_prof_storage_0x140268380().unwrap_or_default();
    let now = std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .unwrap()
        .as_millis() as u64;
    let mut out = Vec::new();
    for pid in pids {
        let mut item = jflnqoq1 { pid, running: true, checked_at_ms: now, ..Default::default() };
        item.injected = bridges.sockets.lock().unwrap().contains_key(&pid);
        item.client_pid_execute = *bridges.autoexec.lock().unwrap().get(&pid).unwrap_or(&false);
        if let Some(s) = storage.first() {
            item.place_id = last_place_id_0x140273150(s);
            item.user_id = user_id_0x1402787a0(s);
        }
        if let Some(uid) = item.user_id {
            let (name, display) = user_profile_0x140277b00(&client, uid).await;
            item.username = name;
            item.display_name = display;
            item.avatar_url = headshot_0x140276ab0(&client, uid).await;
        }
        out.push(item);
    }
    Ok(out)
}

pub async fn connect_module_0x14024ea50(app: AppHandle, bridges: &Bridges, pid: u32) -> Result<(), String> {
    let url = format!("ws://127.0.0.1:{}", pid);
    let (ws, _) = tokio_tungstenite::connect_async(url).await.map_err(|e| format!("Error: {}", e))?;
    let (mut sink, mut stream) = ws.split();
    let (tx, mut rx) = tokio::sync::mpsc::unbounded_channel::<Message>();
    bridges.sockets.lock().unwrap().insert(pid, tx);
    tokio::spawn(async move {
        while let Some(m) = rx.recv().await {
            if sink.send(m).await.is_err() {
                break;
            }
        }
    });
    let app2 = app.clone();
    tokio::spawn(async move {
        while let Some(Ok(msg)) = stream.next().await {
            if let Message::Text(text) = msg {
                let _ = app2.emit("nexomia:console-line", serde_json::json!({ "pid": pid, "text": text.to_string() }));
            }
        }
        let _ = app2.emit("roblox:status-changed", ());
    });
    Ok(())
}

fn build_frame_0x14024c730(content: &str) -> Message {
    let _ = content;
    Message::Text(UNKNOWN_FRAME.into())
}

const UNKNOWN_FRAME: &str = "<unknown>";

#[tauri::command]
pub async fn q8r2s5t1(
    session: State<'_, crate::commands::Session>,
    bridges: State<'_, Bridges>,
    qst: String,
    pid: u32,
    content: String,
) -> Result<(), String> {
    crate::commands::check_qst(&session, &serde_json::json!({ "qst": qst }))?;
    crate::protection::check_debug_registers_0x14013bc10();
    let sockets = bridges.sockets.lock().unwrap();
    let tx = sockets.get(&pid).ok_or("not connected")?;
    tx.send(build_frame_0x14024c730(&content)).map_err(|e| format!("send failed: {}", e))
}

#[tauri::command]
pub async fn i5j8k2l7(
    session: State<'_, crate::commands::Session>,
    bridges: State<'_, Bridges>,
    qst: String,
    pid: u32,
    execute: bool,
) -> Result<(), String> {
    crate::commands::check_qst(&session, &serde_json::json!({ "qst": qst }))?;
    bridges.autoexec.lock().unwrap().insert(pid, execute);
    Ok(())
}

#[tauri::command]
pub async fn k3l6i9g4(
    session: State<'_, crate::commands::Session>,
    qst: String,
    pid: i64,
) -> Result<(), String> {
    crate::commands::check_qst(&session, &serde_json::json!({ "qst": qst }))?;
    if pid <= 0 {
        return Err("Invalid PID".into());
    }
    kill_unresolved_0x1402d98c0(pid as u32)
}

fn kill_unresolved_0x1402d98c0(pid: u32) -> Result<(), String> {
    let _ = pid;
    Err("<unknown>".into())
}

pub async fn ram_guard_0x1402381a0(app: AppHandle, threshold_mb: u64) {
    let out = tokio::process::Command::new("tasklist")
        .args(["/FI", "IMAGENAME eq RobloxPlayerBeta.exe", "/FO", "CSV"])
        .output()
        .await;
    let Ok(out) = out else { return };
    let (observed_mb, reason) = measure_unresolved_0x1402381a0(&out.stdout);
    if observed_mb == 0 || threshold_mb == 0 {
        return;
    }
    let killed = close_players_unresolved_0x1402381a0();
    let _ = app.emit(
        "nexomia:ram-killed",
        serde_json::json!({
            "killed": killed,
            "reason": reason,
            "thresholdMb": threshold_mb,
            "observedMb": observed_mb,
        }),
    );
}

fn measure_unresolved_0x1402381a0(csv: &[u8]) -> (u64, &'static str) {
    let _ = csv;
    (0, "free")
}

fn close_players_unresolved_0x1402381a0() -> u32 {
    0
}

#[tauri::command]
pub async fn t5u8v2w9() -> Result<(), String> {
    if !list_roblox_processes_0x140246460().await.is_empty() {
        return Err("You must close Roblox before enabling Multi Instance".into());
    }
    crate::accounts::hold_singleton_0x140103ab0()
}

#[tauri::command]
pub async fn f4p8r2t6(pid: u32) -> Result<String, String> {
    let png = capture_window_0x14030aed0(pid).await.map_err(|e| format!("capture task failed: {}", e))?;
    Ok(format!("data:image/png;base64,{}", base64::engine::general_purpose::STANDARD.encode(png)))
}

async fn capture_window_0x14030aed0(pid: u32) -> Result<Vec<u8>, String> {
    let window = windows_capture::window::Window::enumerate()
        .map_err(|_| "no capturable window".to_string())?
        .into_iter()
        .find(|w| w.process_id().ok() == Some(pid))
        .ok_or("no capturable window")?;
    let _ = window;
    Err("frame capture failed".into())
}
