# InfiBase 9.00 for Worldgroup 3 DOS, 1998-09-02: HANDOFF (2026-12-23)

**Status: byte-identical.** `INFIB.DLL` is TLINK's own output, 81,924 bytes, `cmp -s` exit 0.
SHA-256, built and released: `96815bd5da3e610316129107f3a1b034ce9768f66bc093e42cdcf9e13959bbfa`.

    python3 build.py        # deletes build/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

## Files

| File | Functions | Code / data segment |
|---|---|---|
| `SRC/INFIB.C`: start-up, menus, ads, replies, credit cards, text helpers | 69 | 2 / 6 |
| `SRC/INFIBUTL.C`: topics, forms, prompts, logs, attachments | 31 | 3 / 7 |
| `SRC/INFIBCS.C`: requests of the Windows client | 33 | 4 / 8 |
| `SRC/ACTVCODE.C`: the vendor's activation check | 3 | 5 / 9 |
| `SRC/INFIB.H`: types, globals, prototypes | | |

- `ACTVCODE.C` is GunFighter's file; only the name of the included header differs. **Do not publish or commit it.** The
  same goes for `INFIB.DLL`, `ref/` and `build/` (vendor files).
- `INFIB.C` has two literals to treat the same way: a BBS registration number and a card number that always passes.
- `prepare.py` (staging), `dos.py` (DOSBox runner), `ne.py` (NE reader). `build/` holds the last build and the link map.

The message numbers come from the archive's `INFIBASE.MSG`, through the SDK's `WGSMSX.EXE`.

## Toolchain

Exactly GunFighter's (`../../games/gunfighter-dos/HANDOFF.md`): Borland C++ 5.01, TLINK 7.1.32.2, Phar Lap 286 3.12
(`FPDMY.OBJ`, `PHAPI.LIB`), Worldgroup 3.00 DOS SDK, TASM 4.0 for the start-up object only. `build.py` checks the hashes
of the tools.
Flags: `-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op -w-sus -w-sig -w-pin
-w-pro -g0`.
Link: `C0WGDLL FPDMY INFIB INFIBUTL INFIBCS ACTVCODE`, `PHAPI WGSERVER GALGSBL GALME MATHH`, `/m /n /s /Twd`, `NODEF.DEF`.

`C0WGDLL.OBJ` is the workspace's reconstruction of the SDK's lost `c0phdll.obj`, assembled from
`research/dos-gsbl-wg3/src96/c0wgdll.asm` plus an empty `FARORDER` segment. It is the only assembly in the build.

## What the match depends on

- `INFIB.C` defines its globals without seeing them as `extern` first (`INFIB_GLOBALS`). Otherwise BCC puts them in
  another order and reaches the arrays and structures through far pointers.
- Where a function returns, and which side of an `if` comes first, decides which equal endings BCC merges. The `goto`s in
  `topic_input` and `read_number_input` are there for that; `topic_input` matches in several forms, so its layout is a
  choice.
- `delete_attachment` has a third parameter that it does not use.

## Found in the original, and kept

The match proves code and data, not names, comments or layout.

- On the BBS with one particular registration number, the global command `/getem` shows anybody the Sysop's password.
- An unregistered copy deletes every ad each time it starts.
- `card_number_ok` always accepts one built-in number. `card_is_valid`, which checks the expiry date, is never called.
- `delete_ad`, for the client, joins directory and file name without a backslash, so the attachment stays on the disk.
- `is_subject_field` looks at 18 entries of an array of 5, and so into the next topics.
- `ad_in_use` always returns 0: the "ad is in use" messages never appear.
- `!SESSION->flags & ALERT_SET` negates first, so it is true only when no flag at all is set. With any other flag set, a
  new alert is taken for a change of an old one.
- A quoted reply leaves out the first character of the ad.
- The text of an ad runs into the reply buffer of the session.
- 14 functions are called by nobody, mostly text helpers (`comma_text`, `money_text`, `right_justify` and others).

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
