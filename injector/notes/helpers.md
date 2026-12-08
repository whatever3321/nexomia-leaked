# injector support machinery

Covers `src/api_resolve.cpp`, `src/crypto.cpp`, `src/scanner.cpp`,
`src/strings.cpp`, `src/helpers.cpp` and the extended `ptrtable.json`.

Target: `Bin/Injector.exe` 0.5.0, 3,227,648 bytes, base `0x140000000`,
sha256 `1795ab1f08544ece093d9632246d2e5d43a13bde979a7604f6177531f73d9a97`.
All static unless marked otherwise.

## api resolution: per-site fnv-1a

The PEB-walk resolver is inlined 23 times, each copy with its own random seed,
and resolves four APIs:

| API | instances |
| --- | --- |
| `LoadLibraryW` | 9 |
| `GetProcAddress` | 8 |
| `RtlInitUnicodeString` | 4 |
| `GetModuleHandleExW` | 2 |

Hash is FNV-1a-32, prime `0x01000193`, per-site seed. The seed is a plain
`mov r32, imm32` a few hundred bytes before the loop; the target hash is
MBA-computed. `0x30f6adf6` (`GetModuleHandleExW`) is one of 23 hashes. Full
table in `ptrtable.json` under `hash_resolver`.

Because the seed is per site, a global hash-to-name dictionary doesn't work.
What does:

1. Invert FNV-1a in the seed for the one known pair
   (`GetModuleHandleExW` → `0x30f6adf6`) → seed `0xecc6f04e`. That value shows
   up as a literal immediate at `0x14014f456`, inside that same loop, so it's
   independent confirmation and not circular.
2. Take every `cmp reg, imm32` constant from the 45 deflattened functions
   (25 distinct) as candidate targets, and every `mov r32, imm32` value in
   `.text` (1,634 distinct) as candidate seeds.
3. For each target and each of 19,341 exported names from 33 system DLLs,
   compute the implied seed and keep it only if that value is a real `mov`
   immediate loaded within 0x4000 bytes of the compare.

23 of 25 targets resolve, each to exactly one API, with the seed load
300-1,800 bytes ahead of its compare. The two leftovers are `0xc0000004` and
`0xffffffff`, which aren't hashes. No unexplained targets, no false positives.

## api names in the image

The injector imports 159 functions from 4 DLLs (KERNEL32 143, VERSION 3,
USER32 7, ntdll 6), so those names sit in the import name table:
`"VirtualAllocEx"` at `0x140289a6c`, `"WriteProcessMemory"` at `0x140289b5a`,
`"OpenProcess"` at `0x1402897ac`, `"GetProcAddress"` at `0x14028950e`. Useless
as runtime strings, but a `strings` pass finds them.

What's actually absent: `bcrypt.dll` and every `BCrypt*` function name. bcrypt
isn't imported, so those names are produced at run time.

## resolved-pointer slot table

Runs `0x140312e68`-`0x140313068` (it looks like 19 consecutive slots from
`0x140312e98`, but that undercounts). 45 slots in the range have the full
resolve-once signature:

```
mov  reg, qword ptr [rip + disp]
test reg, reg
cmovne/cmove <state>, <state'>     ; the branch, folded into MBA + cmov
...
mov  qword ptr [rip + disp], reg   ; written exactly once
```

24 named from emulation, 7 more by call shape, the remaining 14 listed with
`api: null` (inventory built by pairing loads with stores). `ptrtable.json`
carries all 69 slots known.

The base register is MBA-computed, but the addressing is ordinary. The one
indirect call site observed, `0x14017c231`, had `rax == 0x140312f10` and
displacement 0: `call qword ptr [&slot]`. Slot loads are plain rip-relative.
The MBA is in how the base register gets built.

## call indirection through the constant pool

Every direct call is rewritten as:

```
mov    Rp, qword [rip + <pool slot in 0x140295000-0x140310000>]
movabs Rk, <imm64 K>
add    Rp, Rk
call   Rp
```

The pool slot holds `(target - K)`. All 235 distinct `(pool, K)` pairs land on
an exact function entry from `.pdata`: no near-misses, nothing
mid-instruction. That's a complete static call graph for the pass.

