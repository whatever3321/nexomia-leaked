use std::path::{Path, PathBuf};
use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use tauri::{AppHandle, Emitter, Manager};

const MANIFEST_URL: &str = "https://nexomia.win/api/5768b46654584335be71e4debc2e3e1e";
const UA_CLIENT: &str = "Nexomia (a8mdk0)";
const DOWNLOAD_UNREACHABLE: &str = "Can't reach the download server. If this keeps happening, try a VPN like Cloudflare WARP or another one, your ISP or region may be blocking the request.";

#[derive(Deserialize)]
struct s20magl {
    injector: Option<String>,
    module: Option<String>,
    #[serde(rename = "luau-lsp")]
    luau_lsp: Option<String>,
    #[serde(rename = "sha256Injector")]
    sha256_injector: Option<String>,
    #[serde(rename = "sha256Module")]
    sha256_module: Option<String>,
    #[serde(rename = "sha256Lsp")]
    sha256_lsp: Option<String>,
}

#[derive(Serialize, Deserialize, Default)]
struct jkhdaj1d {
    #[serde(rename = "sha256Injector")]
    sha256_injector: Option<String>,
    #[serde(rename = "sha256Module")]
    sha256_module: Option<String>,
    #[serde(rename = "sha256Lsp")]
    sha256_lsp: Option<String>,
}

#[derive(Serialize, Clone)]
struct d99bdaf {
    name: String,
    total: u64,
    received: u64,
}

fn bin_dir_0x1401b9cd0(app: &AppHandle) -> PathBuf {
    app.path().app_local_data_dir().unwrap().join("Bin")
}

fn module_path_0x1401bd790(app: &AppHandle) -> PathBuf {
    bin_dir_0x1401b9cd0(app).join("Nexomia.dll")
}

fn injector_path_0x1401bdba0(app: &AppHandle) -> PathBuf {
    bin_dir_0x1401b9cd0(app).join("Injector.exe")
}

fn hashes_path_0x1401ced00(app: &AppHandle) -> PathBuf {
    bin_dir_0x1401b9cd0(app).join("hashes.json")
}

fn sha256_hex(bytes: &[u8]) -> String {
    hex::encode(Sha256::digest(bytes))
}

async fn fetch_manifest_0x14022b610(client: &reqwest::Client) -> Result<s20magl, String> {
    let resp = client
        .get(MANIFEST_URL)
        .send()
        .await
        .map_err(|e| format!("{} ({})", DOWNLOAD_UNREACHABLE, e))?;
    let text = resp.text().await.map_err(|e| format!("read: {}", e))?;
    serde_json::from_str(&text).map_err(|e| format!("parse: {}", e))
}

async fn download_verified_0x1401bf160(
    app: &AppHandle,
    client: &reqwest::Client,
    name: &str,
    url: &str,
    expected_sha256: &str,
    dest: &Path,
) -> Result<(), String> {
    let mut resp = client
        .get(url)
        .send()
        .await
        .map_err(|e| format!("{} ({})", DOWNLOAD_UNREACHABLE, e))?;
    let total = resp.content_length().unwrap_or(0);
    let mut received = 0u64;
    let mut buf = Vec::new();
    while let Some(chunk) = resp.chunk().await.map_err(|e| format!("Error: {}", e))? {
        received += chunk.len() as u64;
        buf.extend_from_slice(&chunk);
        let _ = app.emit("assets://progress", d99bdaf { name: name.into(), total, received });
    }
    if !sha256_hex(&buf).eq_ignore_ascii_case(expected_sha256) {
        return Err(format!("sha256 mismatch for {}", name));
    }
    let tmp = std::env::temp_dir().join(format!("nexomia_{}", name));
    std::fs::write(&tmp, &buf).map_err(|e| format!("write {}", e))?;
    std::fs::rename(&tmp, dest).map_err(|e| format!("Error: {}", e))?;
    Ok(())
}

fn extract_luau_lsp_0x1401bfe90(zip_bytes: &[u8], bin: &Path) -> Result<PathBuf, String> {
    let mut archive = zip::ZipArchive::new(std::io::Cursor::new(zip_bytes))
        .map_err(|e| format!("Error: {}", e))?;
    let mut seen = Vec::new();
    for i in 0..archive.len() {
        let mut entry = archive.by_index(i).map_err(|e| format!("zip entry {}", e))?;
        let name = entry.name().to_string();
        seen.push(name.clone());
        if name.ends_with(".exe") && name.contains("luau-lsp") {
            let out = bin.join("luau-lsp.exe");
            let mut f = std::fs::File::create(&out).map_err(|e| format!("create {}", e))?;
            std::io::copy(&mut entry, &mut f).map_err(|e| format!("write {}", e))?;
            return Ok(out);
        }
    }
    Err(format!("luau-lsp binary not found in archive (saw: {})", seen.join(", ")))
}

