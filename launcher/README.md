# launcher

`Nexomia.exe`, 24 MB. Tauri 2 app, Rust backend with a WebView2 UI.

The code isn't obfuscated but the strings are. 1,138 string literals are encrypted with
ChaCha20-Poly1305 and decrypted on use, which is what the `chacha20poly1305` crate is for. 600 of
them have been decrypted so far; the Poly1305 tag checks out on each one, so the plaintexts are
real.

It downloads the files below, runs the script editor, manages Roblox accounts, and talks to the
injected module over a local WebSocket (see [module](../module/#the-websocket)).

## files

Everything goes in `%APPDATA%\win.nexomia`:

```
Bin/Injector.exe     3.2 MB
Bin/Nexomia.dll     10.4 MB   encrypted
Bin/luau-lsp.exe    17.8 MB   open source Luau language server, editor only
Version.json                  {"version":"0.5.0"}
settings.json        142 B    encrypted, see module notes
Scripts/ Tabs/ Workspace/ Auto-Execute/ Cache/ Logs/
```

## updates

The manifest comes from `https://nexomia.win/api/5768b46654584335be71e4debc2e3e1e` and lists the
module, injector and luau-lsp with `sha256Module`, `sha256Injector` and `sha256Lsp`. Downloads are
checked against those hashes and nothing else. There's no signature: the Tauri updater plugin isn't
linked and there's no minisign. Whoever controls that response controls what gets run, with TLS as
the only protection. The module hash is over the encrypted file.

## where it connects

```
nexomia.win/api/5768b466...        update manifest
nexomia.win/api/suggested-scripts  script hub
users.roblox.com                   checking account cookies, user lookup
www.roblox.com                     joining games, private server links
scriptblox.com, api.rscripts.net,
haxhell.com, robloxscripts.com     script search
core.bloxgen.net/api/balance       third-party account service, only if you add a bloxgen key
fontshare, googleapis, gstatic     fonts
```

No telemetry, analytics or crash reporting. No license or login check against the vendor either.
The only credentials it handles are Roblox cookies and an optional bloxgen API key.

## accounts

The account manager works directly on Roblox's own cookie database. One decrypted query is
`DELETE FROM cookies WHERE host_key = '.roblox.com' AND name = '.ROBLOSECURITY'`, and cookies are
sent to `users.roblox.com/v1/users/authenticated` as `.ROBLOSECURITY={cookie}` to check them.

## other

Every Tauri command checks a session token from the UI (`invalid session token` appears in about
90 places), so other local pages can't call the backend.

It looks for a running HTTP Debugger (`httpdebugger`), the one anti-inspection check in the package.

Discord rich presence goes over the local `discord-ipc` pipe, app id `1540807600399065279`.

The `windows-capture` crate is linked (screen capture). No code path was found that uploads a
capture.

The webview allows images from any `http:` or `https:` source, so images in the script hub load
straight from whatever host the hub data points to.

## webview

The content security policy allows:

```
http://localhost:3000   http://localhost:3500
ws://localhost:3000     ws://127.0.0.1:*
https://auth.roblox.com
https://users.roblox.com
https://thumbnails.roblox.com
```

`ws://127.0.0.1:*` is how the editor reaches the module, since the port is the Roblox PID. There
are also routes for an MCP server on localhost (`/mcp` and `/sse`).

## src

`src/` is the Rust side of the Tauri app rebuilt from disassembly plus the decrypted strings. Ghidra
timed out on the 24 MB binary, so this is hand-lifted, not decompiler output.

- `commands.rs` - the dispatcher at `0x140536930` and all 127 IPC commands. The command names are
  the obfuscated ones the frontend calls (`m3n6o9p4` is inject, `q8r2s5t1` is execute). Every call
  carries a session token fetched from `w5t8y2u6`.
- `bridge.rs` - connects to the module at `ws://127.0.0.1:<roblox pid>` with tokio-tungstenite.
- `injector.rs` - runs `Bin\Injector.exe` through `CreateProcessW` with no window.
- `updater.rs` - pulls `sha256Injector` / `sha256Module` / `sha256Lsp` from the manifest and checks
  downloads against them. Self-update goes through an `update.bat` started with `ShellExecuteW`.
- `accounts.rs` - the account vault. Roblox `.ROBLOSECURITY` cookies and the BloxGen key are stored
  ChaCha20-Poly1305 encrypted. The key comes from a 4-digit PIN through Argon2id (t=3, p=1) and then
  HKDF-SHA256. A 4-digit PIN is 10,000 guesses, so the Argon2 cost is the only thing protecting it.
  Cookies are wrapped with DPAPI before being written into Roblox's own cookie database.
- `string_protection.rs` - the ChaCha20-Poly1305 string decryptor at `0x140030580`. 1,814 of the
  2,048 sites decrypt.
- `mcp.rs`, `settings.rs`, `roblox_versions.rs`, `protection.rs` - the MCP server (default port
  1337), settings, Roblox version downloads and the patched `RobloxPlayerBeta.dll` handling.

The binary ships a hardcoded live API key for rscripts. It's replaced with `rsc_live_<redacted>`.

Unresolved parts are marked `*_unresolved` or `<unknown>`. Still missing: the Injector command-line
layout, the bridge frame format, how the session token is generated, the vault file layout, and
234 undecrypted strings. Not compiled. The Next.js frontend isn't included since it ships as a
minified bundle anyway.