Most-targeted: `sub_140036f90` (36 pairs), `sub_140044210` (8),
`sub_14003ab10` (8), `sub_1400875c0` (7), `sub_140278400` (6).

`K` isn't a per-target key. `0x0448411b2b3b788a` appears 6 times for
`sub_140036f90` and once for `sub_14003ab10`, with a different pool slot each
time. It's a per-site random offset the pool slot absorbs.

`sub_140036f90` is the CRT deallocator: `cmp rdx, 0xfff`, tail-jump to
`sub_14025505c` for small blocks, otherwise fetch the pointer stashed at
`block - 8`. MSVC's over-aligned deallocation path.

## `sub_140258c20` is `__chkstk`

Not a decryptor, no context buffer.

78 bytes (`0x140258c20`-`0x140258c6e`), verbatim MSVC `chkstk.asm`: saves
r10/r11, computes `rsp+0x18 - rax`, compares against `gs:[0x10]`
(`TEB.StackLimit`), walks down a page at a time writing a zero byte. Size comes
in RAX, not RCX.

1,703 call sites in 177 functions (`sub_140001280` 403, `main` 335,
`sub_140138680` 121, `sub_14003ab10` 99, `sub_1400b2d10` 76, ...).

In the deflattened listing it looks like a decryptor taking a context:

```
call sub_140258c20(0x95acb240, ?, ?, ?)
mov  qword [fp-0x1f0], fp-0x368
```

but the "arguments" are just whatever rcx/rdx/r8/r9 hold at the call, leftover
MBA temporaries. The raw code is a dynamic alloca:

```
14003ab41  imul eax, dword [rip+0x2d112d], 0xeada990     ; MBA → element count
14003ab4b  imul ecx, dword [rip+0x2d1127], 0x8be8478a
14003ab55  lea  eax, [rax + rcx - 0x193d896f]
14003ab5c  lea  rax, [rax*4 + 0xf]                       ; count*4, round to 16
14003ab64  and  rax, 0xfffffffffffffff0
14003ab6e  call 0x140258c20                              ; __chkstk
14003ab73  sub  rsp, rax
14003ab76  mov  rax, rsp
14003ab79  mov  qword [rbp+0xe8], rax                    ; keep the pointer
```

So there's a separate obfuscation pass here: every fixed-size local array is
turned into an alloca of MBA-computed size, and frame layout can't be read off
the prologue. The recurring "32-bit magic as arg0" is the MBA temporary; the
"store of a stack buffer pointer" after each call is the compiler keeping the
alloca. The `fp-0x418` variant (`call sub_140258c20(fp-0x418, ...)` with a
magic in arg3) is the same thing, rcx still holding a local's address from an
earlier `lea`.

## string decryptor: `sub_14003ab10`

`0x14003ab10`-`0x140042ef7`, 0x83e7 bytes. Repeating-key XOR, one loop per
string, all merged into one function.

It deflattens fully: 417 segments, all reachable; 313 nodes and 501 edges after
compaction; terminators 191 `br`, 121 `goto`, 1 `ret`; 921 residual
instructions. The 191 branches look like a switch on an unrecoverable stack
slot, but they're a sorted binary search tree over the state dword at
`[fp-0x988]`.

No references anywhere in the image except its own `.pdata` entry. Reached only
through the pool+K call indirection (8 distinct `(pool, K)` pairs, 13 call
sites).

Body: 99 allocas in the entry block (one output buffer per stub), the
191-branch binary search dispatcher, then the XOR loops. The loop at
`0x14003f038`:

```
mov    rdi, [rbp+0xe8]        ; &i
movsxd rcx, dword [rdi]
mov    rax, [rbp+0xf8]
mov    rax, [rax]             ; src
movzx  r8d, byte [rax+rcx]
<MBA → 0x1d>                  ; key length
mov    eax, ecx
xor    edx, edx
div    r10d                   ; i % keylen
movsxd rax, edx
mov    rdx, [rbp+0x4d8]       ; key, from the argument block
xor    r8b, byte [rdx+rax]
mov    rax, [rbp+0x4d0]       ; dst, from the argument block
mov    byte [rax+rcx], r8b
```

Real `div`, so key lengths aren't powers of two. Two recovered: 29 bytes
(`0x1d`, stub at `0x14003f038`; matching `add rax, 0x1d` key-end pointer at
`0x14003dfd5`) and 17 bytes (`0x11`, stub at `0x14003f129`).

