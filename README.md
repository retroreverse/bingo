# Bingo (`INFBG.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Bingo |
| **DLL / Binary ID(s)** | `INFBG.DLL` |
| **Version(s)** | 1998-07-03 (WG3 DOS & NT) |
| **DOS Platform** | Yes (BC++ 5.0 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (3 merged files, 0 DOS-only, 0 NT-only) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **DOS→NT uppercase type macros / search-and-replace artifacts:** Uses `CHAR, INT, LONG, SHORT, UCHAR, UINT, ULONG, USHORT` (often from lazy DOS 16-bit `int`/`long` → NT Win32 search-and-replace porting).
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Files:*
    - The number of top players is read from `CALLLEN` (seconds between balls), limited to 1..20; `EGOCNT` is never read.
    - `sau:bingo` and `sau:addcrd` trust the client: the server checks neither the card nor the amount of credits.
    - `INFBG.DAT` is not closed at shutdown.

