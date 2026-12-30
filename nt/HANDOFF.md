# InfiBase 9.00 for Worldgroup NT, 1998-09-02: HANDOFF (2026-12-23)

**Status: byte-identical.** `out/infib.DLL` is TLINK32's own output, 53,248 bytes, `cmp -s` exit 0.
SHA-256, built and released: `40000c38b29acd0f10569273a0bd6e2846233883404086aa47852a79a29a4c48`.

    python3 build.py        # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then section by section

`compare.py -r` also prints the bytes that differ. Do not use it on a build whose activation table differs.

## Reference

`INFIB.Z` in `InfiBase 9.00 NT.zip`; the DLL in it is dated 1998-09-02 21:47:20, nine minutes after the DOS one. Its
`INFIBASE.MSG` is the DOS archive's, byte for byte; `build.py` takes the message numbers from it.

## Files

| File | Functions |
|---|---|
| `src/INFIB.C`: start-up, menus, ads, replies, credit cards, text helpers | 69 |
| `src/INFIBUTL.C`: topics, forms, prompts, logs, attachments | 31 |
| `src/INFIBCS.C`: requests of the Windows client | 33 |
| `src/ACTVCODE.C`: the vendor's activation check | 3 |
| `src/INFIB.H`: types, globals, prototypes | |

- `ACTVCODE.C` is GunFighter NT's file; only the included header's name and the address comments differ. **Do not publish
  or commit it.** The same goes for the DLL, `ref/`, `obj/` and `out/` (vendor files).
- `INFIB.C` has two literals to treat the same way: a BBS registration number and a card number that always passes.
- `vendor/` (Worldgroup headers, import libraries made by Borland's IMPLIB) and `tools/iszextract.py` (InstallShield 3
  extractor) are copies of `../the-doctor-nt`.

## Toolchain

GunFighter NT's: Borland C++ 5.0, files of 8 August 1996, `research/nt-gsbl/toolchain/BC5`, under Wine; `build.py` checks
the hashes.

- `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k- -N- -Ob -Oe -Ot -Ol -Oc -Z -Om`
- `TLIB /C` puts `ACTVCODE.OBJ` in a library: in the original it comes after the C runtime's objects.
- `TLINK32 -Tpd -ap -c -m -V3.10`, no `.DEF` file: `C0D32.OBJ INFIB.OBJ INFIBUTL.OBJ INFIBCS.OBJ`, then
  `CW32MTI IMPORT32 wgserver galgsbl galme ACTVCODE`.
- libfaketime holds 1998-09-02 21:47:20 (UTC) for the compiler and linker. TimeDateStamp `adea2522` is Borland's: DOS date
  in the low word, DOS time in the high word. Tools that read it as Unix time show 2062.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.

## Differences from the DOS source (`../infibase-dos/SRC`)

The features, texts and tables are the same. What differs:

- `int` is 32 bits, structures are aligned, and many fields are `SHORT`. In front of the text an `INFIB.DAT` record has 174
  bytes (DOS 166); `INFIBUSR.DAT` 52 (50), `INFIBATT.DAT` 116 (115). The data files are not interchangeable. BCC32
  confirmed the offsets in `INFIB.H`.
- `client_date` and `client_time` of an ad, and `flags` of a session, are `int`.
- The path in `RequestState` has `MAXPATH` (260) characters, not 80.
- Variable-length ads are stored with `offsetof(text) + strlen + 1`; the DOS source's `sizeof(AdRecord) + strlen` would be
  one byte too long here, because of the padding.
- Uninitialized instead of zero: the static buffers of the text helpers and the activation check.
- `INFIB_GLOBALS` is not needed: `INFIB.C` may see its globals as `extern` first.
- Same logic, other form, because BCC32 compiles the forms differently and does not merge equal endings: `topic_input`,
  `read_number_input`, `listing_input`, `keyword_input`, `list_by_number`, `list_by_date`, `send_next_ad` and others. There
  is no `goto` left.

The oddities listed in the DOS handoff are in this DLL too.

The match proves code and data, not names, comments or layout. The DLL was not run on a BBS. Nothing outside this
directory was changed, and nothing was committed.
