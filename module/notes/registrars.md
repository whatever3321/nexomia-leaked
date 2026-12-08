# registrars

Every row in `api_map.csv` names the function that did the registration. 61
registrars, what each one is, and how the `owner` column was decided for its
rows. No identity is guessed from a name: each comes from the `lua_setfield` /
`lua_createtable` / `luaL_register` trace through the function, and the owner
from the table the trace was writing into at the time.

`subsystem` is the file in `src/` holding the handler bodies, except
`luau_stdlib`, which is upstream Luau and goes in `luau_stdlib.csv`.

| registrar | rows | identity | subsystem | member owner |
|---|---|---|---|---|
| `0x1802b8470` | 6 | luaopen_base | luau_stdlib | _G |
| `0x1802b90a0` | 1 | luaopen_bit32 | luau_stdlib | bit32 |
| `0x1802b9bc0` | 1 | luaopen_buffer | luau_stdlib | buffer |
| `0x1802bf760` | 0 | coroutine.finally handler | luau_stdlib | <not a registrar> |
| `0x1802c2940` | 1 | luaL_sandboxthread | environment | metatable of the sandbox globals table |
| `0x1802c4a30` | 8 | luaopen_math | luau_stdlib | math |
| `0x1802c6c40` | 1 | os.date handler | luau_stdlib | os.date() result table |
| `0x1802cd250` | 2 | luaopen_string | luau_stdlib | string |
| `0x1802d2910` | 2 | luaopen_table | luau_stdlib | table |
| `0x1802d3b50` | 1 | luaopen_utf8 | luau_stdlib | utf8 |
| `0x1802d4a00` | 4 | luaopen_vector | luau_stdlib | vector |
| `0x180316310` | 20 | register_bit | misc | bit |
| `0x180318670` | 31 | register_console | console | _G |
| `0x18031dc50` | 9 | debug.getinfo handler | debug_proto | debug.getinfo() result table |
| `0x18031ef30` | 12 | debug.getcallstack handler | debug_proto | debug.getcallstack() frame table |
| `0x180322820` | 59 | register_debug | debug_proto | debug |
| `0x180325a20` | 10 | register_drawing | drawing | Drawing |
| `0x180326490` | 1 | getgc handler | environment | weak-table metatable |
| `0x180326600` | 1 | getallthreads handler | environment | weak-table metatable |
| `0x180329c90` | 55 | register_environment | environment | _G |
| `0x180331920` | 36 | register_filesystem | filesystem | _G |
| `0x180338ec0` | 2 | newlclosure continuation (a) | closures | NewLuaClosure |
| `0x18033a640` | 2 | newlclosure continuation (b) | closures | NewLuaClosure |
| `0x180341420` | 68 | register_closures | closures | <per-table, see rows> |
| `0x180358130` | 23 | register_input | input | _G |
| `0x18035dcc0` | 5 | request result builder | http | request() result table |
| `0x180365200` | 334 | register_aliases | misc | <per-table, see rows> |
| `0x18036e630` | 2 | register_isnetworkowner | instances | _G |
| `0x18036f020` | 2 | register_globals_aliases | environment | _G |
| `0x18036fdb0` | 55 | register_actors | actors | syn |
| `0x180376870` | 2 | getinstanceindex handler | instances | getinstanceindex() result table |
| `0x180376a40` | 26 | register_instances | instances | _G |
| `0x180378d00` | 2 | register_script_globals | instances | _G |
| `0x18037b7a0` | 75 | register_closure_checks | closures | _G |
| `0x18037cd30` | 3 | HookConnection | signals | hookconnection() result table |
| `0x18037f450` | 2 | getsignalargumentsinfo h. | instances | getsignalargumentsinfo() result table |
| `0x1803807d0` | 45 | register_signals | signals | _G |
| `0x180381d00` | 12 | register_signal_classes | signals | <per-table, see rows> |
| `0x180382710` | 18 | register_metatables | metatables | _G |
| `0x180382a70` | 10 | register_websocket | http | <per-table, see rows> |
| `0x18039e490` | 54 | RegisterObjectMetatables | metatables | <per-metatable, see rows> |
| `0x1803a4860` | 4 | register_mt_Drawing | metatables | DrawingMt |
| `0x1803a5c00` | 4 | register_mt_AllFilter | metatables | AllFilterMt |
| `0x1803a65d0` | 4 | register_mt_ArgCountFilter | metatables | ArgCountFilterMt |
| `0x1803a6dc0` | 4 | register_mt_ArgumentFilter | metatables | ArgumentFilterMt |
| `0x1803a74e0` | 4 | register_mt_CallerFilter | metatables | CallerFilterMt |
| `0x1803aa290` | 5 | register_mt_SynConnection | metatables | SynConnectionMt |
| `0x1803aab40` | 4 | register_mt_InstanceTypeFilter | metatables | InstanceTypeFilterMt |
| `0x1803ab4b0` | 4 | register_mt_NamecallFilter | metatables | NamecallFilterMt |
| `0x1803ac2a0` | 4 | register_mt_NotFilter | metatables | NotFilterMt |
| `0x1803acb50` | 4 | register_mt_LuaStateProxy | metatables | LuaStateProxyMt |
| `0x1803ad430` | 4 | register_mt_SynCustomConnection | metatables | SynCustomConnectionMt |
| `0x1803ae8f0` | 5 | register_mt_SynSignal | metatables | SynSignalMt |
| `0x1803b0b50` | 4 | register_mt_TypeFilter | metatables | TypeFilterMt |
| `0x1803b15b0` | 4 | register_mt_UserdataTypeFilter | metatables | UserdataTypeFilterMt |
| `0x1803b1cb0` | 5 | register_mt_ProtoProxy | metatables | ProtoProxyMt |
| `0x1803b2840` | 4 | register_mt_WebSocket | metatables | WebSocketMt |
| `0x1803b5570` | 0 | overlay gui builder | instances | <not a registrar> |
| `0x1803b5820` | 1 | __iter handler | metatables | weak-table metatable |
| `0x1803b5c90` | 7 | register_SynRobloxGlobals | environment | SynRobloxGlobals |
| `0x1803b6e80` | 2 | register_env_aliases | environment | _G |

