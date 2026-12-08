use std::path::PathBuf;
use serde::{Deserialize, Serialize};
use serde_json::Value;
use tauri::{AppHandle, Manager, State};

fn settings_path_0x140113730(app: &AppHandle) -> PathBuf {
    app.path().app_data_dir().unwrap().join("settings.json")
}

#[derive(Deserialize, Default)]
pub struct ClientSettings0x140115ca0 {
    pub k2b8c: Option<Value>,
    pub l3c9d: Option<Value>,
    #[serde(rename = "autoRelaunch")]
    pub auto_relaunch: Option<bool>,
    #[serde(rename = "windowLayout")]
    pub window_layout: Option<Value>,
    #[serde(rename = "closeOnLowRamMb")]
    pub close_on_low_ram_mb: Option<u64>,
    pub p4f7g: Option<Value>,
}

#[derive(Deserialize, Default)]
pub struct ClientSettings0x1400f7e50 {
    pub h6x3z: Option<Value>,
    #[serde(rename = "multiInstance")]
    pub multi_instance: Option<bool>,
}

pub fn read_client_section<T: for<'de> Deserialize<'de> + Default>(app: &AppHandle) -> T {
    std::fs::read(settings_path_0x140113730(app))
        .ok()
        .and_then(|b| serde_json::from_slice::<Value>(&b).ok())
        .and_then(|v| v.get("client").cloned())
        .and_then(|c| serde_json::from_value(c).ok())
        .unwrap_or_default()
}

#[tauri::command]
pub async fn s3t6u9v4(app: AppHandle) -> Result<String, String> {
    std::fs::read_to_string(settings_path_0x140113730(&app)).map_err(|e| format!("Error: {}", e))
}

#[tauri::command]
pub async fn w7x1y4z8(app: AppHandle, contents: String) -> Result<(), String> {
    let path = settings_path_0x140113730(&app);
    if let Some(dir) = path.parent() {
        std::fs::create_dir_all(dir).map_err(|e| format!("Error: {}", e))?;
    }
    std::fs::write(&path, &contents).map_err(|e| format!("Error: {}", e))?;
    let client: ClientSettings0x1400f7e50 = read_client_section(&app);
    apply_multi_instance_unresolved(&app, client.multi_instance.unwrap_or(false));
    Ok(())
}

fn apply_multi_instance_unresolved(app: &AppHandle, enabled: bool) {
    let _ = (app, enabled);
}

#[derive(Serialize, Deserialize, Default)]
pub struct dojbdaf1 {
    pub width: f64,
    pub height: f64,
    pub x: f64,
    pub y: f64,
    pub maximized: bool,
    pub monitor: Option<String>,
}

#[tauri::command]
pub async fn y8z2a5b9(app: AppHandle, opacity: f64) -> Result<(), String> {
    let window = app.get_webview_window("main").ok_or("Main window not found")?;
    set_layered_alpha_0x140225280(&window, opacity)
}

fn set_layered_alpha_0x140225280(window: &tauri::WebviewWindow, opacity: f64) -> Result<(), String> {
    let _ = (window, opacity);
    Err("<unknown>".into())
}

#[tauri::command]
pub async fn l9a2u4n3(enabled: bool) -> Result<(), String> {
    let exe = std::env::current_exe().map_err(|e| e.to_string())?;
    let status = if enabled {
        std::process::Command::new("reg")
            .args([
                "add",
                "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                "/v",
                "Nexomia",
                "/t",
                "REG_SZ",
                "/d",
                &exe.to_string_lossy(),
                "/f",
            ])
            .status()
    } else {
        std::process::Command::new("reg")
            .args([
                "delete",
                "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                "/v",
                "Nexomia",
                "/f",
            ])
            .status()
    };
    status.map(|_| ()).map_err(|e| format!("Error: {}", e))
}

#[tauri::command]
pub async fn q4r7s1t5(url: String) -> Result<(), String> {
    if !(url.starts_with("http://") || url.starts_with("https://")) {
        return Err(format!("refusing to open non-http url: {}", url));
    }
    open_url_0x14062fde0(&url)
}

#[tauri::command]
pub async fn j8n2k5p9(url: String) -> Result<(), String> {
    if !(url.starts_with("http://") || url.starts_with("https://")) {
        return Err("Only http(s) URLs are allowed".into());
    }
    std::process::Command::new("cmd")
        .args(["/C", "start", "", &url])
        .spawn()
        .map(|_| ())
        .map_err(|_| "Failed to open URL".to_string())
}

