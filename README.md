<p align="center">
  <img src="src/assets/screenshot.png" width="600" alt="Final Fantasy XIII's title menu with the added QUIT GAME row">
</p>

Final Fantasy XIII from Steam, on Linux, set close to its PS3 release, with a way to quit it.

- **Settings**: 1280x720, 2x edge smoothing and 30 FPS, the fixes of [FF13NovaFix](https://github.com/Kartin8/FF13NovaFix), no launcher window
- **[Start logo](src/logo-hold/main.rs)**: the Square Enix logo stays for 2.6 seconds as on the PS3, not the PC version's 0.4
- **[Quitting](src/plugins/instant-exit/instant-exit.c)**: a QUIT GAME row in the title menu, Alt+F4 with no question, Escape does nothing

[src/installing.md](src/installing.md) says what goes where, what it changes and how it comes out.
Tested only on Linux. Code [AGPL-3.0-or-later](LICENSE), the rest [CC BY-SA 4.0](LICENSE-PROSE), apart from the game's art in the picture.