pub async fn sync_runtime_assets_0x1401b17d0(app: AppHandle) -> Result<(), String> {
    let client = reqwest::Client::builder()
        .user_agent(UA_CLIENT)
        .build()
        .expect("failed to build");
    let manifest = fetch_manifest_0x14022b610(&client).await.map_err(|e| format!("fetch failed: {}", e))?;
    let bin = bin_dir_0x1401b9cd0(&app);
    std::fs::create_dir_all(&bin).map_err(|e| format!("Error: {}", e))?;
    let local: jkhdaj1d = std::fs::read(hashes_path_0x1401ced00(&app))
        .ok()
        .and_then(|b| serde_json::from_slice(&b).ok())
        .unwrap_or_default();
    let mut updated = jkhdaj1d::default();

    let module_path = module_path_0x1401bd790(&app);
    match (&manifest.module, &manifest.sha256_module) {
        (Some(url), Some(hash)) => {
            if local.sha256_module.as_deref() != Some(hash) || !module_path.exists() {
                download_verified_0x1401bf160(&app, &client, "module", url, hash, &module_path).await?;
            }
            updated.sha256_module = Some(hash.clone());
        }
        _ => return Err("runtime assets".into()),
    }

    let injector_path = injector_path_0x1401bdba0(&app);
    match (&manifest.injector, &manifest.sha256_injector) {
        (Some(url), Some(hash)) => {
            if local.sha256_injector.as_deref() != Some(hash) || !injector_path.exists() {
                download_verified_0x1401bf160(&app, &client, "injector", url, hash, &injector_path).await?;
            }
            updated.sha256_injector = Some(hash.clone());
        }
        _ => return Err("runtime assets".into()),
    }

    if let (Some(url), Some(hash)) = (&manifest.luau_lsp, &manifest.sha256_lsp) {
        let lsp_exe = bin.join("luau-lsp.exe");
        if local.sha256_lsp.as_deref() != Some(hash) || !lsp_exe.exists() {
            let bytes = client.get(url).send().await.map_err(|e| e.to_string())?
                .bytes().await.map_err(|e| e.to_string())?;
            if !sha256_hex(&bytes).eq_ignore_ascii_case(hash) {
                return Err("sha256 mismatch for luau-lsp".into());
            }
            extract_luau_lsp_0x1401bfe90(&bytes, &bin)?;
        }
        updated.sha256_lsp = Some(hash.clone());
    }

    std::fs::write(hashes_path_0x1401ced00(&app), serde_json::to_vec(&updated).unwrap())
        .map_err(|e| format!("Error: {}", e))?;
    let _ = app.emit("assets://done", ());
    let _ = app.emit("assets://state", ());
    Ok(())
}

#[tauri::command]
pub async fn z9x8c7v6(app: AppHandle, key: String) -> Result<(), String> {
    let client = reqwest::Client::builder().user_agent(UA_CLIENT).build().expect("failed to build");
    let manifest = fetch_manifest_0x14022b610(&client).await?;
    let (url, hash, dest) = match key.as_str() {
        "injector" => (manifest.injector, manifest.sha256_injector, injector_path_0x1401bdba0(&app)),
        "module" => (manifest.module, manifest.sha256_module, module_path_0x1401bd790(&app)),
        "luau-lsp" => (
            Some(manifest.luau_lsp.ok_or("missing luau_lsp url in manifest")?),
            manifest.sha256_lsp,
            bin_dir_0x1401b9cd0(&app).join("luau-lsp-win64.zip"),
        ),
        other => return Err(format!("unknown asset key: {}", other)),
    };
    let url = url.ok_or_else(|| format!("Missing download for {}", key))?;
    let hash = hash.ok_or_else(|| format!("Missing hash for {}", key))?;
    let _ = app.emit("assets://manual/state", ());
    let mut resp = client.get(&url).send().await.map_err(|e| format!("Error: {}", e))?;
    let total = resp.content_length().unwrap_or(0);
    let mut received = 0u64;
    let mut buf = Vec::new();
    while let Some(chunk) = resp.chunk().await.map_err(|e| format!("Error: {}", e))? {
        received += chunk.len() as u64;
        buf.extend_from_slice(&chunk);
        let _ = app.emit("assets://manual/progress", d99bdaf { name: key.clone(), total, received });
    }
    if !sha256_hex(&buf).eq_ignore_ascii_case(&hash) {
        return Err(format!("sha256 mismatch for {}", key));
    }
    let tmp = std::env::temp_dir().join(format!("nexomia_manual_{}", key));
    std::fs::write(&tmp, &buf).map_err(|e| format!("Error: {}", e))?;
    if key == "luau-lsp" {
        extract_luau_lsp_0x1401bfe90(&buf, &bin_dir_0x1401b9cd0(&app))?;
    } else {
        std::fs::rename(&tmp, &dest).map_err(|e| format!("Error: {}", e))?;
    }
    let _ = app.emit("assets://manual/done", ());
    Ok(())
}

