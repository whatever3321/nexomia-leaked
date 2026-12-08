# main, integrity and payload

Covers `injector/src/main.cpp`, `injector/src/integrity.cpp`,
`injector/src/payload.cpp`. Obfuscation passes, the string decryptor, the AOB
scanner and API resolution are in `helpers.md`.

Static analysis of `Bin/Injector.exe` 0.5.0 plus emulation of the injector.
Nothing run against a live Roblox.

## what gets written into roblox

A 117-byte stub whose whole body is `LoadLibraryW(&params->path)`, a status
word, and `GetLastError` on failure. No PE parsing, no relocations, no import
resolution, and no room for any. It isn't a manual-map payload: a DLL with no
exports, a full `.reloc` and entry at `+0x678afc` is exactly what you hand to
`LoadLibraryW`, and `DllMain` is the whole interface. The decrypt-to-disk path
(`%TEMP%\Nexomia.dll`, falling back to
`<RoamingAppData>\win.nexomia\Cache\Nexomia.dll`) is what the stub loads.

Stub template at `.rdata 0x140281a60`, copied into a global
`std::vector<uint8_t>` by the static initializer at `0x140001000`. Annotated
disassembly in `payload.cpp`.

Remote write sequence, recovered statically:

```
0x140227e51  copy the global stub vector
0x140227ed6  VirtualAllocEx(hProc, NULL, 0x228, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE)
0x140227ee9  mov qword [stub.data() + 6], remoteParams      ; patch the imm64
0x140227f53  VirtualAllocEx(hProc, NULL, stub.size(), 0x3000, PAGE_EXECUTE_READWRITE)
0x140227fe7  wcsncpy_s(params.path, 0x104, decryptedModulePath)
0x14022804a  WriteProcessMemory(hProc, remoteParams, &params, 0x228, NULL)
0x140228091  WriteProcessMemory(hProc, remoteStub, stub.data(), stub.size(), NULL)
```

Never seen executing (the emulated run stops at the key gate), but the writes
themselves aren't unknown anymore.

`LoaderParams` layout comes out twice: from the stub's own offsets, and from
`main`'s frame use (`memset(fp-0x3c18, 0, 0x228)` at `0x140222ece`,
`wcsncpy_s(fp-0x3c14, ...)` at `0x140227fe7`).

### stub bug

The stub's `jne 0x72` at `+0x1f` doesn't land on an instruction. Boundaries near
the end are `+0x70` (`add rsp, 0x28`, four bytes) and `+0x74` (`ret`). `+0x72`
is two bytes into the `add`, where the byte is `0xc4`, a VEX3 prefix in 64-bit
mode, so execution decodes a bogus VEX instruction and runs off the end of the
117-byte allocation.

Doesn't fire in practice, by luck: `main` memsets the parameter block to zero
before writing it, so `status` is 0 on arrival and the branch isn't taken. It
fires only if the stub is entered twice against the same parameter block, which
is exactly the "already loaded, bail out" case the branch is for.

Reproduced as-is in `payload.cpp`, analysis alongside.

## module decrypt

