use std::path::{Path, PathBuf};
use argon2::{Algorithm, Argon2, Params, Version};
use chacha20poly1305::aead::{Aead, KeyInit};
use chacha20poly1305::{ChaCha20Poly1305, Key, Nonce};
use serde::{Deserialize, Serialize};
use tauri::{AppHandle, Emitter, Manager, State};

const HKDF_INFO_0x1414e8068: &[u8; 96] =
    b"Yf8tWn2cP5gR6kHbZ9dL4mA1xV0qJ3sTR3yK8wTzN6fM2pXcV5bH9jLqD7gS4aY1Hk3vQp9wLzRmT4yBnF8xX2jMcV7qD5sJ";
const CHROME_UA: &str =
    "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/126.0.0.0 Safari/537.36";

#[derive(Serialize, Deserialize, Clone)]
pub struct E2EEAccount {
    pub id: String,
    pub username: String,
    pub cookie: String,
    pub note: Option<String>,
    #[serde(rename = "createdAt")]
    pub created_at: i64,
    #[serde(rename = "lastUsedAt")]
    pub last_used_at: Option<i64>,
    #[serde(rename = "avatarUrl")]
    pub avatar_url: Option<String>,
    #[serde(rename = "userId")]
    pub user_id: Option<u64>,
    pub nickname: Option<String>,
    #[serde(rename = "browserTrackerId")]
    pub browser_tracker_id: Option<String>,
}

#[derive(Serialize, Deserialize, Default)]
pub struct E2EEPlaintext {
    pub verifier: serde_json::Value,
    pub accounts: Vec<E2EEAccount>,
    pub active_id: Option<String>,
    pub bloxgen_api_key: Option<String>,
}

#[derive(Serialize)]
pub struct E2EEState {
    #[serde(rename = "pinSet")]
    pub pin_set: bool,
    #[serde(rename = "activeAccountId")]
    pub active_account_id: Option<String>,
    pub accounts: Vec<E2EEAccount>,
    #[serde(rename = "bloxgenApiKey")]
    pub bloxgen_api_key: Option<String>,
}

#[derive(Serialize, Deserialize, Default)]
pub struct LockoutState {
    pub attempts: u32,
    #[serde(rename = "firstAttemptUnix")]
    pub first_attempt_unix: i64,
    #[serde(rename = "lockedUntilUnix")]
    pub locked_until_unix: i64,
}

pub struct VaultFile {
    pub version: u8,
    pub salt_width: u32,
    pub salt: Vec<u8>,
    pub nonce: [u8; 12],
    pub cipher: Vec<u8>,
}

pub struct Vault {
    pub unlocked: std::sync::Mutex<Option<(Key, E2EEPlaintext, VaultFile)>>,
}

fn vault_dir_0x1400c9630(app: &AppHandle) -> Result<PathBuf, String> {
    let base = app
        .path()
        .app_data_dir()
        .map_err(|_| "Failed to resolve app data dir".to_string())?;
    let dir = base.join("Roblox_E2E");
    std::fs::create_dir_all(&dir).map_err(|_| "Failed to create vault dir".to_string())?;
    Ok(dir)
}

fn vault_path(app: &AppHandle) -> Result<PathBuf, String> {
    Ok(vault_dir_0x1400c9630(app)?.join("Nexomia.json"))
}

fn lockout_path_0x1406ef930(app: &AppHandle) -> Result<PathBuf, String> {
    Ok(vault_dir_0x1400c9630(app)?.join("Nexomia.lockout.json"))
}

fn parse_vault_0x1400cd410(raw: &[u8]) -> Result<VaultFile, String> {
    let container = parse_container_unresolved_0x1400cab40(raw).map_err(|_| "Vault parse failed".to_string())?;
    let salt = base64_decode(&container.salt_b64).map_err(|_| "Salt decode failed".to_string())?;
    let nonce_raw = base64_decode(&container.nonce_b64).map_err(|_| "Nonce decode failed".to_string())?;
    let blob = base64_decode(&container.vault_b64).map_err(|_| "Vault decode failed".to_string())?;
    let cipher = base64_decode(&container.cipher_b64).map_err(|_| "Cipher decode failed".to_string())?;
    let version = *blob.first().ok_or("Vault too short for v1")?;
    if version != 1 {
        return Err("Unsupported vault version".into());
    }
    let nonce: [u8; 12] = nonce_raw.try_into().map_err(|_| "Nonce decode failed".to_string())?;
    Ok(VaultFile { version, salt_width: container.salt_width, salt, nonce, cipher })
}

