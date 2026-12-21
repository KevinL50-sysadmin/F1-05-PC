# Changelog

All notable changes for players are listed here, newest first. Each GitHub release copies its section.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses
[Semantic Versioning](https://semver.org/).

## [Unreleased]

## [1.3.0] - 2026-12-21

### Added

- **Multi-core processing**, on by default: during a race the VU1 and drawing work runs on a second thread while the
  rest of the game prepares the next frame, so slow CPUs and CPUs with few cores get more frames per second. The
  picture and the game stay the same ([#8](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/8)). It is the new
  MULTI-CORE PROCESSING row of PC GRAPHICS (PROCESADOR MULTINÚCLEO in Spanish; also in DEFAULT VALUES), `multinucleo`
  in `config\settings.ini` (1 on, 0 off; the environment variable `PS2X_VIF1_ASINC` wins over it and locks the row)
  and a setting in RecompLauncher. Turning it off applies from the next race frame; turning it on after starting the
  game with it off needs a restart (the row says ON RESTART).
- Multi-core processing only runs while you drive (races, practice, qualifying and Time Trial); the menus, the pause
  and the replays work as before.

## [1.2.1] - 2026-12-09

### Fixed

- The buttons changed in PC CONTROLS now apply while you drive in the sessions with a single car on track (Time
  Trial and the career test drive). Before, they did not count there while driving, and in their garage and menus the
  button set to accelerate also accepted like Cross; now those menus keep the game's own buttons, as in the other
  modes ([#9](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/9)).

## [1.2.0] - 2026-12-06

### Added

- **PC CONTROLS**, a fourth page in PC OPTIONS (profile options and pause menu), to change the button of the six
  driving actions: accelerate, brake, gear up, gear down, look back and change view. Press X on an action and then
  the new button (START cancels), or go through the buttons with left and right; if another action had that button,
  it moves to its own or to a free one. The triggers keep their pressure, so accelerating on R2 (RT on an Xbox
  controller) is progressive. The new buttons only count while you drive: the menus, the pause and the replays work
  as always. They apply with the game's own controller configuration A or B (its controller options); with the
  others the game's buttons stay. The defaults are F1 05's: Cross accelerates, Square brakes, R1 and L1 shift up and
  down, R2 looks back and Triangle changes the view ([#6](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/6)).
- **Dead zone** of the sticks on the same page: AUTOMATIC (the `zona_muerta` of `config\controls.ini`, as before) or
  0 to 30 % in steps of 5 %. It changes as soon as you pick it, also from the pause menu; the wheel and pedals keep
  theirs ([#4](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/4)).
- ACCEPT saves the page to `config\settings.ini` (`boton_acelerar`, `boton_frenar`, `boton_subir_marcha`,
  `boton_bajar_marcha`, `boton_mirar_atras`, `boton_camara` and `zona_muerta`; also the environment variables
  `PS2X_BOTON_...` and `PS2X_ZONA_MUERTA`) and Triangle leaves it without saving. DEFAULT VALUES is only on the main
  menu's page, not in the pause.

### Fixed

- Black screen when loading a race after changing some profile options: the game called a small function the
  recompilation had no entry for (0x206AE0, an input response curve) and stopped drawing. That one and ten
  more of the same kind (leaf functions whose address the game builds in code) now have their entry; the analysis
  script `analisis/entradas_datos.py --comprobar` finds them. Reported on Discord.

## [1.1.0] - 2026-11-28

### Added

- **PC OPTIONS** inside the game's own menus, right below DISPLAY SETTINGS in the profile options and in the pause
  menu's options, with the game's look and screen transitions. Three pages: PC GRAPHICS (scaling filter,
  supersampling, double resolution, V-Sync, FPS counter, screen mode), PC DISPLAY (picture shape, window size,
  graphics renderer) and PC SETTINGS (volume, audio latency, mono, vibration strength). Each page has DEFAULT VALUES;
  X saves to `config\settings.ini` and Triangle undoes. They never change your memory card profile.
- **FPS counter** on the PC GRAPHICS page (off by default): the game's frames per second at the top right, drawn in
  F1 05's own menu font, read from your disc as the game loads it. Before, `mostrar_fps` in `config\settings.ini`
  drew nothing in F1 05.
- **Field of view** on the PC SETTINGS page: the race cameras (cockpit, nose and TV pod) from NORMAL, the game's own,
  to 30 % wider in steps of 5 %, so you see more to the sides. It changes as soon as you pick it, also from the
  pause menu, and is saved as `fov` in `config\settings.ini`. Menus, the HUD and the TV cameras stay as they were.

### Fixed

- The game's own widescreen option now fills a 16:9 window instead of leaving the picture squeezed in 4:3. With
  the option off the picture stays 4:3 as before
  ([#3](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/3)).

## [1.0.2] - 2026-11-25

### Fixed

- Changing the head in the player creation screen no longer freezes the game
  ([#1](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/1)).

## [1.0.1] - 2026-11-22

### Changed

- The installer's Start menu and desktop shortcuts, and its entry in Settings > Apps, are now called "F1 05"
  instead of "F1 05 PC". Updating from 1.0.0 removes the old "F1 05 PC" shortcuts. The install folder stays the same.

## [1.0.0] - 2026-11-22

The first public release. It contains no game data: on the first start you choose your own copy
of Formula One 05 (PS2, European PAL version, SCES-53033) as an `.iso` file.

### Added

- The original PS2 game, as it is on the console, running natively on Windows: a static recompilation of the
  game's code (PS2Recomp), not an emulator. No PC extras: no new options in the game's menus, no photo mode, no
  online play.
- First-run setup from your own disc: the installer, or the game the first time it opens, finds or asks for your
  `.iso`, checks it is Formula One 05 PAL (SCES-53033, the Redump "Europe, Australia (v1.02)" dump) and copies its
  files to `data\` (about 3.5 GB) with a progress bar that can be cancelled. The ISO is only read, never changed.
  `F1-05.exe --extraer-iso "path\game.iso"` and `--comprobar-iso` do the same from the command line, with exit
  codes.
- GPU rendering by default (paraLLEl-GS on Vulkan, `gs = gpu`), with the software renderer (`gs = cpu`) as a
  fallback when Vulkan or `pgs_puente.dll` is missing. The graphics already prepared for your card are kept in
  `cache\`, so there is less stutter the next time.
- PC settings in `config\settings.ini` (and on the game's page in RecompLauncher): window, borderless or full
  screen, window size, aspect ratio (4:3, 16:9, console pixels), scaling filter (nearest, bilinear, sharp pixels,
  AMD FSR 1, CRT), supersampling and double resolution, V-Sync, FPS counter, volume, audio latency and mono, and
  vibration strength. F11 switches between window and full screen, F10 changes the aspect ratio.
- Controller, keyboard and steering wheel support, with vibration; buttons and keys are set in
  `config\controls.ini`.
- Memory cards in `saves\mc0` and `saves\mc1`.
- Crash reports: when the game fails it closes with an exit code other than 0 and writes what happened to
  `logs\F1-05.log` (the previous session stays in `F1-05.anterior.log`), so RecompLauncher can show the error and
  offer to send the report with the log attached. A watchdog also logs where the game was stuck if it freezes.
- Portable `.zip` (everything is saved inside its folder) and a Windows installer (saves and options in
  `Documents\My Games\F1-05`, log and cache in `%LOCALAPPDATA%\F1-05`), with `recomplauncher.json` for
  RecompLauncher.

### Known issues

- With 20 cars at the start and in the pit lane the frame rate can dip briefly below 50; the first race after
  installing also compiles the graphics for your card once (the cache in `cache\` avoids it next time).
- With the software renderer (`gs = cpu`) the pause menu sometimes does not appear: the picture stays on the last
  frame of the race. It does not happen with the GPU renderer, the default.
