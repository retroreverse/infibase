# InfiBase (`INFIB.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | InfiBase |
| **DLL / Binary ID(s)** | `INFIB.DLL` |
| **Version(s)** | 9.00 (1998-09-02) |
| **DOS Platform** | Yes (NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full (terse comments) |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (5 merged files, 0 DOS-only, 0 NT-only) |
| **Support Utilities** | `INFIBIN.EXE`, `INFIBOUT.EXE` (byte-exact) |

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
    - On the BBS with one particular registration number, the global command `/getem` shows anybody the Sysop's password.
    - An unregistered copy deletes every ad each time it starts.
    - `card_number_ok` always accepts one built-in number. `card_is_valid`, which checks the expiry date, is never called.