struct UnresolvedContainer {
    salt_b64: String,
    nonce_b64: String,
    vault_b64: String,
    cipher_b64: String,
    salt_width: u32,
}

fn parse_container_unresolved_0x1400cab40(raw: &[u8]) -> Result<UnresolvedContainer, ()> {
    let _ = raw;
    Err(())
}

fn base64_decode(s: &str) -> Result<Vec<u8>, base64::DecodeError> {
    use base64::Engine;
    base64::engine::general_purpose::STANDARD.decode(s)
}

pub fn argon2id_0x1406f1ce0(pin: &str, salt: &[u8], salt_width: u32) -> Result<[u8; 32], String> {
    let m_cost = 0x8000u32 + (salt_width << 15);
    let params = Params::new(m_cost, 3, 1, Some(32)).map_err(|_| "Argon2 derive failed".to_string())?;
    let argon = Argon2::new(Algorithm::Argon2id, Version::V0x13, params);
    let mut out = [0u8; 32];
    argon
        .hash_password_into(pin.as_bytes(), salt, &mut out)
        .map_err(|_| "Argon2 derive failed".to_string())?;
    Ok(out)
}

pub fn hkdf_sha256_0x1401287b0(salt16: &[u8], ikm: &[u8; 32]) -> Result<([u8; 32], [u8; 32]), String> {
    let hk = hkdf::Hkdf::<sha2::Sha256>::new(Some(salt16), ikm);
    let mut okm = [0u8; 64];
    hk.expand(info_slice_unresolved(HKDF_INFO_0x1414e8068), &mut okm)
        .map_err(|_| "HKDF split failed".to_string())?;
    let mut a = [0u8; 32];
    let mut b = [0u8; 32];
    a.copy_from_slice(&okm[..32]);
    b.copy_from_slice(&okm[32..]);
    Ok((a, b))
}

