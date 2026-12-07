# nexomia-teardown

Notes on the Nexomia Roblox executor, version 0.5.0. Static analysis only.

- [module](module/) - the executor DLL that gets injected into Roblox
- [injector](injector/) - the obfuscated loader that puts it there
- [launcher](launcher/) - the Tauri app you actually open
- [tools](tools/) - decryptor and a constant folder

Short version: the module ships XOR'd with a 256-byte key that sits in plaintext inside the
injector. Once decrypted it's ordinary C++ with RTTI, no VM and no anti-debug. The injector is the
only obfuscated binary and isn't fully solved yet. The launcher encrypts its strings.

```
python tools/unpack.py Bin/Nexomia.dll -o Nexomia_decrypted.dll
```

No binaries in the repo.
