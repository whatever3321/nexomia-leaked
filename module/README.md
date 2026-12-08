# module

`Bin/Nexomia.dll`, 10,383,872 bytes.

On disk it's not a PE. Decrypted it's an x64 MSVC DLL, base `0x180000000`, entry RVA `0x678afc`,
no exports.

```
encrypted  63132d3266d6f85c5b95a816ed841d05e58d50a86e1342b732cfd64bc7fe3b29
decrypted  a3a1f52663db4c993a57c3aa0ef77b3779fc151207d193aa6780c4ef5b48edef
```

## encryption

256-byte repeating XOR starting at offset 0. You can see the period straight from the ciphertext:
bytes 256 apart match 4.57% of the time against 0.39% at 255 or 257, and there are 15,515 duplicate
16-byte blocks.

Two ways to get the key. A PE is mostly zero bytes, so the most common byte at each of the 256
positions is the key byte. Or read it out of `Injector.exe` at file offset `0x291d60`. Both give the
same 256 bytes, saved here as `xor_key.bin`.

The launcher's download check (`sha256Module`) hashes the encrypted file, so a module that's been
decrypted, patched and re-encrypted with the same key still passes.

## contents

22,928 functions according to `.pdata`. Nothing is obfuscated: 400 random functions all decompile
cleanly, RTTI is intact, about 146k strings are readable.

The RTTI says the original codebase is called Latte. 50 of the 237 type names are under
`Latte::`, mostly `Latte::Objects::*`: a set of call filters (`AllFilter`, `NotFilter`,
`CallerFilter`, `NamecallFilter`, `TypeFilter` and so on), `SynSignal` / `SynConnection`,
`ProtoProxy`, `LuaStateProxy`, `Drawing`. The WebSocket code lives in `Latte::Commucation`
(their spelling).

Statically linked: Luau, OpenSSL, mbedTLS, ixwebsocket and a Rust Luau decompiler.

No VM. A full sweep of `.text` (1.92M instructions) finds zero `jmp [base+idx*8]` dispatch, which
any bytecode interpreter would need.

No real anti-debug. `IsDebuggerPresent` is imported but only reached from the CRT's abort path.
Nothing checks the PEB, the debug port, its own code, or for debugger windows.

## finding roblox

It doesn't scan. 82 static initializers each read the image base from the PEB:

```
mov rax, gs:[0x60]
mov rcx, [rax+0x10]
mov [0x180999d88], rcx
```

and then a few thousand more add fixed RVAs to it. Only 34 RVAs are actually used, listed in
`roblox_rvas.txt`. The rest are duplicate copies per source file. So the build only works against
one Roblox version, and there are no patterns or job names to find in the strings.

Two of the 34 are identifiable from how they're used: `+0x6859078` is `luaO_nilobject` and
`+0x2395ab0` is `luaC_step`. The rest need the matching `RobloxPlayerBeta.exe` to name.

`DllMain` starts a thread that opens a console, hides it, and runs `module_init` at `0x180314160`.
That walks a fixed pointer chain from `RBX+0x831c798` to the game's `lua_State` (the last step
decodes Roblox's split self-relative pointer), creates its own thread with identity 8, and
registers the API.

The overlay is ImGui on D3D11. It takes Roblox's own `ID3D11Device` from the same pointer tree and
swaps two vtable slots on the device object (`+0x40` and `+0x68`), no swapchain hook. The window
is subclassed with `SetWindowLongPtrA`, Insert toggles the UI.

FFlags are read and written directly in Roblox's flag map at `RBX+0x86780e8` (FNV-1a over the name,
MSVC `unordered_map`). Input functions use `keybd_event`, `mouse_event` and `SendInput`, and only
fire if the Roblox window is in front.

## the websocket

`Latte::Commucation::Iniatilize` (`0x180303200`) starts an ixwebsocket server on `127.0.0.1` with the
port set to the Roblox process ID. The editor connects to it.

There's no auth at all. The only callback installed is the message callback; the connection
callback that would see the request path and headers is never set (its pointer at `this+0x410` is
zeroed in the constructor and never written anywhere else). No Origin check, no token. Whatever
text arrives is queued and run as Luau under chunk name `=vcxvgf`.

So while it's injected, any program on the machine can run Luau in your Roblox client by
connecting to `ws://127.0.0.1:<roblox pid>`. A web page could too if it's served over plain http
and finds the port, since https pages can't open `ws://`.

Output goes back as plain lines like `INFO | text`. Info and warnings respect settings toggles,
errors are always sent.

## fingerprint

`gethwid` returns a 30-char hex string built once at init by a homemade mixer (`0x1803133E0`) over:
CPUID `0x80000001`, the C: volume serial, computer name, the `ComputerHardwareId`, BIOS and system
product registry values, the CPU name, and the serial of `\\.\PhysicalDrive0` via
`IOCTL_STORAGE_QUERY_PROPERTY`.