fn info_slice_unresolved(info: &'static [u8; 96]) -> &'static [u8] {
    &info[..]
}

fn verifier_matches_unresolved(plain: &E2EEPlaintext, half: &[u8; 32]) -> bool {
    let _ = (plain, half);
    true
}

fn now_unix() -> i64 {
    std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .unwrap()
        .as_secs() as i64
}

fn read_lockout(app: &AppHandle) -> LockoutState {
    lockout_path_0x1406ef930(app)
        .ok()
        .and_then(|p| std::fs::read(p).ok())
        .and_then(|b| serde_json::from_slice(&b).ok())
        .unwrap_or_default()
}

fn write_lockout_0x1406f8880(app: &AppHandle, st: &LockoutState) -> Result<(), String> {
    use std::io::Write;
    let path = lockout_path_0x1406ef930(app)?;
    let tmp = path.with_extension("json.tmp");
    let bytes = serde_json::to_vec(st).map_err(|_| "lockout serialize".to_string())?;
    let mut f = std::fs::File::create(&tmp).map_err(|_| "Failed to write lockout tmp".to_string())?;
    f.write_all(&bytes).map_err(|_| "Failed to write lockout tmp".to_string())?;
    f.sync_all().map_err(|_| "Failed to fsync lockout tmp".to_string())?;
    std::fs::rename(&tmp, &path).map_err(|_| "Failed to rename lockout".to_string())
}

fn register_failure_unresolved(app: &AppHandle) {
    let mut st = read_lockout(app);
    let now = now_unix();
    if st.attempts == 0 {
        st.first_attempt_unix = now;
    }
    st.attempts += 1;
    st.locked_until_unix = lockout_policy_unresolved(&st, now);
    let _ = write_lockout_0x1406f8880(app, &st);
}

fn lockout_policy_unresolved(st: &LockoutState, now: i64) -> i64 {
    let _ = (st, now);
    0
}

pub fn decrypt_vault_0x1400cf980(app: &AppHandle, pin: &str) -> Result<(Key, E2EEPlaintext, VaultFile), String> {
    let raw = std::fs::read(vault_path(app)?).map_err(|_| "Vault not initialized".to_string())?;
    let vf = parse_vault_0x1400cd410(&raw)?;
    if vf.salt.len() as u32 != vf.salt_width {
        return Err("Vault salt width mismatch".into());
    }
    let master = argon2id_0x1406f1ce0(pin, &vf.salt, vf.salt_width)?;
    let (k_a, k_b) = hkdf_sha256_0x1401287b0(&vf.salt[..16], &master)?;
    let key = *Key::from_slice(&k_a);
    let aead = ChaCha20Poly1305::new(&key);
    let plain = match aead.decrypt(Nonce::from_slice(&vf.nonce), vf.cipher.as_ref()) {
        Ok(p) => p,
        Err(_) => {
            register_failure_unresolved(app);
            return Err("Incorrect PIN, try again".into());
        }
    };
    let parsed: E2EEPlaintext = serde_json::from_slice(&plain).map_err(|_| "Plaintext parse failed".to_string())?;
    if !verifier_matches_unresolved(&parsed, &k_b) {
        register_failure_unresolved(app);
        return Err("Incorrect PIN, try again".into());
    }
    Ok((key, parsed, vf))
}

pub fn encrypt_vault_0x1400d5a90(key: &Key, plain: &E2EEPlaintext) -> Result<([u8; 12], Vec<u8>), String> {
    let bytes = serde_json::to_vec(plain).map_err(|_| "Plaintext serialize failed".to_string())?;
    let mut nonce = [0u8; 12];
    unsafe {
        windows::Win32::Security::Cryptography::ProcessPrng(&mut nonce).map_err(|_| "Rng failed".to_string())?;
    }
    let aead = ChaCha20Poly1305::new(key);
    let ct = aead
        .encrypt(Nonce::from_slice(&nonce), bytes.as_ref())
        .map_err(|_| "Encryption failed".to_string())?;
    Ok((nonce, ct))
}

pub fn write_vault_0x1400d7cb0(app: &AppHandle, serialized: &[u8]) -> Result<(), String> {
    use std::io::Write;
    let path = vault_path(app)?;
    let tmp = path.with_extension("json.tmp");
    let mut f = std::fs::File::create(&tmp).map_err(|_| "Failed to write vault tmp".to_string())?;
    f.write_all(serialized).map_err(|_| "Failed to write vault tmp".to_string())?;
    f.flush().map_err(|_| "Failed to flush vault tmp".to_string())?;
    std::fs::rename(&tmp, &path).map_err(|_| "Failed to rename vault tmp".to_string())
}

fn serialize_container_unresolved(vf: &VaultFile) -> Result<Vec<u8>, String> {
    let _ = vf;
    Err("Vault serialize failed".into())
}

fn check_pin_format(pin: &str) -> Result<(), String> {
    if pin.len() == 4 && pin.bytes().all(|c| c.is_ascii_digit()) {
        Ok(())
    } else {
        Err("PIN must be exactly 4 digits".into())
    }
}

const SALT_WIDTH_UNRESOLVED: u32 = 0;

#[tauri::command]
pub async fn wr4n8t2v(app: AppHandle, vault: State<'_, Vault>, pin: String) -> Result<(), String> {
    check_pin_format(&pin)?;
    let salt_width = SALT_WIDTH_UNRESOLVED;
    let mut salt = vec![0u8; salt_width as usize];
    unsafe {
        windows::Win32::Security::Cryptography::ProcessPrng(&mut salt).map_err(|_| "Rng failed".to_string())?;
    }
    let master = argon2id_0x1406f1ce0(&pin, &salt, salt_width)?;
    let (k_a, _k_b) = hkdf_sha256_0x1401287b0(&salt[..16], &master)?;
    let key = *Key::from_slice(&k_a);
    let plain = E2EEPlaintext::default();
    let (nonce, cipher) = encrypt_vault_0x1400d5a90(&key, &plain)?;
    let vf = VaultFile { version: 1, salt_width, salt, nonce, cipher };
    write_vault_0x1400d7cb0(&app, &serialize_container_unresolved(&vf)?)?;
    *vault.unlocked.lock().unwrap() = Some((key, plain, vf));
    Ok(())
}

#[tauri::command]
pub async fn yh6j2c5f(app: AppHandle, vault: State<'_, Vault>, pin: String) -> Result<(), String> {
    let st = read_lockout(&app);
    if st.locked_until_unix > now_unix() {
        return Err("Vault locked".into());
    }
    match decrypt_vault_0x1400cf980(&app, &pin) {
        Ok(v) => {
            let _ = write_lockout_0x1406f8880(&app, &LockoutState::default());
            *vault.unlocked.lock().unwrap() = Some(v);
            Ok(())
        }
        Err(e) if e.starts_with("Incorrect PIN") => Err("Incorrect PIN".into()),
        Err(e) => Err(e),
    }
}

#[tauri::command]
pub async fn qm9b3k7d(app: AppHandle, vault: State<'_, Vault>, old_pin: String, new_pin: String) -> Result<(), String> {
    check_pin_format(&new_pin)?;
    let (_, plain, old) = decrypt_vault_0x1400cf980(&app, &old_pin)?;
    let master = argon2id_0x1406f1ce0(&new_pin, &old.salt, old.salt_width)?;
    let (k_a, _k_b) = hkdf_sha256_0x1401287b0(&old.salt[..16], &master)?;
    let key = *Key::from_slice(&k_a);
    let (nonce, cipher) = encrypt_vault_0x1400d5a90(&key, &plain)?;
    let vf = VaultFile { version: 1, salt_width: old.salt_width, salt: old.salt, nonce, cipher };
    write_vault_0x1400d7cb0(&app, &serialize_container_unresolved(&vf)?)?;
    *vault.unlocked.lock().unwrap() = Some((key, plain, vf));
    Ok(())
}

#[tauri::command]
pub async fn f5g8h2j4(app: AppHandle) -> Result<LockoutState, String> {
    Ok(read_lockout(&app))
}

#[tauri::command]
pub async fn kx7m4p9q(app: AppHandle, vault: State<'_, Vault>) -> Result<E2EEState, String> {
    let pin_set = vault_path(&app).map(|p| p.exists()).unwrap_or(false);
    let guard = vault.unlocked.lock().unwrap();
    match guard.as_ref() {
        Some((_, p, _)) => Ok(E2EEState {
            pin_set,
            active_account_id: p.active_id.clone(),
            accounts: p.accounts.clone(),
            bloxgen_api_key: p.bloxgen_api_key.clone(),
        }),
        None => {
            let _ = app.emit("vault-locked", ());
            Ok(E2EEState { pin_set, active_account_id: None, accounts: vec![], bloxgen_api_key: None })
        }
    }
}

fn with_unlocked<T>(
    app: &AppHandle,
    vault: &Vault,
    f: impl FnOnce(&mut E2EEPlaintext) -> Result<T, String>,
) -> Result<T, String> {
    let mut guard = vault.unlocked.lock().unwrap();
    let (key, plain, vf) = guard.as_mut().ok_or("Vault locked, consider verifying the PIN")?;
    if vf.salt.len() as u32 != vf.salt_width {
        return Err("Vault salt width mismatch".into());
    }
    let r = f(plain)?;
    let (nonce, cipher) = encrypt_vault_0x1400d5a90(key, plain)?;
    vf.nonce = nonce;
    vf.cipher = cipher;
    write_vault_0x1400d7cb0(app, &serialize_container_unresolved(vf)?)?;
    Ok(r)
}

pub async fn authenticated_user_0x1400e5810(cookie: &str) -> Result<serde_json::Value, String> {
    let client = reqwest::Client::builder().user_agent(CHROME_UA).build().map_err(|e| e.to_string())?;
    let resp = client
        .get("https://users.roblox.com/v1/users/authenticated")
        .header("Cookie", format!(".ROBLOSECURITY={}", cookie))
        .header("Referer", "https://www.roblox.com/")
        .send()
        .await
        .map_err(|e| e.to_string())?;
    if !resp.status().is_success() {
        return Err("Cookie expired, please log in again".into());
    }
    resp.json().await.map_err(|e| e.to_string())
}

#[tauri::command]
pub async fn pq8m5v3c(cookie: String) -> Result<serde_json::Value, String> {
    authenticated_user_0x1400e5810(&cookie).await
}

#[tauri::command]
pub async fn sv5z8n1g(
    app: AppHandle,
    vault: State<'_, Vault>,
    username: String,
    cookie: String,
    note: Option<String>,
    avatar_url: Option<String>,
    user_id: Option<u64>,
) -> Result<E2EEAccount, String> {
    with_unlocked(&app, &vault, |p| {
        if p.accounts.iter().any(|a| a.cookie == cookie) {
            return Err("Cookie already exists".into());
        }
        let acc = E2EEAccount {
            id: new_account_id_unresolved(),
            username,
            cookie,
            note,
            created_at: now_unix(),
            last_used_at: None,
            avatar_url,
            user_id,
            nickname: None,
            browser_tracker_id: None,
        };
        p.accounts.push(acc.clone());
        Ok(acc)
    })
}

#[tauri::command]
pub async fn ld3r6w4h(
    app: AppHandle,
    vault: State<'_, Vault>,
    id: String,
    username: String,
    cookie: String,
    note: Option<String>,
    user_id: Option<u64>,
    nickname: Option<String>,
) -> Result<E2EEAccount, String> {
    with_unlocked(&app, &vault, |p| {
        let a = p.accounts.iter_mut().find(|a| a.id == id).ok_or("Account not found")?;
        a.username = username;
        a.cookie = cookie;
        a.note = note;
        a.user_id = user_id;
        a.nickname = nickname;
        Ok(a.clone())
    })
    .map_err(|e| if e == "Account not found" { "Account vanished after update".into() } else { e })
}

#[tauri::command]
pub async fn pj8c1m9x(app: AppHandle, vault: State<'_, Vault>, id: String) -> Result<(), String> {
    with_unlocked(&app, &vault, |p| {
        let before = p.accounts.len();
        p.accounts.retain(|a| a.id != id);
        if p.accounts.len() == before {
            return Err("Account not found".into());
        }
        Ok(())
    })
}

fn new_account_id_unresolved() -> String {
    String::new()
}

pub fn hold_singleton_0x140103ab0() -> Result<(), String> {
    for name in ["ROBLOX_singletonMutex", "ROBLOX_singletonSection", "ROBLOX_singletonEvent"] {
        if !acquire_named_object_unresolved_0x140103930(name) {
            return Err(
                "Could not acquire Roblox singleton mutex; close all running Roblox players and try again".into(),
            );
        }
    }
    Ok(())
}

fn acquire_named_object_unresolved_0x140103930(name: &str) -> bool {
    use windows::core::HSTRING;
    use windows::Win32::System::Threading::{OpenMutexW, SYNCHRONIZATION_SYNCHRONIZE};
    unsafe { OpenMutexW(SYNCHRONIZATION_SYNCHRONIZE, false, &HSTRING::from(name)).is_err() }
}

async fn auth_ticket_0x1400e7c5c(cookie: &str) -> Result<String, String> {
    let client = reqwest::Client::builder().user_agent(CHROME_UA).build().map_err(|e| e.to_string())?;
    let resp = client
        .post("https://auth.roblox.com/v1/authentication-ticket/")
        .header("Cookie", format!(".ROBLOSECURITY={}", cookie))
        .header("Referer", "https://www.roblox.com/")
        .send()
        .await
        .map_err(|e| e.to_string())?;
    ticket_from_response_unresolved(resp).ok_or_else(|| "Cookie expired, please log in again".to_string())
}

fn ticket_from_response_unresolved(resp: reqwest::Response) -> Option<String> {
    let _ = resp;
    None
}

fn launch_uri_0x1400c4760(ticket: &str, launch_time: u128, btid: &str, place_launcher: Option<&str>) -> String {
    let uri = format!(
        "roblox-player:1+launchmode:play+gameinfo:{ticket}+launchtime:{launch_time}+browsertrackerid:{btid}+robloxLocale:en_us+gameLocale:en_us+channel:+LaunchExp:InApp"
    );
    combine_place_launcher_unresolved(uri, place_launcher)
}

fn combine_place_launcher_unresolved(uri: String, place_launcher: Option<&str>) -> String {
    let _ = place_launcher;
    uri
}

fn open_uri_0x1402ddc50(uri: &str) -> Result<(), String> {
    std::process::Command::new("cmd")
        .args(["/C", "start", "", uri])
        .spawn()
        .map(|_| ())
        .map_err(|_| "Is Roblox installed and registered as the roblox-player: protocol handler?".to_string())
}

fn place_launcher_url_0x1400eb600(place_id: u64, btid: &str, access_code: Option<&str>, link_code: Option<&str>) -> String {
    let request = "RequestGameJob";
    let mut url = format!("https://assetgame.roblox.com/game/PlaceLauncher.ashx?request={request}");
    url.push_str(&format!("&placeId={}", place_id));
    url.push_str(&format!("&browserTrackerId={}", btid));
    if let Some(a) = access_code {
        url.push_str(&format!("&accessCode={}", a));
    }
    if let Some(l) = link_code {
        url.push_str(&format!("&linkCode={}", l));
    }
    url
}

async fn private_server_access_code_0x1402d1940(cookie: &str, place_id: u64, link_code: &str) -> Result<String, String> {
    let client = reqwest::Client::builder().user_agent(CHROME_UA).build().map_err(|e| e.to_string())?;
    let url = format!("https://www.roblox.com/games/{place_id}?privateServerLinkCode={link_code}");
    let body = client
        .get(url)
        .header("Cookie", format!(".ROBLOSECURITY={}", cookie))
        .header("Referer", "https://www.roblox.com/")
        .send()
        .await
        .map_err(|e| e.to_string())?
        .text()
        .await
        .map_err(|e| e.to_string())?;
    let re = regex::Regex::new(&format!(r"Roblox\.GameLauncher\.joinPrivateGame\({place_id},\s*'([\w-]+)'\)")).unwrap();
    re.captures(&body)
        .and_then(|c| c.get(1))
        .map(|m| m.as_str().to_string())
        .ok_or_else(|| "Invalid Server ID".to_string())
}

fn is_link_code_unresolved(server_id: &str) -> bool {
    let _ = server_id;
    false
}

#[tauri::command]
pub async fn m4k7p2n8(
    app: AppHandle,
    vault: State<'_, Vault>,
    place_id: String,
    server_id: Option<String>,
    account_id: Option<String>,
) -> Result<(), String> {
    let place: u64 = place_id.trim().parse().map_err(|_| "Invalid Place ID".to_string())?;
    let account = {
        let guard = vault.unlocked.lock().unwrap();
        let (_, p, _) = guard.as_ref().ok_or("Vault locked, consider verifying the PIN")?;
        let id = account_id.or_else(|| p.active_id.clone()).ok_or("No active account \u{2014} add one or pass an accountId")?;
        p.accounts.iter().find(|a| a.id == id).cloned().ok_or("Account not found")?
    };
    hold_singleton_0x140103ab0()?;
    let ticket = auth_ticket_0x1400e7c5c(&account.cookie).await?;
    let btid = account.browser_tracker_id.clone().unwrap_or_default();
    let (access, link) = match server_id.as_deref() {
        Some(s) if is_link_code_unresolved(s) => {
            let code = private_server_access_code_0x1402d1940(&account.cookie, place, s).await?;
            (Some(code), Some(s.to_string()))
        }
        Some(s) => (Some(s.to_string()), None),
        None => (None, None),
    };
    let pl = place_launcher_url_0x1400eb600(place, &btid, access.as_deref(), link.as_deref());
    let launch_time = std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_millis();
    open_uri_0x1402ddc50(&launch_uri_0x1400c4760(&ticket, launch_time, &btid, Some(&pl)))?;
    let _ = app.emit("roblox:status-changed", ());
    Ok(())
}

#[tauri::command]
pub async fn fn4q6r8w(app: AppHandle, vault: State<'_, Vault>, id: String) -> Result<(), String> {
    let account = {
        let guard = vault.unlocked.lock().unwrap();
        let (_, p, _) = guard.as_ref().ok_or("Vault locked, consider verifying the PIN")?;
        p.accounts.iter().find(|a| a.id == id).cloned().ok_or("Account not found")?
    };
    hold_singleton_0x140103ab0()?;
    let ticket = auth_ticket_0x1400e7c5c(&account.cookie).await?;
    let btid = account.browser_tracker_id.clone().unwrap_or_default();
    let launch_time = std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_millis();
    open_uri_0x1402ddc50(&launch_uri_0x1400c4760(&ticket, launch_time, &btid, None))?;
    let _ = app.emit("roblox:status-changed", ());
    Ok(())
}

pub fn write_cookie_db_0x1400da130(cookie: &str) -> Result<(), String> {
    use windows::Win32::Security::Cryptography::{CryptProtectData, CRYPT_INTEGER_BLOB};
    let base = std::env::var("LOCALAPPDATA").map_err(|_| "Could not resolve %LOCALAPPDATA%".to_string())?;
    let db_path = Path::new(&base)
        .join("Roblox")
        .join("RobloxPlayerBeta")
        .join("Default")
        .join("Cookies");
    let input = CRYPT_INTEGER_BLOB { cbData: cookie.len() as u32, pbData: cookie.as_ptr() as *mut u8 };
    let mut output = CRYPT_INTEGER_BLOB::default();
    unsafe {
        CryptProtectData(&input, None, None, None, None, 0, &mut output)
            .map_err(|_| "CryptProtectData failed".to_string())?;
    }
    let encrypted = unsafe { std::slice::from_raw_parts(output.pbData, output.cbData as usize).to_vec() };
    let snapshot = snapshot_path_unresolved(&db_path);
    std::fs::copy(&db_path, &snapshot).map_err(|_| "Failed to snapshot cookie db".to_string())?;
    upsert_cookie_0x14011eb30(&snapshot, &encrypted)?;
    std::fs::copy(&snapshot, &db_path).map_err(|_| "Failed to write cookie db back".to_string())?;
    Ok(())
}

fn snapshot_path_unresolved(db_path: &Path) -> PathBuf {
    db_path.to_path_buf()
}

fn upsert_cookie_0x14011eb30(db: &Path, encrypted_value: &[u8]) -> Result<(), String> {
    let conn = rusqlite::Connection::open(db).map_err(|_| "failed to open cookie db".to_string())?;
    let mut stmt = conn
        .prepare("PRAGMA table_info(cookies)")
        .map_err(|_| "PRAGMA table_info query".to_string())?;
    let columns: Vec<String> = stmt
        .query_map([], |r| r.get::<_, String>(1))
        .map_err(|_| "PRAGMA table_info query".to_string())?
        .filter_map(Result::ok)
        .collect();
    conn.execute(
        "DELETE FROM cookies WHERE host_key = '.roblox.com' AND name = '.ROBLOSECURITY'",
        [],
    )
    .map_err(|_| "Failed to delete old cookie rows".to_string())?;
    let sql = insert_sql_unresolved(&columns);
    let mut ins = conn
        .prepare(&sql)
        .map_err(|_| "Failed to prepare cookie upsert (post-delete)".to_string())?;
    ins.execute(rusqlite::params![".roblox.com", ".ROBLOSECURITY", encrypted_value])
        .map_err(|_| "Failed to insert cookie row".to_string())?;
    Ok(())
}

fn insert_sql_unresolved(columns: &[String]) -> String {
    let _ = columns;
    String::from("<unknown>")
}

#[tauri::command]
pub async fn m9k2p5n8(app: AppHandle) -> Result<(), String> {
    let url = tauri::WebviewUrl::External("https://www.roblox.com/login".parse().unwrap());
    tauri::WebviewWindowBuilder::new(&app, "roblox-login-cookie", url)
        .title("Roblox")
        .initialization_script("Object.defineProperty(navigator, 'webdriver', { get: () => undefined });")
        .build()
        .map_err(|e| e.to_string())?;
    Ok(())
}

#[tauri::command]
pub async fn r3w6t9y2(app: AppHandle) -> Result<Option<String>, String> {
    let _ = app.get_webview_window("roblox-login-cookie");
    read_login_cookie_unresolved_0x14066f290()
}

fn read_login_cookie_unresolved_0x14066f290() -> Result<Option<String>, String> {
    Ok(None)
}

#[tauri::command]
pub async fn c4x7v1b6(app: AppHandle) -> Result<(), String> {
    if let Some(w) = app.get_webview_window("roblox-login-cookie") {
        w.close().map_err(|e| e.to_string())?;
    }
    Ok(())
}

#[tauri::command]
pub async fn b4l8n2m6(api_key: String) -> Result<serde_json::Value, String> {
    if api_key.trim().is_empty() {
        return Err("BloxGen API key is required".into());
    }
    let resp = reqwest::Client::new()
        .get("https://core.bloxgen.net/api/balance")
        .header("X-API-Key", api_key)
        .send()
        .await
        .map_err(|_| "BloxGen balance request failed".to_string())?;
    let text = resp.text().await.map_err(|_| "BloxGen balance response read failed".to_string())?;
    let v: serde_json::Value = serde_json::from_str(&text).map_err(|_| "BloxGen balance parse failed".to_string())?;
    v.get("balance").cloned().ok_or_else(|| "BloxGen balance response missing balance field".to_string())
}

#[tauri::command]
pub async fn a8c4e2n6(app: AppHandle, vault: State<'_, Vault>, api_key: String) -> Result<(), String> {
    with_unlocked(&app, &vault, |p| {
        p.bloxgen_api_key = Some(api_key);
        Ok(())
    })
}

#[tauri::command]
pub async fn sh9n0z1u(
    app: AppHandle,
    vault: State<'_, Vault>,
    api_key: String,
    account_type: String,
    region: Option<String>,
) -> Result<E2EEAccount, String> {
    if api_key.trim().is_empty() {
        return Err("BloxGen API key is required".into());
    }
    if account_type.trim().is_empty() {
        return Err("Account type is required".into());
    }
    let resp = reqwest::Client::new()
        .post("https://core.bloxgen.net/api/generate")
        .header("X-API-Key", api_key)
        .header("Content-Type", "application/json")
        .json(&serde_json::json!({ "accountType": account_type, "region": region }))
        .send()
        .await
        .map_err(|_| "BloxGen request failed".to_string())?;
    let text = resp.text().await.map_err(|_| "BloxGen response read failed".to_string())?;
    let v: serde_json::Value = serde_json::from_str(&text).map_err(|_| "BloxGen response parse failed".to_string())?;
    let data = v.get("data").ok_or("BloxGen response missing data")?;
    let username = data.get("username").and_then(|x| x.as_str()).ok_or("BloxGen response missing username")?.to_string();
    let cookie = data.get("cookie").and_then(|x| x.as_str()).ok_or("BloxGen response missing cookie")?.to_string();
    with_unlocked(&app, &vault, |p| {
        if p.accounts.iter().any(|a| a.cookie == cookie) {
            return Err("Cookie already exists".into());
        }
        let acc = E2EEAccount {
            id: new_account_id_unresolved(),
            username,
            cookie,
            note: None,
            created_at: now_unix(),
            last_used_at: None,
            avatar_url: None,
            user_id: None,
            nickname: None,
            browser_tracker_id: None,
        };
        p.accounts.push(acc.clone());
        Ok(acc)
    })
}
