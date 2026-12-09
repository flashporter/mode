# Mode

**Mode** by Adam Atomic on the Nintendo 3DS. The game's own ActionScript, translated to C with [FlashPorter](https://github.com/flashporter/flashporter).

## Play

Copy `mode.3dsx` to `SD:/3ds/` and start it from the Homebrew Launcher, or install `mode.cia` with FBI and start it from the HOME menu. Sound needs `SD:/3ds/dspfirm.cdc` (dumped from your own console). Saves go to `SD:/3ds/mode/`.

START + SELECT leaves the game.

## Build

```
python engine/tools/port.py build        release/mode.3dsx
python engine/tools/port.py cia          release/mode.cia (needs makerom and bannertool)
```

Needs devkitPro (3ds-dev), Python 3.9 or newer and Pillow.

`engine/`, `generated/`, `assets/` and `flashporter.lock` are written by FlashPorter: changes made there by hand are lost. The game's own files are `original/` (its source), `port/` (functions replaced on the 3DS), `home/` (icon and banner), `tests/` and `port.json`.

## Own code

`port/` holds what the 3DS needs beyond the translated game (the lower screen, 3D depth, touch menus, a menu that has no sense without a mouse): whole generated functions replaced, in `port/common`, `port/3ds` or `port/pc`, and `port/assets` for a replaced picture or data file. The [porting guide](https://github.com/flashporter/flashporter/blob/main/docs/PORTING_GUIDE.md#71-replacing-a-generated-function-for-one-game-port-overrides) explains the format and the `as2c-base` hash.

## Source

Original game: AdamAtomic/Mode.