XOR loop: the folded body is the node at `0x140208f30`, spanning
`0x140208f30`-`0x140209053` (it looks like it starts at `0x140208f14`, but that
isn't the loop body). Brute-forced over all 256 × 256 input combinations: it's
bit-exactly `buf[i] ^= key[i & 0xFF]`, zero mismatches.

Validation on the decrypted buffer is three conditions and nothing else:
`size != 0`, `size != (DWORD)-1`, `*(uint16_t*)buf == 0x5a4d`. The full
read/decrypt/write sequence, every call site, is in `payload.cpp`.

## integrity checks

File offset `0x280750` is zeroed before the whole-file hash. `.rdata` has raw
pointer `0x277c00` and VA `0x140279000`, so

```
0x280750 - 0x277c00 + 0x140279000 = 0x140281b50
```

which is the first half of that same check's expected digest. The second half
at `0x140281b70` stays in place and is hashed. Both addresses also serve as
`lpModuleName` to `GetModuleHandleExW(0x6, ...)` ("which module contains this
address"), so one constant is both digest material and a self-base lookup.

Expected values, XORed out of the image:

```
check #1  [0x140281b50] ^ [0x140281b70]
        = b5f0e7d45eab7fd4182143e873c94ba3d6932be55390eaa9bd23f72d7da2fc61
check #2  [0x140281b90] ^ [0x140281bb0]
        = d6368304f6bbc6ea16eb25be2932e8e1e8b5e56a38ace3b3085c30fb70db8d3d
```

Check #1 matches bit-for-bit what `BCryptFinishHash` produced over the whole
3,227,648-byte file under emulation, including the 32-byte blanking at
`buffer + 0x280750`.

There's no comparison anywhere: the digest is fed into `call r10` at
`0x1401b3e13`. With an unmodified image control returns and `main` carries on,
so the intended target is the continuation of `main` (inferred, but nothing else
fits).

SHA-256 slot map: `0x140312ee8` `BCryptOpenAlgorithmProvider` through
`0x140312f38` `BCryptCloseAlgorithmProvider`.

Check #2 hashes in-memory `.text`, probably. Not confirmed: the emulated run
never reaches the second check, so the range handed to `BCryptHashData` isn't
observed. What's certain is that the expectation is a different pair of halves,
so a different digest over different input.

### graph size

The recovered `main` graph has 2,874 nodes, but roughly two thirds are clones.
It contains four near-identical chains over `0x1401b3683`-`0x1401c3c33`, the
inlined fatal-error reporter plus the second integrity check. The flattener
splits on dispatcher state, so one inlined body reached from four call sites
becomes four chains over the same instruction addresses. `main`'s distinct
instruction footprint is `0x1401486b2`-`0x140248067`.

## process selection

List processes, `OpenProcess`, compare version, wait for window, walk modules,
plus two steps that matter:

- `sub_140138680` runs first and skips any process that already has the module.
  It checks the loader module list (`Module32FirstW/NextW`) and the mapped-file
  name of mapped regions (`K32GetMappedFileNameW` + `VirtualQueryEx`), so it
  catches a module mapped without being registered. Only consumer of
  `K32GetMappedFileNameW`.
- `sub_140121610` unmaps and remaps Hyperion's image before anything is
  written. API set: `VirtualQueryEx`, `VirtualFreeEx`, `VirtualAllocEx`,
  `WriteProcessMemory`, `VirtualProtectEx`, `ReadProcessMemory`,
  `GetExitCodeProcess`, `EnumWindows`. That turns a `MEM_MAPPED` image into
  private committed memory, which is the prerequisite for patching it at all.
  Step order is read off its error strings, not traced.

`sub_140253e00(pid, suspend)`: entry terminator
`sel @0x140253edd if ne [test bl, bl] then L1 else L39`; `L1` reaches
`SuspendThread` at `0x140254c15`, `L39` reaches `ResumeThread` at
`0x140254c74`. Nonzero suspends, zero resumes.

Full non-CRT API sets are recovered for `sub_140121610`, `sub_140138680`,
`sub_140140cb0`, `sub_1400c0830`, `sub_1401118e0`.

## key gate

The key arrives on the command line, not in an environment variable.

From `launcher/src/injector.rs`:

- the launcher calls `CreateProcessW` with a command line built by
  `build_cmdline_0x1402cabab(&injector, &module, &args, &logs, stamp, &nonce)`
- `lpEnvironment` is `None` and `bInheritHandles` is `false`: no environment
  block, no inherited handle to carry anything else
- `nonce` comes from `ProcessPrng`, per launch

Exact argument layout is `<unknown>`; `launcher/src/injector.rs` carries it as
`UNKNOWN_CMDLINE_LAYOUT`.

On the injector side:

- `main` (`0x140148690`) stores its arguments in the prologue and never reads
  them: `0x1401486bd mov qword [fp-0xf50], rdx` (argv) and
  `0x1401486c1 mov dword [fp-0xb9c], ecx` (argc). Each slot appears exactly
  once in the recovered listing, the store. So the reader isn't `main`'s
  parameters; it reads `ProcessParameters->CommandLine` out of the PEB, like
  every other string this binary touches.
- Emulated runs with 0 and 8 arguments are byte-identical, which looks like
  the command line doesn't matter, but proves nothing. The emulator stubs
  `GetEnvironmentVariableW` to return 0 and never populates
  `ProcessParameters->Environment`, so neither channel could be satisfied;
  both runs failed the gate the same way.

What the key is for (see `helpers.md`): `0x140293f40` is an AES-256 key feeding
`BCryptGenerateSymmetricKey` at `0x1401a729d` with `cbSecret = 0x20`, cipher
AES-256-GCM, and the whole chain sits behind the gate. Per-launch nonce on the
command line plus a static key in the image reads as a wrapped-key handoff.
Inferred, not confirmed.

`0x140160000`-`0x1401afffff` has no deflattener coverage, and that region holds
the gate's compare, all five `sub_1400bbb90` call sites (`0x140198222`,
`0x14019eabd`, `0x1401a0d44`, `0x1401ae770`, `0x1401af1e2`) and the entire AES
chain. Only the failure exit is recoverable from the graph.

## execution trigger

Mechanism identified, trigger not. `main` hunts for an `IoCompletion` handle
inside Roblox (every branch condition recovered):

```
0x14022a5a0  LoadLibraryW(L"ntdll.dll")
0x14022a5be  GetProcAddress(ntdll, "NtQueryInformationProcess")
0x14022a607  NtQueryInformationProcess(hProc, 0x33 /*ProcessHandleInformation*/,
                                       buf, 0x4000, &len)
0x14023241e  loop i < info->NumberOfHandles
0x140232439    handle = *(HANDLE*)(info + 0x10 + rax*8)
0x14023244c    GetCurrentProcess()
0x1402324ca    DuplicateHandle(hProc, handle, self, &dup, 0, FALSE,
                               DUPLICATE_SAME_ACCESS)
0x14023478b    LoadLibraryW(L"ntdll.dll")
0x1402347a9    GetProcAddress(ntdll, "NtQueryObject")
0x140234804    NtQueryObject(dup, 2 /*ObjectTypeInformation*/, buf, 0x4000, NULL)
0x14023483a    TypeName.Buffer null check
0x1402322c1    wcscmp(L"IoCompletion", TypeName.Buffer)
```

Handle array stride: `mov rsi, [rsi + rax*8 + 0x10]` with a 0x28-byte
`PROCESS_HANDLE_TABLE_ENTRY_INFO` means `rax` is a strength-reduced `i*5`,
which is what MSVC emits and the only reading that type-checks against the API.

PoolParty family: a Windows thread pool is driven by an I/O completion port,
and a packet queued onto that port makes an existing worker thread call a
function of your choosing. Explains the import profile: no `CreateRemoteThread`,
no `NtCreateThreadEx`, no `QueueUserAPC`, no `SetThreadContext`, because none
is needed.

The trigger is `<unknown>`, for two reasons:

1. The recovered success edge is wrong. Terminator:
   `br @0x1402322df if e [cmp eax, 0x0] then L501_140237b37 else L485_1402322e5`.
   `sub_140261fd0` is `wcscmp` (word-wise, 0 on equal, confirmed by
   disassembly), so `then` is the match. It falls through to `L450_1402385fa`,
   which builds "Failed to find CompletionHandle" and calls the fatal reporter.
   `L450` is also the target of the loop-exhaustion edge at `L449`, so two
   dispatcher states resolved to one successor: a state collision in the branch
   folding. A fatal "handle not found" on the success path makes no sense; the
   real continuation isn't in the graph.
2. No trigger API name survives in the 105 recovered plaintexts (39 of
   `main`'s 44 inline stack strings, plus those of eleven helpers). Nothing
   mentions `NtSetIoCompletion`, `ZwSetIoCompletion`,
   `NtAssociateWaitCompletionPacket`, `NtQueueApcThread`, or any `TpAlloc*`
   entry point. The bulk decryptor at `0x14003ab10` hasn't given up its
   plaintexts (see `strings.cpp`), so the name is most likely in there.

The 27-byte trampoline probably belongs with the AOB scanner and the withheld
patch. Nothing statically connects them; no consumer of the vector at
`0x140312e48` exists in the recovered graph.

## identified functions

CRT and helpers, by disassembly unless marked:

```
sub_140277080  memset                    sub_1402774a0  strlen
sub_140277420  bytewise compare          sub_140261fd0  wcscmp (0 on equal)
sub_1402620f0  wcslen                    sub_140262010  wcsncpy_s
sub_140261ec0  wcscat_s                  sub_140254fe4  operator new
sub_140255054  operator new              sub_1400c1a60  operator delete
sub_1400959f0  std::filesystem::path     sub_1400ed720  path::operator/
sub_140089860  path::~path               sub_140077b50  std::string::~string
sub_1401350a0  operator+(char*, str&)    sub_140135400  operator+(str&, char*)
sub_140135cc0  operator+(str&, str&)     sub_14025b868  _beginthreadex
sub_1401112d0  std::string(char*)        sub_140043260  std::string(char*)
sub_140250520  std::string(char*)
sub_1400d9e40  std::to_string(unsigned)  (INFERRED, call shape only)
sub_1402581a4  write std::string to file (INFERRED, call shape only)
```

Application:

```
sub_140253e00  SetProcessThreadsSuspended(DWORD pid, BOOL suspend)
sub_1400ef250  ReportFatalError(std::string&)        ; also inlined into main 4x
sub_1400bbb90  FatalErrorAsync()                     ; the key gate's exit
sub_140110250  WaitForTargetWindow(HANDLE)
sub_1401118e0  EnumerateCandidateProcesses()
sub_140138680  IsAlreadyInjected(HANDLE)
sub_140140cb0  IsSupportedRobloxVersion(HANDLE, void*)
sub_1400c0830  GetRemoteModuleBase(out, pid, name)
sub_140121610  MakeHyperionWritable(HANDLE, void*)
```

Pointer slots outside `ptrtable.json`'s resolved list, from call shape. All
inferred, each pinned by its arguments; `ptrtable.json` not updated:

```
0x140312fb8  GetModuleHandleExW   call [slot](0x6, 0x140281b90, &out) @ 0x1401c3c33
0x140312f98  GetProcAddress       call [slot](h, "SHGetKnownFolderPath") @ 0x1401b9a87
0x140312fa8  GetProcAddress       call [slot](h, "CoTaskMemFree")       @ 0x1401c1fba
0x140313050  GetProcAddress       call [slot](h, "SHGetKnownFolderPath") @ 0x140215e04
0x140313060  GetProcAddress       call [slot](h, <encrypted>)           @ 0x14021f846
0x140312fa0  LoadLibraryW         call [slot](<encrypted wide name>)    @ 0x1401b87ba
0x140312fb0  LoadLibraryW         call [slot](L"ole32.dll")             @ 0x1401c1032
0x140313058  LoadLibraryW         call [slot](L"shell32.dll")           @ 0x140214d9d
0x140313068  LoadLibraryW         call [slot](L"ole32.dll")             @ 0x14021d759
```

`params.pfnLoadLibraryW` / `params.pfnGetLastError` are filled from the
`GetProcAddress` results at `0x140225442` and `0x140226e9f` (inferred). The
individual stores don't survive folding, but the stub reads `+0x210` and
`+0x218` and those are the only two pointers resolved by name in the whole run.

Three inline stack strings that won't decode, resolved by length plus the
consuming call. Inferred, flagged in the source:

- 24 bytes at `fp-0x2588`, `LoadLibraryW` at `0x1401b87ba`, followed by
  `GetProcAddress(h, "SHGetKnownFolderPath")` → `L"shell32.dll"`
  (11 wchars + NUL = 24 bytes).
- 26 bytes at the `LoadLibraryW` on `0x140225424`, followed by
  `GetProcAddress(h, "LoadLibraryW")` → `L"kernel32.dll"`
  (12 wchars + NUL = 26 bytes).
- 13 bytes at `0x14021f846`, consumed by a `GetProcAddress` whose result is
  called as `CoTaskMemFree` → `"CoTaskMemFree"` (13 chars).

## open questions

- **Gate compare.** `0x140160000`-`0x1401afffff` has no deflattener coverage.
  Only the failure exit is recoverable.
- **Command-line argument layout**, and the PEB command-line read on the
  injector side. Needs a dynamic trace (watch reads of the command-line buffer
  and `ProcessParameters+0x60..0x90`).
- **Trigger that runs the stub.** Mechanism identified (IoCompletion /
  thread pool), API name not in any recovered string.
- **Check #2's hashed range.** Needs a dynamic trace past the first check.
- **`sub_140253e00` polarity in context.** Every site in `main` whose second
  argument folded passes `0` (resume). The only suspend/resume bracket is the
  pair at `0x140227047` / `0x140227069` around process enumeration, and there
  neither argument folded. So `main` resumes the target far more often than it
  suspends it, including right before the remote allocations. Why is unknown.
- **0x120-byte process record** built by `sub_1401118e0`. Only the first DWORD
  (the PID) is ever read by `main`.
- **Undecoded stack strings in `main`:** 10 bytes at `fp-0x2ba8`, 14 bytes at
  `fp-0x3548`, and a 70-byte fatal-error message at `fp-0x37d8` consumed at
  `0x14021265f`.
- **Callers of `sub_140253e00` outside `main`:** `0x14006c5a8` /
  `0x14006c638` / `0x14006ef72` and the other 16 sites, not examined.

## withheld

Same as the rest of the repo: the AOB patterns fed to the scanner at
`0x1400676a0`, the patch applied to Roblox code, and the raw bytes of the two
injected blobs. The blobs are in as annotated disassembly; their semantics are
the finding, the bytes aren't needed.
