# injector

`Bin/Injector.exe`, 3,227,648 bytes, base `0x140000000`.

```
sha256  1795ab1f08544ece093d9632246d2e5d43a13bde979a7604f6177531f73d9a97
```

This is the only obfuscated binary in the package. Looks like an LLVM obfuscator (Hikari / Pluto /
O-LLVM style): flattened control flow, heavy inlining and MBA constants.

## obfuscation

`main` is about 1 MB of flattened code and Hex-Rays won't take it.

Inlining is obvious from `.pdata`: 1,393 functions in 2.59 MB of code, around 1.9 KB each. The
module, same compiler, averages 324 bytes.

Constants are computed instead of stored. Lots of `imul`, `xor`, `add`, and 22,793 `shrd`, which is
how these obfuscators fake rotates. The operands come from a ~500 KB random-looking block in
`.data`.

The module's XOR key is in that same `.data`, in the clear, at file offset `0x291d60`.

`tools/fold_constants.py` pulls 24,019 immediates out of the code but only folds 10 MBA chains,
because the operands live in memory, not registers. Getting further needs emulation.

No VM here either (zero jump-table dispatch) and no anti-debug worth mentioning. API names aren't
hashed; ten common hash functions checked against 7,307 system exports, zero hits.

## how it injects

Imports include `OpenProcess`, `Thread32First/Next`, `OpenThread`, `SuspendThread`,
`ResumeThread`, `VirtualQueryEx`, `ReadProcessMemory`, `K32GetMappedFileNameW`, `VirtualAllocEx`,
`WriteProcessMemory`, `VirtualProtectEx` and `GetProcAddress`.

Missing: `CreateRemoteThread`, `NtCreateThreadEx`, `RtlCreateUserThread`, `QueueUserAPC`,
`SetThreadContext`. None of them appear as strings either.

So it can find the process, suspend its threads, read its memory, write the module in and resume,
but it has no way to start a thread there. Most likely it patches code that Roblox already runs.
Not confirmed yet.

123 indirect calls go through `call [reg+disp]` with only 12 different offsets (`0x0` to `0x68`,
plus `0xe70`). That's a small table of function pointers built at startup, probably filled by
`GetProcAddress`. Resolving it should show exactly what it calls.

The string `Roblox` isn't in the file, so the target name is hidden in the constant pool or built
at runtime.

## open

- what's in the 12-slot pointer table
- how execution actually moves into Roblox
