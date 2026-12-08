use std::path::{Path, PathBuf};
use serde::{Deserialize, Serialize};
use tauri::{AppHandle, Emitter};

const VERSION_URL: &str = "https://clientsettingscdn.roblox.com/v2/client-version/WindowsPlayer/channel/LIVE";
const SETUP_BASE: &str = "https://setup-aws.rbxcdn.com/";
const ROBLOX_UA: &str = "Roblox/WinInet";
const PACKAGES_0x14034a820: &[&str] = &[
    "RobloxApp.zip",
    "WebView2.zip",
    "shaders.zip",
    "ssl.zip",
    "WebView2RuntimeInstaller.zip",
    "content-avatar.zip",
    "content-configs.zip",
    "content-fonts.zip",
    "content-sky.zip",
    "content-sounds.zip",
    "content-textures2.zip",
    "content-models.zip",
    "content-platform-fonts.zip",
    "content-platform-dictionaries.zip",
    "extracontent-luapackages.zip",
    "extracontent-translations.zip",
    "extracontent-models.zip",
    "extracontent-textures.zip",
    "extracontent-places.zip",
    "redist.zip",
];

#[derive(Serialize, Deserialize)]
pub struct k5x2n8w6 {
    pub version: String,
    #[serde(rename = "clientVersionUpload")]
    pub client_version_upload: String,
}

#[derive(Serialize)]
pub struct v9k2m5p8 {
    pub name: String,
    #[serde(rename = "folderPath")]
    pub folder_path: String,
}

#[derive(Serialize)]
pub struct r7m3v9p2 {
    pub id: String,
    #[serde(rename = "folderPath")]
    pub folder_path: String,
    #[serde(rename = "exePath")]
    pub exe_path: String,
    #[serde(rename = "exeName")]
    pub exe_name: String,
    #[serde(rename = "currentVersion")]
    pub current_version: Option<String>,
    #[serde(rename = "iconDataUrl")]
    pub icon_data_url: Option<String>,
    #[serde(rename = "versionEntries")]
    pub version_entries: Vec<v9k2m5p8>,
    pub versions: Vec<String>,
}

#[derive(Serialize, Clone)]
pub struct p8c4j6h3 {
    #[serde(rename = "bootstrapperId")]
    pub bootstrapper_id: String,
    pub current: u64,
    pub total: u64,
    #[serde(rename = "currentFile")]
    pub current_file: String,
}

#[derive(Serialize, Clone)]
pub struct q3b7t1v5 {
    #[serde(rename = "bootstrapperId")]
    pub bootstrapper_id: String,
    pub hash: String,
}

#[derive(Serialize, Clone)]
pub struct f9d2g5k8 {
    #[serde(rename = "bootstrapperId")]
    pub bootstrapper_id: String,
    pub error: String,
}

pub async fn latest_version_0x140340370() -> Result<k5x2n8w6, String> {
    let client = reqwest::Client::new();
    let resp = client
        .get(VERSION_URL)
        .header("User-Agent", ROBLOX_UA)
        .send()
        .await
        .map_err(|e| format!("Can't reach the Roblox version CDN. If this keeps happening, try a VPN ({})", e))?;
    let text = resp
        .text()
        .await
        .map_err(|e| format!("Could not read the Roblox version response ({})", e))?;
    let v: serde_json::Value = serde_json::from_str(&text).map_err(|e| format!("Malformed version JSON: {}", e))?;
    let upload = v
        .get("clientVersionUpload")
        .and_then(|x| x.as_str())
        .ok_or("Latest version payload is missing clientVersionUpload")?;
    let version = v.get("version").and_then(|x| x.as_str()).unwrap_or_default();
    Ok(k5x2n8w6 { version: version.into(), client_version_upload: upload.into() })
}

#[tauri::command]
pub async fn d9f2h4j8() -> Result<k5x2n8w6, String> {
    latest_version_0x140340370().await
}