## owner resolution

Four cases, in the order the generator applies them:

1. **`luaL_register` loop.** `luaopen_*` passes a library name and a NULL-terminated
   `luaL_Reg` array; every member of the array belongs to that library. These rows
   are in `luau_stdlib.csv`, not `api_map.csv`.
2. **One table per registrar.** A single `lua_createtable`, a run of
   `lua_setfield(L, -2, name)`, then one
   `lua_setfield(L, LUA_GLOBALSINDEX, "<Table>")`. Everything in the run is owned
   by `<Table>`.
3. **`<per-table, see rows>`.** The registrar builds several tables in one body
   (`register_closures`, `register_aliases`, `register_signal_classes`,
   `register_websocket`, `RegisterObjectMetatables`). Owner is tracked per
   `lua_createtable` / `new_metatable` the trace passes through, so rows from the
   same registrar can carry different owners.
4. **Result-table and frame-table builders.** `debug.getinfo handler`,
   `getinstanceindex handler` and the like aren't registrars: they build a table
   at call time and set fields on it. Their field names are kept as rows with
   `kind=field` and an owner naming the table, since the names are part of the API
   surface even though nothing registers them.

## tail-call registrations

Fifteen registrations end in `return lua_setfield(L, LUA_GLOBALSINDEX, name)`,
with `r8` set in the epilogue after the tracer stops following the block. Each
one checked by hand in the decompiler; they're in the generator's `TAIL_GLOBAL`
list. `NativeObject` is the odd one: its index is `LUA_REGISTRYINDEX` (-10000),
not `LUA_GLOBALSINDEX` (-10002), per the disassembly.

## rows left out of api_map.csv

Four writes that look like registrations but aren't:

- `Name` and `Parent` at `0x1803b5570`: property writes inside the overlay's GUI
  builder.
- `close` and `resume` at `0x1802bf760`: `coroutine.*` members, which belong to
  the stdlib table and are in `luau_stdlib.csv` under `coroutine`.

Three names that come out wrong if a dotted name is narrowed against the wrong
owner: it's `Drawing.new`, not `Fonts.new`; `Drawing.Fonts`, not `Fonts`; and
the `currentline.*` names are bare `debug.getcallstack` frame fields.

## a registrar that is also a hook

`0x1803b6e80` is `register_env_aliases` here and `state_entry_hook` in
`names.json`. Same function: the vtable slot the module installs on every Luau
state (see `src/engine.cpp`). On each new state it sets `_G` and `shared`
directly, then hands off to `register_api_and_autoexec` (`0x1803b60c0`).
