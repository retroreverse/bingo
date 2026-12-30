# Bingo for Worldgroup 3 DOS, 1998-07-03: HANDOFF (2026-12-23)

**Status: byte-identical.** `INFBG.DLL` is TLINK's own output, 23,044 bytes, `cmp -s` exit 0.
SHA-256, built and released: `6fb877c2de3958010aebe780e65eb101c0dc53153334fbf3d00b5c923395523c`.

    python3 build.py        # deletes build/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

## Files

- `SRC/INFBG.C`, `SRC/INFBG.H`: the game, 35 functions (code segment 1 from 0629, data segment 2).
- `SRC/ACTVCODE.C`: the vendor's activation check, 3 functions (segment 1 from 1DB9, data segment 3). It is GunFighter's
  file with one record fewer (20, not 21); the code is the same. **Do not publish or commit it.** The same goes for
  `INFBG.DLL`, `ref/` and `build/` (vendor files).
- `prepare.py` (staging), `dos.py` (DOSBox runner), `ne.py` (NE reader). `build/` holds the last build and the link map.

The message numbers come from the archive's `INFBGMSG.MSG`, through the SDK's `WGSMSX.EXE`.

## Toolchain

| Tool | Version | SHA-256 starts |
|---|---|---|
| `BCC.EXE` | **Borland C++ 5.0, 1996-02-21** | `572bd0ef40a380cc` |
| `TLINK.EXE` | 7.1.32.2, from the 5.01 kit | `56119244595b4568` |
| `MATHH.LIB` | Borland C++ 5.01 | `147253ccf4a88be1` |
| `FPDMY.OBJ`, `PHAPI.LIB` | Phar Lap 286 3.12, BC4 set | `a06d4598b3090723`, `9a3858381611d55b` |
| `TASM.EXE` | 4.0, start-up object only | `30b5dd70bb8d9770` |

**The compiler is not GunFighter's.** Borland C++ 5.01 writes `test word ptr [flags],n` where this DLL has
`test byte ptr`; 5.0 writes the byte form. The C headers, linker and library are the 5.01 kit's and match as they are;
the 5.0 ones were not tried.

SDK headers, `.DEF` files and `WGSMSX.EXE` are the Worldgroup 3.00 DOS SDK's. Flags (its `GCRULES.MAK`, `OS=DOS MODEL=P`):
`-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`, plus warning switches and `-g0`.
Link: `C0WGDLL FPDMY INFBG ACTVCODE`, `PHAPI WGSERVER GALGSBL GALME MATHH`, `/m /n /s /Twd`, `NODEF.DEF`.

**Reconstructed input:** the SDK links `bc5\lib\c0phdll.obj`, and no copy is known here. `C0WGDLL.OBJ` is assembled from
`research/dos-gsbl-wg3/src96/c0wgdll.asm` plus an empty `FARORDER` segment. It is the only assembly in the build.

## Found in the original, and kept

The match proves code and data, not names, comments or layout.

- The number of top players is read from `CALLLEN` (seconds between balls), limited to 1..20; `EGOCNT` is never read.
  `EGOTRIP` is never read either.
- `sau:bingo` and `sau:addcrd` trust the client: the server checks neither the card nor the amount of credits.
- `INFBG.DAT` is not closed at shutdown.
- The fourth number of the `sau:stat` answer is never set.
- The two `memset` calls on the called balls stop one byte short of the array; harmless, as that byte is always 0.
- `test_message_tick`, `send_to_others`, `send_to_bystanders`, `ball_letter` and `list_advertisements` are called by nobody.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