async fn package_manifest_0x140343c20(client: &reqwest::Client, version: &str) -> Result<Vec<String>, String> {
    let url = format!("{}{}{}", SETUP_BASE, version, MANIFEST_SUFFIX_UNRESOLVED);
    let resp = client
        .get(url)
        .header("User-Agent", ROBLOX_UA)
        .send()
        .await
        .map_err(|e| format!("Could not fetch Roblox package manifest ({})", e))?;
    let text = resp
        .text()
        .await
        .map_err(|e| format!("Could not read Roblox package manifest ({})", e))?;
    let packages = parse_manifest_unresolved(&text).ok_or("Unknown manifest format from Roblox")?;
    if packages.is_empty() {
        return Err("The Roblox package manifest contains no packages".into());
    }
    Ok(packages)
}

const MANIFEST_SUFFIX_UNRESOLVED: &str = "<unknown>";

fn parse_manifest_unresolved(text: &str) -> Option<Vec<String>> {
    let names: Vec<String> = text
        .lines()
        .map(str::trim)
        .filter(|l| l.ends_with(".zip"))
        .map(String::from)
        .collect();
    Some(names)
}

fn package_url_unresolved(version: &str, pkg: &str) -> String {
    format!("{}{}{}", SETUP_BASE, version, pkg)
}

fn extract_dir_unresolved(destination: &Path, package: &str) -> PathBuf {
    let _ = package;
    destination.to_path_buf()
}

fn app_settings_xml_unresolved() -> &'static str {
    "<unknown>"
}

pub async fn install_version_0x140338d70(
    app: &AppHandle,
    version: &str,
    destination: &Path,
    progress_event: &str,
    bootstrapper_id: &str,
) -> Result<(), String> {
    let client = reqwest::Client::new();
    let packages = package_manifest_0x140343c20(&client, version).await?;
    let total = packages.len() as u64;
    for (i, pkg) in packages.iter().enumerate() {
        let url = package_url_unresolved(version, pkg);
        let bytes = client
            .get(&url)
            .header("User-Agent", ROBLOX_UA)
            .send()
            .await
            .map_err(|_| format!("Could not download {}", pkg))?
            .bytes()
            .await
            .map_err(|e| format!("Read error while downloading {}: {}", pkg, e))?;
        let tmp = tempfile::NamedTempFile::new().map_err(|_| format!("Could not create temp file for {}", pkg))?;
        std::fs::write(tmp.path(), &bytes).map_err(|_| format!("Could not create temp file for {}", pkg))?;
        let dir = extract_dir_unresolved(destination, pkg);
        std::fs::create_dir_all(&dir).map_err(|e| format!("Could not create extraction directory: {}", e))?;
        let mut zip = zip::ZipArchive::new(std::fs::File::open(tmp.path()).map_err(|e| e.to_string())?)
            .map_err(|e| format!("Malformed zip archive: {}", e))?;
        for j in 0..zip.len() {
            let mut entry = zip.by_index(j).map_err(|e| format!("zip entry error: {}", e))?;
            let Some(rel) = entry.enclosed_name() else { return Err("bad filename".into()) };
            let out = dir.join(rel);
            if entry.is_dir() {
                std::fs::create_dir_all(&out).map_err(|_| "Could not create file".to_string())?;
                continue;
            }
            if let Some(p) = out.parent() {
                std::fs::create_dir_all(p).map_err(|_| "Could not create file".to_string())?;
            }
            let mut f = std::fs::File::create(&out).map_err(|_| "Could not create file".to_string())?;
            std::io::copy(&mut entry, &mut f).map_err(|_| "Could not write file".to_string())?;
        }
        let _ = app.emit(
            progress_event,
            p8c4j6h3 { bootstrapper_id: bootstrapper_id.into(), current: i as u64 + 1, total, current_file: pkg.clone() },
        );
    }
    std::fs::write(destination.join("AppSettings.xml"), app_settings_xml_unresolved())
        .map_err(|e| format!("Could not write AppSettings.xml: {}", e))?;
    if !destination.join("RobloxPlayerBeta.exe").exists() {
        return Err("Installation is incomplete. RobloxPlayerBeta.exe was not found.".into());
    }
    Ok(())
}

