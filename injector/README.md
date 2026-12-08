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

`tools/fold_constants.py` pulls 24,019 immediates out of the code but only folds a handful of MBA
chains on its own, because the operands live in memory. That turned out to be the easy part: the
constant pool at `0x140295000`-`0x140310000` is never written and the opaque-predicate globals at
`0x140313xxx` are always zero, so with those treated as constants everything folds to literals.

With that, `main` (`0x140148690`) deflattens to 2,874 real blocks and 3,267 edges, out of roughly
204k instructions. About 60k of those are reachable; the rest is dispatcher and junk. Eleven of the
larger helpers deflatten the same way. One (`0x14003ab10`) doesn't: 191 of its branches switch on a
stack slot whose state couldn't be recovered.

No VM here either.

## api resolution

An earlier version of this page said the IAT had no injection imports and that names weren't
hashed. Both were wrong.

The IAT has 159 entries, `GetProcAddress`, `LoadLibraryW` and `GetModuleHandleExW` included. The
injection APIs (`OpenProcess`, `VirtualAllocEx`, `WriteProcessMemory`, `VirtualProtectEx`,
`SuspendThread`, `K32GetMappedFileNameW` and so on) are in the IAT but have zero rip-relative
references. Every direct IAT reference in `.text` belongs to the CRT. The application reaches its
imports through MBA-computed base registers.

There is also some hashing: a PEB walk resolves export hash `0x30f6adf6` to `GetModuleHandleExW`.
API name strings aren't in the image in any encoding, so static attribution doesn't work.

The "12-slot pointer table" doesn't exist as such. The 123 `call [reg+disp]` sites are two
unrelated groups: 12 inside `main` that call resolved API pointers at displacement 0, and about 111
in ~80 small functions that are ordinary C++ vtable calls. Emulation fills 19 consecutive slots
starting at `0x140312e98`:

```
LoadLibraryW  GetModuleHandleExW  GetModuleFileNameW  GetModuleHandleExW
CreateFileW  GetFileSizeEx  ReadFile  CloseHandle
BCryptOpenAlgorithmProvider  BCryptGetProperty  BCryptCreateHash  BCryptHashData
BCryptFinishHash  BCryptDestroyHash  BCryptCloseAlgorithmProvider
RtlInitUnicodeString  RtlInitUnicodeString  LoadLibraryW  GetProcAddress
```

The full map is in `ptrtable.json`.

## self-integrity

Two SHA-256 checks, and neither digest appears anywhere in the file. Each is stored as two
32-byte halves that are XORed together at runtime.

- Whole file, with the 32 bytes at file offset `0x280750` zeroed first (the loop at
  `0x14016f153`). Expected value is `[0x140281b50] ^ [0x140281b70]`.
- In-memory `.text`. Expected value is `[0x140281b90] ^ [0x140281bb0]`, starts `d6368304f6bbc6ea`.

The digest isn't compared to anything. It's fed through MBA into the target of `call r10` at
`0x1401b3e13`, so one changed byte gives a garbage pointer instead of a failure branch. There's an
`rdtsc`/`rdtscp` pair next to it that looks like a timing check but gets ANDed with zero.

## flow

In call order, as recovered from the deflattened `main`:

1. Self-integrity as above.
2. Read `Nexomia.dll` (`CreateFileW`, `GetFileSize`, `VirtualAlloc`, `ReadFile`), XOR with the
   256-byte key at `0x140293f60` (loop at `0x140208f14`), check for `MZ`. Decryption happens here
   in the injector; what gets written to the target is plaintext.
3. Find the target: list processes skipping its own PID, `OpenProcess(0x1ffffe)`, compare the
   target's file version against a global at `0x140312df0`, wait for its window, walk its modules.
4. Remote allocations and writes into the target.

Without a key from the UI it stops before step 4. Emulation hits
`NtRaiseHardError` with "No keys received, please inject from the UI" and throws. The command line
is never read (byte-identical runs with 0 and 8 arguments), so the key comes in some other way,
most likely an environment variable.

There's also a 32-byte value at `0x140293f40` that's probably an AES-256 key, judging by the
`BCryptGenerateSymmetricKey` call shape at `0x1401a7283`. That code is past the gate and wasn't
reached.

## how it gets into roblox

No thread-creation primitive is imported or resolved anywhere: no `CreateRemoteThread`,
`NtCreateThreadEx`, `RtlCreateUserThread`, `QueueUserAPC` or `SetThreadContext`. The decrypted
module has no exports, a full `.reloc` and its entry at `+0x678afc`, so it's a manual-map payload
that something in the target has to call.

RTTI has `Hyperion::PatchExternalChecks` as a lambda inside a `Concurrency::task`, and there's an
AOB scanner at `0x1400676a0` fed two function prologues. Taken together: it maps the module itself,
then patches existing Roblox code so a thread that's already running calls into it. That's inferred
from imports, RTTI and the scanner; no remote write was ever observed.

The scanner patterns and the patch itself aren't published here.