#[tauri::command]
pub async fn r4e7t1y5(app: AppHandle) -> Result<(), String> {
    tauri::async_runtime::spawn(async move {
        let _ = sync_runtime_assets_0x1401b17d0(app).await;
    });
    Ok(())
}

#[derive(Serialize, Clone)]
struct a1m2n3f4 {
    url: serde_json::Value,
    sha256: serde_json::Value,
    #[serde(rename = "startingDownload")]
    starting_download: serde_json::Value,
}

#[derive(Serialize, Clone)]
struct b5o8p1q6 {
    manifest: serde_json::Value,
    #[serde(rename = "remoteSha256")]
    remote_sha256: serde_json::Value,
    #[serde(rename = "currentSha256")]
    current_sha256: serde_json::Value,
    #[serde(rename = "upToDate")]
    up_to_date: serde_json::Value,
}

#[derive(Serialize, Clone)]
struct c3r7s2t9 {
    total: u64,
    received: u64,
}

const UNKNOWN_FIELD: &str = "<unknown>";
const UPDATE_BAT_BODY: &str = "<unknown>";

pub async fn self_update_check_0x14021b7a0(app: AppHandle) -> Result<(), String> {
    let client = reqwest::Client::builder().user_agent(UA_CLIENT).build().map_err(|_| "0xA1".to_string())?;
    let manifest: serde_json::Value = client.get(MANIFEST_URL).send().await.map_err(|_| "0xA1".to_string())?
        .json().await.map_err(|_| "0xA2".to_string())?;
    let exe = std::env::current_exe().map_err(|e| format!("current_exe: {}", e))?;
    let entry = manifest.get("nexomia").ok_or("0xA2")?;
    let remote_sha256 = entry.get("sha256").and_then(|v| v.as_str()).ok_or("0xA2")?;
    let url = entry.get(UNKNOWN_FIELD).and_then(|v| v.as_str()).ok_or("0xA2")?;
    if !(url.starts_with("https://") || url.starts_with("http://")) {
        return Err("0xA2".into());
    }
    let current_sha256 = sha256_hex(&std::fs::read(&exe).map_err(|_| "0xA1".to_string())?);
    if remote_sha256.eq_ignore_ascii_case(&current_sha256) {
        return Ok(());
    }
    apply_update_0x140220c90(app, url.to_string(), remote_sha256.to_string()).await.map_err(|_| "0xA7".to_string())
}

async fn apply_update_0x140220c90(app: AppHandle, url: String, sha256: String) -> Result<(), String> {
    let _ = app.emit("updater://started", ());
    let client = reqwest::Client::builder().user_agent(UA_CLIENT).build().expect("failed to build");
    let mut resp = client.get(&url).send().await.map_err(|_| "0xA3".to_string())?;
    let total = resp.content_length().unwrap_or(0);
    let mut received = 0u64;
    let mut buf = Vec::new();
    while let Some(chunk) = resp.chunk().await.map_err(|_| "0xA4".to_string())? {
        received += chunk.len() as u64;
        buf.extend_from_slice(&chunk);
        let _ = app.emit("updater://progress", c3r7s2t9 { total, received });
    }
    if !sha256_hex(&buf).eq_ignore_ascii_case(&sha256) {
        let _ = app.emit("updater://error", "0xA3");
        return Err("0xA3".into());
    }
    let exe = std::env::current_exe().map_err(|e| format!("current_exe: {}", e))?;
    let staged = unresolved_dir_0x140228960(&exe).join("Nexomia.exe");
    std::fs::write(&staged, &buf).map_err(|_| "0xA5".to_string())?;
    let bat = unresolved_dir_0x140228960(&exe).join("update.bat");
    std::fs::write(&bat, UPDATE_BAT_BODY).map_err(|_| "0xA5".to_string())?;
    let _ = app.emit("updater://done", ());
    let ok = unsafe {
        windows::Win32::UI::Shell::ShellExecuteW(
            None,
            None,
            &windows::core::HSTRING::from(bat.as_os_str()),
            None,
            None,
            windows::Win32::UI::WindowsAndMessaging::SW_HIDE,
        )
    };
    if ok.0 as isize <= 32 {
        let _ = app.emit("updater://error", "0xA6");
        return Err("0xA6".into());
    }
    app.exit(0);
    Ok(())
}

fn unresolved_dir_0x140228960(exe: &Path) -> PathBuf {
    exe.parent().map(Path::to_path_buf).unwrap_or_default()
}

#[tauri::command]
pub async fn g7k1n4p8(app: AppHandle) -> Result<(), String> {
    self_update_check_0x14021b7a0(app).await
}

pub fn spawn_startup_tasks_0x1407d7d30(app: &AppHandle) {
    let a = app.clone();
    tauri::async_runtime::spawn(async move {
        let _ = sync_runtime_assets_0x1401b17d0(a).await;
    });
    let b = app.clone();
    tauri::async_runtime::spawn(async move {
        let _ = self_update_check_0x14021b7a0(b).await;
    });
}