#[tauri::command]
pub async fn download_roblox_version(app: AppHandle, version: Option<String>, destination: String) -> Result<(), String> {
    let version = match version {
        Some(v) if !v.is_empty() => v,
        _ => latest_version_0x140340370()
            .await
            .map_err(|_| "Could not determine the latest Roblox version".to_string())?
            .client_version_upload,
    };
    install_version_0x140338d70(&app, &version, Path::new(&destination), "robloxdownloader://progress", "").await
}

fn target_dir_unresolved(folder: &Path, from_version_path: Option<&str>, version: &str) -> PathBuf {
    let _ = (from_version_path, version);
    folder.to_path_buf()
}

#[tauri::command]
pub async fn m3c7n1v5(
    app: AppHandle,
    bootstrapper_path: String,
    bootstrapper_id: String,
    from_version_path: Option<String>,
) -> Result<(), String> {
    let folder = PathBuf::from(&bootstrapper_path);
    if !folder.exists() {
        let _ = app.emit(
            "robmanager://failed",
            f9d2g5k8 { bootstrapper_id: bootstrapper_id.clone(), error: "Bootstrapper folder no longer exists".into() },
        );
        return Err("Bootstrapper folder no longer exists".into());
    }
    let latest = latest_version_0x140340370().await?;
    let dest = target_dir_unresolved(&folder, from_version_path.as_deref(), &latest.client_version_upload);
    match install_version_0x140338d70(&app, &latest.client_version_upload, &dest, "robmanager://progress", &bootstrapper_id).await {
        Ok(()) => {
            let _ = app.emit(
                "robmanager://done",
                q3b7t1v5 { bootstrapper_id, hash: latest.client_version_upload },
            );
            Ok(())
        }
        Err(e) => {
            let _ = app.emit("robmanager://failed", f9d2g5k8 { bootstrapper_id, error: e.clone() });
            Err(e)
        }
    }
}

#[tauri::command]
pub async fn r9b3v7m2() -> Result<Vec<r7m3v9p2>, String> {
    discover_bootstrappers_unresolved_0x1405ecb70()
}

fn discover_bootstrappers_unresolved_0x1405ecb70() -> Result<Vec<r7m3v9p2>, String> {
    Ok(Vec::new())
}

#[tauri::command]
pub async fn b6w2m5x9(exe_path: String) -> Result<(), String> {
    use windows::core::{w, HSTRING};
    use windows::Win32::UI::Shell::ShellExecuteW;
    use windows::Win32::UI::WindowsAndMessaging::SW_SHOWNORMAL;
    let r = unsafe { ShellExecuteW(None, w!("open"), &HSTRING::from(exe_path.as_str()), None, None, SW_SHOWNORMAL) };
    if r.0 as isize <= 32 {
        return Err("Error: ".into());
    }
    Ok(())
}

#[tauri::command]
pub async fn c8x3k7p1(folder_path: String) -> Result<(), String> {
    let p = Path::new(&folder_path);
    if !p.exists() {
        return Err("Bootstrapper folder no longer exists".into());
    }
    std::fs::remove_dir_all(p).map_err(|e| format!("Could not uninstall: {}", e))
}

#[tauri::command]
pub async fn c6f9g2h7(cache_dir: String) -> Result<(), String> {
    let dir = Path::new(&cache_dir);
    if !dir.is_absolute() {
        return Err("path must be absolute".into());
    }
    let patched = dir.join("RobloxPlayerBeta.dll");
    let original = dir.join("_RobloxPlayerBeta.dll");
    let marker = dir.join("Patched.txt");
    if !original.exists() || !marker.exists() {
        return Err("error: Missing the files to revert".into());
    }
    std::fs::remove_file(&patched).map_err(|e| format!("Error: {}", e))?;
    std::fs::rename(&original, &patched).map_err(|e| format!("Error: {}", e))?;
    std::fs::remove_file(&marker).map_err(|e| format!("Error: {}", e))
}
