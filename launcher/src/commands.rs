use tauri::{AppHandle, State, Window, ipc::Invoke};
use serde_json::Value;

const UNKNOWN_ARGS: &[&str] = &[];

pub struct Session {
    pub token: std::sync::OnceLock<String>,
}

pub fn check_qst(session: &Session, payload: &Value) -> Result<(), String> {
    let expected = session.token.get().ok_or("session not initialized")?;
    let qst = payload.get("qst").and_then(Value::as_str).ok_or("invalid token format")?;
    if qst != expected {
        return Err("invalid session token".into());
    }
    Ok(())
}

#[tauri::command]
fn w5t8y2u6(session: State<Session>) -> Result<Value, String> {
    let token = session.token.get().cloned().ok_or("session not initialized")?;
    Ok(serde_json::json!({ "token": token }))
}

pub fn invoke_handler_0x140536930(invoke: Invoke) -> bool {
    let cmd = invoke.message.command();
    match cmd {
        "fetch_image" => command_1405ec6f0(invoke, &["url"], async_body_14065c000),
        "b7k2n8m4q" => command_1405dfc30(invoke, UNKNOWN_ARGS, async_body_14069e600),
        "refresh_avatars" => command_1405e2120(invoke, &[], async_body_140690030),
        "w5t8y2u6" => command_140542cc0(invoke, &[]),
        "download_roblox_version" => command_1405df7b0(invoke, &["version", "destination"], async_body_1406adfa0),
        "z3p1q8b4" => command_140542cc0(invoke, &["section"]),
        "y5u1w6s8" => command_140542cc0(invoke, UNKNOWN_ARGS),
        "b3a9c2e7" => command_140548430(invoke, &["path", "content"]),
        "h6b9c3d7" => command_14054b4e0(invoke, &["sources", "targetDir", "section"], async_body_14074a530),
        "g5h8j1k4" => command_14054b840(invoke, &["path", "section"]),
        "m6n2p9q4" => command_14054eae0(invoke, &["path", "section"]),
        "t3w7x5y2" => command_140551be0(invoke, &["path", "section"], async_body_1407c1ef0),
        "u8i1o4p6" => command_140552010(invoke, &["from", "to", "section"]),
        "v8b2c5d9" => command_140555800(invoke, &["from", "to", "fromSection", "toSection"], async_body_1407bc5f0),
        "a9s2d5f7" => command_140555c30(invoke, &["section"]),
        "g1h4j7k3" => command_140557f50(invoke, &[]),
        "l6m9n2p8" => command_140559c00(invoke, &["path"]),
        "q4r7s1t5" => command_14055c760(invoke, &["url"]),
        "b8c3d6e9" => command_14055eef0(invoke, &[]),
        "f2g5h8i1" => command_1405613b0(invoke, &[]),
        "j4k7l3m6" => command_140561b20(invoke, &["relPath", "section"]),
        "n9o2p5q8" => command_140565770(invoke, &["srcPath"]),
        "r1s4t7u3" => command_140568310(invoke, &[]),
        "v5w8x2y6" => command_14056ae10(invoke, &[]),
        "z9a3b6c8" => command_14056d920(invoke, &["tabData", "section"]),
        "d1e4f7g2" => command_140570fc0(invoke, &["tabData", "targetName", "section"]),
        "h5i8j3k6" => command_140571390(invoke, &["id"]),
        "l9m2n5p7" => command_1405738e0(invoke, &["ids"]),
        "q1r4s7t3" => command_140575d60(invoke, &["id", "newName"]),
        "u6v9w2x5" => command_1405791e0(invoke, &["ids"]),
        "y3z6a9b4" => command_14057b180(invoke, UNKNOWN_ARGS),
        "c7d1e4f8" => command_14057dbb0(invoke, &["binaryPath"]),
        "g2h5i8j3" => command_1405810a0(invoke, &["message"]),
        "k6l9m4n1" => command_1405837b0(invoke, &[]),
        "o5p8q2r7" => command_140587050(invoke, UNKNOWN_ARGS),
        "s3t6u9v4" => command_140587cd0(invoke, &[]),
        "w7x1y4z8" => command_14058a020(invoke, &["contents"]),
        "a2b5c8d3" => command_14058d0e0(invoke, &[], async_body_14078d910),
        "e6f9g4h1" => command_14058d270(invoke, &[]),
        "i5j8k2l7" => command_14058de30(invoke, &["pid", "execute"]),
        "m3n6o9p4" => command_140590550(invoke, &["args"], async_body_1402c74e0),
        "a7b3c9d2" => command_140590980(invoke, UNKNOWN_ARGS),
        "q8r2s5t1" => command_140592b90(invoke, &["pid", "content"], async_body_14078b210),
        "y8z2a5b9" => command_140592d20(invoke, &["opacity"]),
        "t5u8v2w9" => command_140595aa0(invoke, &[]),
        "g7k1n4p8" => command_140597ac0(invoke, UNKNOWN_ARGS),
        "f8e2d5b9" => command_140599ae0(invoke, UNKNOWN_ARGS),
        "c4a7e1d3" => command_14059bdf0(invoke, UNKNOWN_ARGS),
        "j9k2m7n4" => command_14059cae0(invoke, UNKNOWN_ARGS),
        "k3u7v1x9" => command_14059d940(invoke, UNKNOWN_ARGS, async_body_140785030),
        "n4p8s2w6" => command_14059dad0(invoke, UNKNOWN_ARGS, async_body_14077ea80),
        "j6k2l5m8" => command_14059dc60(invoke, &["url"], async_body_140775b20),
        "m9s4b7t2" => command_14059ddf0(invoke, UNKNOWN_ARGS, async_body_1407735f0),
        "b6c3d9e5" => command_14059df80(invoke, UNKNOWN_ARGS, async_body_140772270),
        "h4x8h2l1" => command_14059e110(invoke, UNKNOWN_ARGS, async_body_14076fd40),
        "k7m4n8q2" => command_14059e2a0(invoke, &["name", "content"]),
        "b2c5d8e1" => command_1405a0c70(invoke, &[]),
        "f1g4h7j2" => command_1405a28d0(invoke, &["id", "data"], async_body_1407607b0),
        "g7h1j4k8" => command_1405a2d20(invoke, &[]),
        "a8s2d6f4" => command_1405a46c0(invoke, &[]),
        "r4e7t1y5" => command_1405a7850(invoke, &[]),
        "q1w5e9r3" => command_1405a9950(invoke, UNKNOWN_ARGS, async_body_140758ae0),
        "h3l6p9s2" => command_1405a9ae0(invoke, &["path"]),
        "z5c8n1q4" => command_1405ac650(invoke, UNKNOWN_ARGS),
        "j4m7n2p9" => command_1405ae4a0(invoke, UNKNOWN_ARGS),
        "z9x8c7v6" => command_1405b1390(invoke, &["key"], async_body_14074a6f0),
        "b4n7p1q5" => command_1405b1520(invoke, &[]),
        "w9q1p4t8" => command_1405b3d90(invoke, &["path", "content"]),
        "h2j5k8l3" => command_1405b6390(invoke, &["target"]),
        "l9a2u4n3" => command_1405b91f0(invoke, &["enabled"]),
        "g9i2c4k6" => command_1405bb5e0(invoke, &["placeId"]),
        "c6f9g2h7" => command_1405bdba0(invoke, &["cacheDir"], async_body_140743d50),
        "d4f8j2k6" => command_1405bdff0(invoke, UNKNOWN_ARGS, async_body_140737d60),
        "g3k6m9p2" => command_1405be180(invoke, UNKNOWN_ARGS, async_body_14071cdf0),
        "e5x8c2v7" => command_1405be310(invoke, &[], async_body_140719830),
        "g2v6k8m3" => command_1405be4a0(invoke, &["action"], async_body_140709b60),
        "e2r5t8y1" => command_1405be630(invoke, &["path"]),
        "k3l6i9g4" => command_1405c0e90(invoke, &["pid"]),
        "f4p8r2t6" => command_1405c3530(invoke, &["pid"], async_body_140704ee0),
        "t8m3q9w2" => command_1405c36c0(invoke, &["url"], async_body_1406fd2a0),
        "x7k2m9p4" => command_1405c3850(invoke, &["path"]),
        "kx7m4p9q" => command_1405c7430(invoke, &[]),
        "wr4n8t2v" => command_1405c92c0(invoke, &["pin"]),
        "yh6j2c5f" => command_1405cbb20(invoke, &["pin"], async_body_1406f3a10),
        "qm9b3k7d" => command_1405cbfd0(invoke, &["oldPin", "newPin"]),
        "t1x4y7z2" => command_1405cfb90(invoke, UNKNOWN_ARGS),
        "p9r3t6w8" => command_1405d15e0(invoke, &["secs"]),
        "f5g8h2j4" => command_1405d35a0(invoke, &[]),
        "sv5z8n1g" => command_1405d4790(invoke, &["username", "cookie", "note", "avatarUrl", "userId"]),
        "sh9n0z1u" => command_1405d84c0(invoke, &["apiKey", "accountType", "region"], async_body_1406da490),
        "a8c4e2n6" => command_1405d8650(invoke, &["apiKey"]),
        "b4l8n2m6" => command_1405db0b0(invoke, &["apiKey"], async_body_1406ce980),
        "ld3r6w4h" => command_1405db240(invoke, &["id", "username", "cookie", "note", "userId", "nickname"], async_body_1406c8570),
        "pj8c1m9x" => command_1405db6f0(invoke, &["id"]),
        "tb2v5y7k" => command_1405df170(invoke, &["id"], async_body_1406c43a0),
        "fn4q6r8w" => command_1405df620(invoke, &["id"], async_body_1406c0310),
        "gz1h3j5n" => command_1405e00b0(invoke, UNKNOWN_ARGS),
        "m4k7p2n8" => command_1405e1f90(invoke, &["placeId", "serverId", "accountId"], async_body_14069bb70),
        "b7c1d4e8" => command_1405e25a0(invoke, &["x", "y", "w", "h"]),
        "m6n9p3q7" => command_1405e5b30(invoke, &["accountId"]),
        "m9k2p5n8" => command_1405e8b90(invoke, &[], async_body_140679290),
        "c4x7v1b6" => command_1405e8d20(invoke, &[]),
        "r3w6t9y2" => command_1405eac80(invoke, &[], async_body_14066f290),
        "h5g8j1d4" => command_1405eae10(invoke, UNKNOWN_ARGS),
        "pq8m5v3c" => command_1405ec560(invoke, &["cookie"], async_body_140662590),
        "r9b3v7m2" => command_140542cc0(invoke, &[]),
        "b6w2m5x9" => command_1405f9b10(invoke, &["exePath"]),
        "c8x3k7p1" => command_1405fc6a0(invoke, &["folderPath"]),
        "d9f2h4j8" => command_1405feef0(invoke, &[], async_body_1406522f0),
        "m3c7n1v5" => command_1405ff080(invoke, &["bootstrapperPath", "bootstrapperId", "fromVersionPath"], async_body_14064b340),
        "k8m3n5p7" => command_1405ff210(invoke, &[]),
        "x4y7z2b6" => command_1406018b0(invoke, &[]),
        "q9r3s6t8" => command_140603130(invoke, &["activity"]),
        "c5d8e2f4" => command_140605830(invoke, &[]),
        "t8u3v6w2" => command_1406071b0(invoke, UNKNOWN_ARGS),
        "a4b9c1d7" => command_140608010(invoke, UNKNOWN_ARGS, async_body_140440850),
        "h2k7n4m9" => command_140608160(invoke, UNKNOWN_ARGS),
        "n2p7q4r9" => command_140608b40(invoke, &["placeId"], async_body_140638a90),
        "j4m8n2p5" => command_140608cd0(invoke, &[]),
        "j8n2k5p9" => command_140609da0(invoke, &["url"]),
        "q7w2e8r4" => command_14060d2a0(invoke, &["provider"], async_body_140628210),
        "z9x3c6v8" => command_14060d5f0(invoke, &[]),
        "m5n8b4v3" => command_14060fa80(invoke, &["rotate"]),
        "k8s2t5a9" => command_140612890(invoke, UNKNOWN_ARGS),
        "p3s6t9o1" => command_140614f80(invoke, UNKNOWN_ARGS),
        "a4p6o8r2" => command_1406170f0(invoke, &["port"]),
        "b7i9n3s5" => command_140619ba0(invoke, &[]),
        _ => false,
    }
}

pub fn run() {
    tauri::Builder::default()
        .plugin(tauri_plugin_dialog::init())
        .plugin(tauri_plugin_fs::init())
        .manage(Session { token: std::sync::OnceLock::new() })
        .setup(setup_0x1407d7d30)
        .invoke_handler(invoke_handler_0x140536930)
        .run(tauri::generate_context!())
        .expect("failed to build");
}