Callers pass a 0x210-byte by-value argument block, zero all of it, and fill
exactly one `(destination, key)` pair plus one dword. At `0x14004f2de`:

```
sub    rsp, 0x210
mov    dword [rsp+0x200], ecx
xorps  xmm0, xmm0
movups [rsp+0x1f0], xmm0        ; ×31, zeroing the whole block
lea    rcx, [rip+0x234b06]
mov    [rsp+0x1e8], rcx         ; → 0x140283e18  (.rdata, the key)
lea    rdi, [rip+0x2c4887]
mov    [rsp+0x1e0], rdi         ; → 0x140313ba8  (.data, the destination)
xor    ecx/edx/r8d/r9d
call   rax
```

That's a third pass, function merging: 60-odd tiny decrypt functions in one
body, every stub but the selected one seeing null pointers.

Recovered `(destination, key)` pairs:

| call site | block offsets | destination (.data) | key (.rdata) |
| --- | --- | --- | --- |
| `0x140100672` | +0x80 / +0x88 | `0x1403139a8` | `0x140283871` |
| `0x1400a7404` | +0x90 / +0x98 | `0x1403139c0` | `0x1402838b1` |
| `0x1400e64fe` | +0xa0 / +0xa8 | `0x1403139c8` | `0x1402838de` |
| `0x1400e66cd` | +0xb0 / +0xb8 | `0x1403139d0` | `0x140283903` |
| `0x14007a2dc` | +0xc0 / +0xc8 | `0x1403139dc` | `0x14028393e` |
| `0x140222ca4` | +0x170 / +0x178 | `0x140313acc` | `0x140283c20` |
| `0x14004f2de` | +0x1e0 / +0x1e8 | `0x140313ba8` | `0x140283e18` |

`.rdata` `0x140283840`-`0x140283e80` is a table of per-string keys, not
ciphertexts. Six more call sites (`0x1400e4f01`, `0x14012a9c3`,
`0x14012e8a7`, `0x14012fe70`, `0x140130951`, `0x140132fa1`) use a different
instruction shape and aren't decoded.

Two one-shot guards in `.data`, right beside the plaintext they protect:
`mov dword [0x140313c08], 1` at `0x1400406b7` and
`mov dword [0x140313bc4], 1` at `0x140040736`. No lock, no interlocked op, so
two threads decrypting the same string race. Benign, both write the same bytes.
Flagged in `strings.cpp`.

### no plaintexts recovered

The loop reads ciphertext through an alloca'd pointer slot (`[rbp+0xf8]`), so
the ciphertext is built into a stack buffer by immediate stores inside each
stub. Only 2 of the ~60 stubs survive into the 921 residual instructions; the
rest get pruned as unreachable under the recovered state, immediate stores and
all. Not one `(ciphertext, key, length)` triple recovered end to end.

Cheap attacks against all 7 `.rdata` blobs, all failed (nothing above noise on
a printable-ratio score of 0.85):

- blob as `key[L] || ciphertext` for every split L in 1...47
- blob XOR the 256-byte module key at `0x140293f60`
- blob XOR the 32-byte AES key at `0x140293f40`
- single-byte XOR, all 256 keys

Getting the plaintexts needs per-selector emulation of `0x14003ab10`.

Worth testing: this is probably where the missing API-name strings live.
`bcrypt.dll` and every `BCrypt*` name are absent from the image, the decrypt
destinations (`0x1403139a8`-`0x140313ba8`) sit in `.data` immediately below
the slot table (`0x140312e68`-`0x140313068`), and something has to hand
`GetProcAddress` an ANSI name. Plausible, unproven.

## `0x140293f40` is an AES-256 key

`0x1401a729d`, seven arguments, which can only be
`BCryptGenerateSymmetricKey`:

```
sub  rsp, 0x40
mov  [rsp+0x30], edx          ; arg7 dwFlags
mov  [rsp+0x28], r8d          ; arg6 cbSecret
lea  rdx, [rip+0xeccb6]       ; → 0x140293f40
mov  [rsp+0x20], rdx          ; arg5 pbSecret
mov  rdx, [rbp+0x530]         ; arg2 phKey
mov  r8,  [rbp+0xe50]         ; arg3 pbKeyObject
call rax                      ; arg1 rcx = hAlgorithm, arg4 r9d = cbKeyObject
```

