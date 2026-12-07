# launcher

`Nexomia.exe`, 24 MB. Tauri 2 app, Rust backend with a WebView2 UI. Not obfuscated.

It downloads the files below, runs the script editor, and talks to the injected module over a
local WebSocket (see [module](../module/#the-websocket)).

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

## downloads

Downloads are checked against `sha256Injector`, `sha256Module` and `sha256Lsp` from a manifest.
The module hash is over the encrypted file. There's no `hashes.json`.

## webview

The content security policy allows:

```
http://localhost:3000   http://localhost:3500
ws://localhost:3000     ws://127.0.0.1:*
https://auth.roblox.com
https://users.roblox.com
https://thumbnails.roblox.com
```

The Roblox hosts are for showing your account and avatar. `ws://127.0.0.1:*` is how the editor
reaches the module, since the port is the Roblox PID.

There are also routes for an MCP server on localhost (`/mcp` and `/sse`).