It's sent raw. `request` puts it in both `Nexomia-Fingerprint` and `Nexomia-User-Identifier` (same
value), `HttpGet` sends it as `Nexomia-Fingerprint`. Either way it goes to whatever host the script
is talking to, not just the vendor.

## http from scripts

`request` allows GET, POST, PUT, PATCH, DELETE, HEAD and OPTIONS. The only URL check is that it
starts with `http://` or `https://`. There's no host filtering, so scripts can reach localhost and
the LAN, including the module's own WebSocket and the launcher's ports 3000 and 3500.

Scripts can set any header, including `Cookie` and `Authorization`, and can override `User-Agent`
(default `Nexomia.win`) and the `Roblox-Place-Id`, `Roblox-Session-Id` and `Roblox-Game-Id` headers.
The two fingerprint headers are always added and can't be replaced.

`HttpGet` / `HttpGetAsync` on `game` take no headers from the script and always send
`User-Agent: Roblox/WinInet` plus the fingerprint.

The module itself has no vendor or Roblox URLs in it, and no encrypted strings. Every URL in it
belongs to a linked library.

## settings.json

Base64 of an AES-256-GCM blob: 12-byte nonce, ciphertext, 16-byte tag, no AAD. Decrypted through
BCrypt in `0x180304DD0`.

The key is a 32-byte constant at `0x18090CA98` XOR'd with your `MachineGuid`:

```
4F A2 C8 13 E5 7D 3B 96 82 1F DC 5A 07 B4 69 E1
2C 88 F3 4D 9C 17 A6 73 BE 52 0A ED 91 38 7F C5
```

The key only uses the first 32 characters of the GUID. Inside is a small JSON of booleans:
console toggles plus two flags named `r8v2k` and `s9w4x`, purpose unknown.

## decompiler

Rust crate called `decompiler`, built from a local path. Goes bytecode, CFG, AST, rewrite passes,
codegen, parallel with rayon. Accepts Luau bytecode versions 3 to 14 and 100. Failed output says
`--[[ Failed to decompile ]]`. Didn't match it to any public project.

`loadstring` uses Luau's normal compiler with default chunk name `=UndetectedBoii`.

## api

`api_map.csv` lists 911 global names across 1,057 bindings, pointing at 302 handlers from 61
registrar functions. Each name is registered with `lua_pushcclosurek` then
`lua_setfield(L, -10002, name)`.

Most names are duplicates. `syn.*`, `nex.*` and `fluxus.*` are copies of existing globals, and most
functions have both `checkclosure` and `check_closure` style names. There are also `SynSignal`,
`PsmSignal` and `VoltSignal` for scripts written for other executors.

Twelve names point at a 3-byte stub (`xor eax, eax; ret`) at `0x18023DC40` that does nothing:
`lockwindow`, `unlockwindow`, `setwindowtitle`, `setwindowicon`, `setmousestate`, `createuitab`,
`toast_notification`, `ipc_send`, `setnonreplicatedproperty`, `syn.ipc_send`,
`syn.toast_notification`, `__call`.

`src/` has the handlers rewritten as readable C++, grouped by area, 253 functions across 14 files.
Decompiler temporaries are gone, inlined Luau API is folded back into the public calls, and local
variables are named after what they hold. 331 addresses are resolved to real names in `names.json`,
each with the evidence that named it. Anything still unidentified is left as `sub_180...`.

It reads like source but it isn't a buildable tree: the Luau internal headers, the project's own
headers and the Roblox base pointer are all assumed. Nothing here was compiled.

Behaviour is reproduced as found, bugs included:

- `restoresignal` erases a map entry and then advances the erased iterator.
- `setfflag` writes the string value into the flag name instead of the value (`0x18035A3E8`).
- `filtergc`'s `IgnoreExecutor` and `IgnoreSyn` options write the same field.
- `getrunningscripts` fills a set it never reads, so duplicates still get pushed.
- `firesignal` / `defersignal` pop once per loop, which breaks iteration when `Fire` isn't a function.
- `getexecutorversion` returns `0.0.1` while `identifyexecutor` returns `0.5.0`.

One `zstddecompress` error string in the binary is a racial slur. It's replaced with
`<slur redacted>` in `src/crypt.cpp`; nothing else about that path is changed.

Crypto is OpenSSL 3 only — no mbedTLS or BCrypt call is reachable from the handlers. AES-128/192/256
in CBC, CFB128, CTR, OFB, GCM and ECB, plus Blowfish through the legacy provider. `request` uses cpr
and nlohmann::json, both confirmed by RTTI.

The two pcall entry points are separate functions: `0x1802B3EA0` takes three arguments with the
error handler fixed at 0, `0x1802B3F70` takes four and also sets a flag on the call frame and runs
the current function's continuation. Both are written as `lua_pcall` in `src/`.

The engine side — the `lua_State` pointer chain, the D3D11 vtable swap and the injection entry
path — is documented above but not reconstructed as source.

167 rows in the CSV have no C handler (tables, constants like `math.pi`) and 253 lost their table
prefix.
