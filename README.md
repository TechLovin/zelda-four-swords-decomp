# The Legend of Zelda: Four Swords FOR NINTENDO GAMECUBE (G4SE01) decompilation

[![Progress](https://bytematch.dev/TechLovin/zelda-four-swords-decomp.svg)](https://bytematch.dev/TechLovin/zelda-four-swords-decomp)

Started from scratch with [decomp.wtf](https://decomp.wtf) on [dtk-template](https://github.com/encounter/dtk-template),
the layout GameCube and Wii decomps use. Every build rebuilds `main.dol` and checks it against your copy, byte for byte.

1. Put your own copy of the game in `orig/G4SE01/` (never commit it).
2. `python configure.py` (downloads the tools it needs), then `ninja`.
3. Decompiled code goes in `src/`; `objdiff` (objdiff.json) shows each function's progress.

Compiler: CodeWarrior GC/1.3.2 (change `config.linker_version` in configure.py if the game used another).

## Progress

The badge above is from [ByteMatch](https://bytematch.dev/TechLovin/zelda-four-swords-decomp), which reads objdiff's `report.json`. CI cannot build it without the original
`main.dol`, so the maintainer runs `tools/upload_report.py` after each push to `main`. It builds the published commit in
a temporary folder and sends only the report; `--dry-run` builds without sending.