Folding the two MBA chains feeding the stack slots (concrete evaluation, with
the read-only pool and `.rdata` as constants):

```
pbSecret = 0x140293f40
cbSecret = 0x20   (32)
dwFlags  = 0
```

32-byte literal key, on an algorithm handle opened with `L"AES"` and switched to
`L"ChainingModeGCM"`: AES-256-GCM.

Key bytes, straight from the file (it sits immediately before the module XOR
key at `0x140293f60`, shipped as `module/xor_key.bin`):

```
a3 7f 2c b1 58 e4 91 0d f6 43 ba 27 6e d9 15 8c
72 3a c5 89 1f e7 4b 06 d3 9e 61 ac 34 78 f2 b0
```

Second confirmation of GCM: at `0x1401a72a4` a struct is zeroed and its first
dword set by MBA. Folded, that dword is `0x58`, exactly
`sizeof(BCRYPT_AUTHENTICATED_CIPHER_MODE_INFO)` on x64. That struct only exists
for authenticated modes. The 10-argument call at `0x1401a9046` passes it as
`pPaddingInfo` with `pbIV = NULL`, which is how GCM gets called.

### bcrypt strings are in the clear

Unlike the API names, these are plain UTF-16 in `.rdata`, and they pin the
cipher without executing anything:

| address | string | constant |
| --- | --- | --- |
| `0x140284836` | `L"ObjectLength"` | `BCRYPT_OBJECT_LENGTH` |
| `0x140284850` | `L"ChainingMode"` | `BCRYPT_CHAINING_MODE` |
| `0x14028486a` | `L"AES"` | `BCRYPT_AES_ALGORITHM` |
| `0x140284872` | `L"ChainingModeGCM"` | `BCRYPT_CHAIN_MODE_GCM` |
| `0x140284892` | `L"SHA256"` | `BCRYPT_SHA256_ALGORITHM` |

### aes-gcm slots

Seven, all in the AES-GCM chain. The order of their store sites matches the
canonical BCrypt call order, and four are also pinned by their arguments. All
`inferred` in `ptrtable.json`, none executed.

| slot | API | evidence |
| --- | --- | --- |
| `0x140312f60` | `BCryptOpenAlgorithmProvider` | 4-arg call `0x1401a3a7e`/`0x1401a3ad0`, `rdx = L"AES"`, `r8 = NULL` |
| `0x140312f68` | `BCryptSetProperty` | 5-arg call `0x1401a4aae`, `rdx = L"ChainingMode"`, `r8 = L"ChainingModeGCM"` |
| `0x140312f70` | `BCryptGetProperty` | call `0x1401a5d3a`, `rdx = L"ObjectLength"` |
| `0x140312f78` | `BCryptGenerateSymmetricKey` | 7-arg call `0x1401a729d`, key/length/flags folded as above |
| `0x140312f80` | `BCryptEncrypt` **or** `BCryptDecrypt` | 10-arg call `0x1401a9046`, `pbIV = NULL`, `pPaddingInfo` = the 0x58 block |
| `0x140312f88` | `BCryptDestroyKey` | 1-arg call `0x1401aa41f` on the handle `0x140312f78` produced |
| `0x140312f90` | `BCryptCloseAlgorithmProvider` | 2-arg call `0x1401ab9c2` on the AES algorithm handle |

Listed with structure but no API (`api: null` in `ptrtable.json`):
`0x140312ec8` (8 store sites), `0x140312ed8`, `0x140312ef8`, `0x140312f08`,
`0x140312f18`, `0x140312f20`, plus `0x140312e68`-`0x140312e90`,
`0x140312f98`-`0x140313068`, `0x140313070`-`0x140313090`. Each entry carries
its store/load sites and enclosing function.

### sha-256 slots