fn open_url_0x14062fde0(url: &str) -> Result<(), String> {
    std::process::Command::new("cmd")
        .args(["/C", "start", "", url])
        .spawn()
        .map(|_| ())
        .map_err(|_| "Failed to open URL".to_string())
}

#[tauri::command]
pub async fn l6m9n2p8(path: String) -> Result<(), String> {
    std::process::Command::new("explorer.exe")
        .arg(format!("/select,{}", path))
        .spawn()
        .map(|_| ())
        .map_err(|e| format!("Error: {}", e))
}

#[derive(Serialize)]
pub struct DefenderPathStatus {
    pub path: String,
    pub excluded: bool,
    pub error: Option<String>,
}

#[derive(Serialize, Default)]
pub struct DefenderExclusionResult {
    pub added: Vec<String>,
    pub removed: Vec<String>,
    pub already_excluded: Vec<String>,
    pub paths: Vec<String>,
    pub error: Option<String>,
}

const GET_EXCLUSIONS_PS: &str =
    "(Get-MpPreference).ExclusionPath | Where-Object { $_ -ne $null } | ForEach-Object { $_.ToString().TrimEnd('\\') }";

fn exclusion_targets_unresolved(app: &AppHandle) -> Vec<String> {
    let _ = app;
    Vec::new()
}

async fn powershell_0x140334910(command: &str) -> Result<String, String> {
    let out = tokio::process::Command::new("powershell")
        .args(["-NoProfile", "-ExecutionPolicy", "Bypass", "-Command", command])
        .output()
        .await
        .map_err(|e| format!("Error: failed to launch powershell: {}", e))?;
    let text = String::from_utf8_lossy(&out.stdout).to_string();
    if text.trim().is_empty() {
        return Err("Powershell exited with no output :skull:".into());
    }
    Ok(text)
}

#[tauri::command]
pub async fn e5x8c2v7(app: AppHandle) -> Result<Vec<DefenderPathStatus>, String> {
    let targets = exclusion_targets_unresolved(&app);
    if targets.is_empty() {
        return Err("error: could not resolve any exclusion path".into());
    }
    let existing: Vec<String> = powershell_0x140334910(GET_EXCLUSIONS_PS)
        .await?
        .lines()
        .map(|l| l.trim().to_lowercase())
        .collect();
    Ok(targets
        .into_iter()
        .map(|p| {
            let excluded = existing.contains(&p.trim_end_matches('\\').to_lowercase());
            DefenderPathStatus { path: p, excluded, error: None }
        })
        .collect())
}

#[tauri::command]
pub async fn g2v6k8m3(app: AppHandle, action: String) -> Result<DefenderExclusionResult, String> {
    let targets = exclusion_targets_unresolved(&app);
    if targets.is_empty() {
        return Err("error: could not resolve any exclusion path".into());
    }
    let verb = if action == "remove" { "Remove-MpPreference" } else { "Add-MpPreference" };
    let quoted: Vec<String> = targets.iter().map(|p| format!("'{}'", p.replace('\'', "''"))).collect();
    let script = helper_script_unresolved(verb, &quoted);
    let script_path = std::env::temp_dir().join(helper_name_unresolved());
    std::fs::write(&script_path, script).map_err(|e| format!("error: failed to write helper script: {}", e))?;
    let elevated = tokio::task::spawn_blocking(move || run_elevated_unresolved(&script_path))
        .await
        .map_err(|e| format!("error: task join failed: {}", e))?;
    let output = elevated.map_err(|_| "The prompt was declined or the task could not start".to_string())?;
    let mut result = DefenderExclusionResult { paths: targets.clone(), ..Default::default() };
    for line in output.lines() {
        if let Some(p) = line.strip_prefix("OK:") {
            if action == "remove" {
                result.removed.push(p.to_string());
            } else {
                result.added.push(p.to_string());
            }
        } else if let Some(e) = line.strip_prefix("ERR:") {
            result.error = Some(e.to_string());
        } else if line == "NOFILE" {
            result.error = Some("NOFILE".into());
        } else if !line.trim().is_empty() {
            return Err(format!("Unexpected PowerShell output: {}", line));
        }
    }
    Ok(result)
}

fn helper_script_unresolved(verb: &str, quoted_paths: &[String]) -> String {
    let _ = (verb, quoted_paths);
    String::new()
}

fn helper_name_unresolved() -> String {
    String::from("<unknown>")
}

fn run_elevated_unresolved(script: &std::path::Path) -> Result<String, ()> {
    let _ = script;
    Err(())
}
