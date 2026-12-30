# Bingo for Worldgroup NT, 1998-07-03: HANDOFF (2026-12-23)

**Status: byte-identical.** `out/infbg.DLL` is TLINK32's own output, 20,480 bytes, `cmp -s` exit 0.
SHA-256, built and released: `3ab1dd74c78977cc68d98faa97afa1fbe8e363772382a4d290e4b6a71943616d`.

    python3 build.py        # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then section by section

`compare.py -r` also prints the bytes that differ. Do not use it on a build whose activation table differs.

## Reference

`INFBG.Z` in `Bingo unknown (1996-11-06) NT [41fe99].zip`; the DLL in it is dated 1998-07-03 12:02:48. `[42a8d8].zip` has
the same `INFBG.Z`, byte for byte; its `INFBGDIR.Z` is damaged (CRC error). These are the only NT archives of Bingo in the
collection, apart from `_Cracks/`, which was not used.

## Files

- `src/INFBG.C`, `src/INFBG.H`: the game, 35 functions.
- `src/ACTVCODE.C`: the vendor's activation check, 3 functions. It is GunFighter NT's file with one record fewer (20, not
  21), as in Bingo for DOS. **Do not publish or commit it.** The same goes for the DLL, `ref/`, `obj/` and `out/`.
- `vendor/` (Worldgroup headers, import libraries made by Borland's IMPLIB) and `tools/iszextract.py` (InstallShield 3
  extractor): copies of `../../utilities/the-doctor-nt`, except `galgsbl.lib`, which is `../sea-battle-nt`'s: it names the
  DLL `GALGSBL.dll`, in capitals, as the original does.

The message numbers are generated from the archive's `infbgmsg.msg`.

## Toolchain

**Not GunFighter NT's kit.** Borland C++ 5.0 of February 1996, `research/nt-gsbl/toolchain/BC50`, under Wine; `build.py`
checks the hashes. The start-up code decides it: with the August 1996 `C0D32.OBJ` and `CW32MTI.LIB` the DLL gets a longer
start-up and an extra entry stub. `INFBG.C` compiled to the same instructions with both compilers.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`
- `TLIB /C` puts `ACTVCODE.OBJ` in a library: in the original it comes after the C runtime's objects.
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file: `c0d32.obj INFBG.OBJ`, then
  `cw32mti import32 wgserver galgsbl galme ACTVCODE`.
- TLIB and the `<sys/...>` headers are the August kit's; the February copy here lacks them.
- libfaketime holds 1998-07-03 12:02:48 (UTC) for the compiler and linker. TimeDateStamp `605824e3` is Borland's: DOS date
  in the low word, DOS time in the high word. Tools that read it as Unix time show 2021.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix. A Wine helper process
  reports "Unhandled division by zero" in the logs under libfaketime; the compiler and linker are not affected.

## Differences from the DOS source (`../bingo-dos/SRC`)

The game and its texts are the same. What differs:

- `int` is 32 bits, structures are aligned: an `INFBG.DAT` record is 40 bytes (DOS 36), so the data files are not
  interchangeable. `Player` 44 bytes (38), `DemoRecord` 112 (107), `Advertisement` 12 (10).
- State, countdown, called balls and winner are one structure, `game`; its balls are `short`.
- Same logic, other form, because BCC32 compiles the forms differently: the number of players in `sau:stat` has its own
  variable, and `load_advertisements` returns early when there are none.

The oddities listed in the DOS handoff are in this DLL too.

The match proves code and data, not names, comments or layout. The DLL was not run on a BBS. Nothing outside this
directory was changed, and nothing was committed.