`0x140312ee8`-`0x140312f38`, named from emulation. Static call sites:
`BCryptOpenAlgorithmProvider(..., L"SHA256", NULL, 0)` at `0x14016e4cb` and
`0x14016e647`; `BCryptGetProperty(..., L"ObjectLength", ...)` at `0x14017153a`,
`0x14017279e`, `0x1401db420`, `0x1401f9c25`. Four `ObjectLength` sites and
four `SHA256` sites fit two hash contexts (whole file, in-memory `.text`), each
cloned by the flattener.

## aob scanner at `0x1400676a0`

`0x1400676a0`-`0x140067eb7`, 0x817 bytes. Called twice, from `0x140065bd6`
and `0x140065bfa`, both inside `sub_140062c30` (the two prologue scans). Itself
flattened; dispatcher is the loop at `0x140067c3e`.

Interface: `mov qword [rbp+0x10], 0xfffffffffffffffe` at entry is the MSVC C++
EH unwind cookie, so it owns objects with destructors. `rcx` goes to
`[rbp-0x70]`, is reused as arguments 2 and 3 to `sub_14006fc40`, and is folded
into the MBA that builds that call's first argument. Probably the hidden sret
pointer, matching `mov rax, rsi` at exit. `rdx` goes to `[rbp-0x68]` and is
never read again: `<unknown>`.

Three dynamic allocations, at `0x1400676ef`, `0x14006771e` and `0x140067755`,
all `lea rax, [rax*8 + 0xf]`, so qword arrays, not byte arrays: block 0 → the
result container (`rbx`), block 1 → `[rbp-0x80]`/`[rbp+8]` (zeroed at
`0x140067b12`), block 2 → `[rbp-0x78]`.

Patterns are computed into those blocks by `movabs r, imm64` /
`imul r, qword [rip+pool]` pairs at `0x140067761`-`0x14006783x` plus an
and/or/add/xor/shld tree at `0x140067a42`-`0x140067af3`, never stored as bytes.
The pool is read-only, so they fold out. Withheld, not unknown.

Shape only: two patterns, each a short run of qwords with a companion mask
run, describing a function prologue in the target. The separate mask block
makes them wildcard signatures rather than exact byte strings.

The comparison itself is `sub_14006fc40` (`0x14006fc40`, 0xb7a bytes,
`0x1400676a0` is its only caller). Not reconstructed: flattened, not
deflattened, never reached in emulation.

Cleanup path: `mov rcx, [rbx]` then the pool+K indirect call at `0x140067ccf`
(pool `0x14030ef20`, `K = 0x1bf4dd990b1ebe08`), one argument. Probably frees
the result buffer on the no-match path.

`sub_140062c30`'s address appears in `.rdata` at `0x14028d508` only inside an
MSVC IP-to-state map, so no code reference either. RTTI puts the enclosing
object at `Hyperion::PatchExternalChecks` `lambda_2` inside a
`Concurrency::task` (type descriptors `0x140294750`, `0x140294820`,
`0x140294f60`, `0x1402950d0`), so the scan runs async.

What it scans is still unknown. Region base and size come through
`sub_140062c30`, whose callers aren't resolved. "Patch existing Roblox code so
a running thread enters the mapped module" is an inference from the RTTI name,
the lack of any thread-creation primitive, and the payload having no exports.
No write has been observed.

## open questions

Need a dynamic trace:

- Every `0x14003ab10` plaintext (one run per selector value).
- Direction of the single 10-argument `BCryptEncrypt`/`BCryptDecrypt` call at
  `0x1401a9046`, and the nonce/tag sources.
- Getting past the "No keys received, please inject from the UI" gate to reach
  the AES path live.
- `sub_14006fc40` (the actual AOB comparison loop) and the scan region handed
  to it.
- Names for the 14 slots still at `api: null`.

Static, not done yet:

- Where each `GetProcAddress` name comes from at its call site.
- `rdx` on entry to `0x1400676a0`.
- Bodies of `sub_1400c2230` and `sub_140104020`, the two UNICODE_STRING
  builders. Both resolve `RtlInitUnicodeString` twice alongside `LoadLibraryW`
  and `GetProcAddress`, the shape of code ready to fall back to `LdrLoadDll` or
  build an `OBJECT_ATTRIBUTES`. Not determined.
- `sub_1400ef250`, the most-called non-CRT function (33 direct calls, 23 from
  `main`), 0x11657 bytes, deflattens, holds 5 of the 23 resolver instances.
  Not reconstructed.
