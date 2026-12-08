pub const DEBUG_TOOL_DRIVERS_0x140150e00: &[&str] = &[
    "dbk32", "dbk64", "vehdebug", "cehid", "hyperhide", "hyperplatform", "gbhv", "kprocesshacker",
];

pub const NETWORK_TOOLS_0x140174490: &[&str] = &[
    "htppdebugger", "fiddler", "wireshark", "mitmproxy", "burpsuite", "proxifier", "proxycap", "cheatengine",
];

pub const NETWORK_TOOLS_0x1401a0ad0: &[&str] = &[
    "httpdebugger", "fiddler", "wireshark", "mitmproxy", "burp", "proxifier", "proxycap",
];

pub const SCRIPT_HOSTS_0x1407e8990: &[&str] = &[
    "powershell.exe", "pwsh.exe", "wscript.exe", "cscript.exe", "mshta.exe", "rundll32.exe", "regsvr32.exe",
    "msbuild.exe", "installutil.exe", "certutil.exe", "bitsadmin.exe",
];

pub const EXPECTED_PARENTS_0x1407ec480: &[&str] = &[
    "explorer.exe", "Nexomia.exe", "taskhost.exe", "taskhostw.exe", "svchost.exe", "msiexec.exe", "dllhost.exe",
    "WinInit.exe",
];

pub const NTDLL_SERVICES_0x14016b2e0: &[&str] = &[
    "NtQueryInformationProcess",
    "NtSetInformationThread",
    "NtQuerySystemInformation",
    "NtQueryInformationThread",
    "NtAllocateVirtualMemory",
    "NtProtectVirtualMemory",
    "NtMapViewOfSection",
];

pub fn resolve_0x14003cc00(module: &str, name: &str) -> usize {
    let _ = (module, name);
    0
}

pub fn nt_get_context_thread_0x14013bc10() {
    let get_ctx = resolve_0x14003cc00("ntdll.dll", "NtGetContextThread");
    let capture = resolve_0x14003cc00("ntdll.dll", "RtlCaptureContext");
    let cur = resolve_0x14003cc00("kernel32.dll", "GetCurrentThread");
    let _ = (get_ctx, capture, cur);
}

pub fn nt_set_information_thread_0x140194330() {
    let _ = resolve_0x14003cc00("ntdll.dll", "NtSetInformationThread");
}

pub fn nt_remove_process_debug_0x140142ba0() {
    let _ = resolve_0x14003cc00("ntdll.dll", "NtRemoveProcessDebug");
}

pub fn nt_query_information_process_0x14017fb00() {
    let _ = resolve_0x14003cc00("ntdll.dll", "NtQueryInformationProcess");
}

pub fn scan_drivers_0x1401537a0() -> Vec<String> {
    let _ = resolve_0x14003cc00("psapi.dll", "EnumDeviceDrivers");
    let _ = resolve_0x14003cc00("psapi.dll", "GetDeviceDriverFileNameW");
    Vec::new()
}

pub fn scan_windows_0x14017b260() {
    let _ = resolve_0x14003cc00("user32.dll", "EnumWindows");
    let _ = resolve_0x14003cc00("user32.dll", "GetWindowThreadProcessId");
    let _ = resolve_0x14003cc00("user32.dll", "IsWindowVisible");
    let _ = resolve_0x14003cc00("kernel32.dll", "QueryFullProcessImageNameW");
}

pub fn scan_winsock_lsp_0x1401a5ea0() {
    let _ = "SYSTEM\CurrentControlSet\Services\WinSock2\Parameters\Protocol_Catalog";
    let _ = "PackedCatalogItem";
    let _ = resolve_0x14003cc00("advapi32.dll", "RegOpenKeyExW");
    let _ = resolve_0x14003cc00("advapi32.dll", "RegEnumKeyExW");
    let _ = resolve_0x14003cc00("advapi32.dll", "RegQueryValueExW");
}

pub fn check_hooks_0x1401a8cc0() {
    for (dll, names) in [
        ("ws2_32.dll", &["send", "recv", "WSASend", "WSARecv"][..]),
        ("mswsock.dll", &["WSPSend", "WSPRecv", "WSPConnect", "WSPAccept"][..]),
        ("schannel.dll", &["EncryptMessage", "DecryptMessage"][..]),
    ] {
        for n in names {
            let _ = resolve_0x14003cc00(dll, n);
        }
    }
}

pub fn check_text_section_0x140148d50() {
    let _ = ".text";
    let _ = resolve_0x14003cc00("ntdll.dll", "NtQueryVirtualMemory");
    let _ = resolve_0x14003cc00("ntdll.dll", "NtProtectVirtualMemory");
}

pub fn nt_raise_hard_error_0x140039120() {
    let _ = resolve_0x14003cc00("ntdll.dll", "NtRaiseHardError");
}
