use std::path::{Path, PathBuf};
use tauri::{AppHandle, Emitter, Manager, State};
use windows::Win32::Foundation::{CloseHandle, GetLastError};
use windows::Win32::System::Threading::{
    CreateProcessW, CREATE_NO_WINDOW, PROCESS_INFORMATION, STARTF_USESHOWWINDOW, STARTUPINFOW,
};

const UNKNOWN_CMDLINE_LAYOUT: &str = "<unknown>";

fn bin_dir_0x1401b9cd0(app: &AppHandle) -> PathBuf {
    app.path().app_local_data_dir().unwrap().join("Bin")
}

fn logs_dir_0x1402cc760(app: &AppHandle) -> PathBuf {
    app.path().app_local_data_dir().unwrap().join("Logs")
}

fn spawn_hidden_0x1402cd070(cmdline: &str) -> Result<u32, String> {
    let mut wide: Vec<u16> = cmdline.encode_utf16().chain(std::iter::once(0)).collect();
    let mut si = STARTUPINFOW::default();
    si.cb = 0x68;
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = 0;
    let mut pi = PROCESS_INFORMATION::default();
    let ok = unsafe {
        CreateProcessW(
            None,
            windows::core::PWSTR(wide.as_mut_ptr()),
            None,
            None,
            false,
            CREATE_NO_WINDOW,
            None,
            None,
            &si,
            &mut pi,
        )
    };
    if ok.is_err() {
        let code = unsafe { GetLastError() };
        return Err(format!("Error: {:?}", code));
    }
    unsafe {
        let _ = CloseHandle(pi.hThread);
    }
    Ok(pi.dwProcessId)
}

#[tauri::command]
pub async fn m3n6o9p4(
    app: AppHandle,
    session: State<'_, crate::commands::Session>,
    qst: String,
    args: Vec<String>,
) -> Result<(), String> {
    crate::commands::check_qst(&session, &serde_json::json!({ "qst": qst }))?;
    let clients = crate::bridge::list_roblox_processes_0x140246460().await;
    if clients.is_empty() {
        return Err("Roblox is not running".into());
    }
    let bin = bin_dir_0x1401b9cd0(&app);
    let injector = bin.join("Injector.exe");
    let module = bin.join("Nexomia.dll");
    if !module.exists() {
        return Err(format!("::miss_m::Module not found at {}", module.display()));
    }
    if !injector.exists() {
        return Err(format!("::miss_i::Injector not found at {}", injector.display()));
    }
    let logs = logs_dir_0x1402cc760(&app);
    let _ = std::fs::create_dir_all(&logs);
    let stamp = std::time::SystemTime::now();
    let nonce = process_prng_0x1402ca489();
    let cmdline = build_cmdline_0x1402cabab(&injector, &module, &args, &logs, stamp, &nonce);
    spawn_hidden_0x1402cd070(&cmdline).map_err(|e| format!("Failed {}", e))?;
    let _ = app.emit("roblox:status-changed", ());
    Ok(())
}

fn build_cmdline_0x1402cabab(
    injector: &Path,
    module: &Path,
    args: &[String],
    logs: &Path,
    stamp: std::time::SystemTime,
    nonce: &[u8],
) -> String {
    let _ = (module, args, logs, stamp, nonce);
    let mut s = String::new();
    s.push('"');
    s.push_str(&injector.to_string_lossy());
    s.push('"');
    s.push_str(UNKNOWN_CMDLINE_LAYOUT);
    s
}

fn process_prng_0x1402ca489() -> Vec<u8> {
    let mut buf = vec![0u8; UNKNOWN_LEN];
    unsafe {
        let _ = windows::Win32::Security::Cryptography::ProcessPrng(&mut buf);
    }
    buf
}

const UNKNOWN_LEN: usize = 0;

pub fn report_injector_error_0x140237680(app: &AppHandle, dir: &Path) {
    if let Ok(text) = std::fs::read_to_string(dir.join("Error.txt")) {
        let _ = app.emit("injector://error", text);
    }
}

#[tauri::command]
pub async fn e2r5t8y1(
    session: State<'_, crate::commands::Session>,
    qst: String,
    path: String,
) -> Result<String, String> {
    crate::commands::check_qst(&session, &serde_json::json!({ "qst": qst }))?;
    let p = Path::new(&path).join("Error.txt");
    std::fs::read_to_string(&p).map_err(|e| format!("Error: {}", e))
}
