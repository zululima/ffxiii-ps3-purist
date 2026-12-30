<p align="center">
  <img src="src/assets/readme-banner.png" alt="ffxiii-ps3-purist: Final Fantasy XIII on Linux the PS3 way">
</p>

Final Fantasy XIII from Steam, on Linux, set close to its PS3 release, with a way to quit it.

| Part | What it does |
| --- | --- |
| Settings | 1280x720, 2x edge smoothing and 30 FPS, with [FF13NovaFix](https://github.com/Kartin8/FF13NovaFix) for its fixes only and no launcher window |
| [Start logo](src/logo-hold/main.rs) | The Square Enix logo stays for 2.6 seconds as on the PS3, where the PC version shows it for 0.4 |
| [Quitting](src/plugins/instant-exit/instant-exit.c) | A QUIT GAME row in the title menu, Alt+F4 with no question, and an Escape key that does nothing |

[src/installing.md](src/installing.md) says what goes where, what it changes and how it comes out.
Tested only on Linux. Code [AGPL-3.0-or-later](LICENSE), the rest [CC BY-SA 4.0](LICENSE-PROSE).
