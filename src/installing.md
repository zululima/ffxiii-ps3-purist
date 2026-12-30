# Installing ffxiii-ps3-purist

What goes where, what it changes in the game folder and in Steam, and how each part comes out
again. A coding agent such as Claude Code can install or remove it from this page, in a clone of
this repository. Final Fantasy XIII has to be closed first.

## The game folder

The game folder is `steamapps/common/FINAL FANTASY XIII/` of a Steam library, the one that holds
`FFXiiiLauncher.exe`. The libraries are the `"path"` entries of
`~/.local/share/Steam/steamapps/libraryfolders.vdf`. The program folder below is
`white_data/prog/win/bin/` in it, which holds `ffxiiiimg.exe`.

## What it needs

- Final Fantasy XIII from Steam, app 292120, run with Proton.
- clang, lld and llvm to build the add-on, the packages `clang`, `lld` and `llvm` on Arch Linux.
- Rust and cargo to build the logo program, the package `rust` on Arch Linux, with `libx11`, and
  `logger` from util-linux.
- KDE Plasma 6 and `jq` for with-refresh-rate, which starts the logo program.

## What goes where

| What | Where | From |
| --- | --- | --- |
| FF13NovaFix 1.0.2, a mod by Kartin8 | `d3d9.dll` in the program folder | [https://github.com/Kartin8/FF13NovaFix/releases/tag/v1.0.2](https://github.com/Kartin8/FF13NovaFix/releases/tag/v1.0.2) |
| Its settings | `NovaFix.ini` in the program folder | the block below |
| The exit add-on | `addons/ffxiii-instant-exit.dll` in the program folder | `src/build.sh` builds it into `src/build/` |
| The logo program | `~/.local/bin/ffxiii-logo-hold` | the cargo command below |
| with-refresh-rate, which starts the logo program | `~/.local/bin/with-refresh-rate` | [https://github.com/zululima/arch-desktop/blob/main/src/with-refresh-rate/installing.md](https://github.com/zululima/arch-desktop/blob/main/src/with-refresh-rate/installing.md) |
| PS3 button symbols, optional | two files in `white_data/sys/` | FFXIII - Console Button Prompts by Krisan Thyme, linked in its Steam guide: [https://steamcommunity.com/sharedfiles/filedetails/?id=2010331278](https://steamcommunity.com/sharedfiles/filedetails/?id=2010331278) |

Run from the root of a clone, the first builds the add-on and the second builds and installs the
logo program:

```bash
src/build.sh
```

```bash
cargo install --path src/logo-hold --root ~/.local
```

The program of the symbols mod rewrites `white_imgu.win32.bin` and its file list in
`white_data/sys/`, which hold the pictures for English voices, so keep a copy of both. When Steam
checks the game's files, it puts its own back.

## The settings

`NovaFix.ini`, which turns off what the mod adds beyond its fixes and caps the game at 30 FPS:

```ini
[Graphics]
OverrideLauncherGraphics=Off
AnisotropicFiltering=0
RoundMinimap=Off

[Performance]
FrameRateLimit=30
VSyncMode=On
StartupSound=Off
MenuSounds=Off
LoadedModulesNotificationMode=Never

[Input]
ControllerVibration=On
```

`setup.xml` in the game folder is where the launcher keeps its own settings. Keep a copy of it, then
set these:

| Key | Value | What it means |
| --- | --- | --- |
| `window_mode` | `1` | full screen |
| `full_resolution` | `0` | 1280x720 |
| `mass` | `0` | 2x edge smoothing (MSAA) |
| `shadow_resolution` | `1` | 1024, the PC version's default |
| `confirm_mode` | `true` | the game starts at once, with no launcher window |

The PS3 version draws 1280x720 with 2x MSAA, as
[Digital Foundry's comparison](https://web.archive.org/web/20220206143912/https://www.eurogamer.net/articles/digitalfoundry-final-fantasy-xiii-face-off)
says, and 30 FPS was the consoles' target, as
[Kotaku](https://kotaku.com/report-ffxiii-on-360-isnt-anywhere-near-as-impressive-5486271) reports.
No source gave a figure for the PS3's shadows.

`confirm_mode` is the launcher's own "Do not show this window again." box. Set it to `false` to get
the window back.

## In Steam

The game's launch options, with your home folder, screen and a refresh rate it has that 30 divides:

```text
WINEDLLOVERRIDES=d3d9=n,b /home/you/.local/bin/with-refresh-rate DP-2 120 %command%
```

`WINEDLLOVERRIDES=d3d9=n,b` is how FF13NovaFix's own README has Proton load the mod, and the mod
loads the add-on, so the add-on needs both.

## What the parts do

- **The exit add-on** changes the running game alone, never a file.
  - Alt+F4 and the window's close button close the game without its question.
  - The Escape key, which asks the same question, does nothing.
  - The title menu shows the fourth row that the game builds and hides, named QUIT GAME, and
    choosing it closes the game. The row is written only into the version the add-on was made for,
    whose code it checks first. In any other version the menu stays as it was. The name is in
    English in every language.
- **The logo program** waits for the game's own window. When all four corners of it turn white, it
  pauses the game for 2200 milliseconds and lets it go on, once per start. It gives up 40 seconds
  after the window came up, and a shell started beside it lets the game go on should the program be
  ended during the pause. The PC version shows the logo at full brightness for 0.4 seconds, and two
  recordings of the PS3 version
  ([1](https://www.youtube.com/watch?v=JAOLDeNc91k),
  [2](https://www.youtube.com/watch?v=44AAjldVh2I)) show it for 2.6.

## Checking it

- `NovaFix.log` in the program folder is written at each start and names the add-ons it loaded.
- The logo program logs to the journal:

  ```bash
  journalctl --user -t ffxiii-logo-hold
  ```

Tested on Arch Linux with KDE Plasma 6.8.4 on Wayland and Proton Experimental, at 1280x720, 30 FPS
and 120 Hz, where the logo stood for 2.67 and 2.62 seconds in two starts from Steam. The QUIT GAME
row was tried with a keyboard in a start from Steam, not with a controller. Other sizes, frame rates
and Windows have not been tried.

## Removing it

- Clear the game's launch options in Steam first, since the game does not start with
  with-refresh-rate gone.
- Delete `d3d9.dll`, `NovaFix.ini`, `NovaFix.log` and `addons/` from the program folder. Deleting
  `addons/ffxiii-instant-exit.dll` alone takes out only the exit add-on.
- Copy the kept `setup.xml` back.
- For the button symbols, copy the two kept files back to `white_data/sys/`, or have Steam check the
  game's files.
- Take out the logo program, and with-refresh-rate as its own page says when no other game uses it:

  ```bash
  cargo uninstall --root ~/.local ffxiii-logo-hold
  ```
