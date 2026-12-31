# Changelog

All notable changes for players are listed here, newest first. Each GitHub release copies its section.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses
[Semantic Versioning](https://semver.org/).

## [Unreleased]

## [1.4.0] - 2026-12-31

### Fixed

- **Frame rate drops in races, introduced in 1.3.0**: with MULTI-CORE PROCESSING on, as it is by default, the game
  could sleep until the next screen refresh although it already had work to do, and that picture came out late. It
  showed most at the start and on the main straight. In automated races on the test PC, at PS2 resolution, late
  pictures went from 16-44 per minute to fewer than 1, with the same drawing work per picture.

### Added

- **QUIT GAME** (SALIR DEL JUEGO in Spanish), the last entry of the main menu, closes the game after the game's own
  confirmation: "Do you want to quit the game?" X (YES) quits the same way as closing the window, Triangle (NO)
  goes back to the menu ([#9](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/9)).
- **Audio system choice and fallback**, for Linux with Proton or Wine: the game tries WASAPI, then DirectSound, then
  WinMM, and keeps the first one that plays, so a system that fails to open or stays silent no longer leaves the game
  mute. `audio_backend = auto | wasapi | directsound | winmm` in `config\settings.ini` (environment variable
  `PS2X_AUDIO_BACKEND`; also the Audio system setting in RecompLauncher) tries that one first and keeps the others as
  a fallback; it applies the next time the game starts. `F1-05.log` now has `[audio]` lines saying which system
  opened, on which device and format, and whether the sound is playing. No sound on Linux? Try `directsound` or
  `winmm` and send `F1-05.log`.
- **PC SOUND** (SONIDO PC in Spanish), a new page of OPTIONS > PC OPTIONS, both in the main menu and in the pause:
  AUDIO LATENCY, SOUND OUTPUT, AUDIO SYSTEM and LOG FILE (F1-05.LOG), with DEFAULT VALUES. The audio system and the
  log are read when the game starts, so their other values say ON RESTART and apply the next time the game starts.
- **PROCESS PRIORITY** (PRIORIDAD DEL PROCESO in Spanish), the last row of PC OPTIONS > PC SETTINGS: the game's
  Windows priority, as Task Manager's "Set priority", NORMAL (the default), ABOVE NORMAL or HIGH, applied at once
  ([#8](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/8)). A higher priority gives the game CPU time first
  when other programs ask for it; HIGH can take CPU time from other programs. `prioridad = normal | por_encima | alta`
  in `config\settings.ini` (environment variable `PS2X_PRIORIDAD`; also the Process priority setting in
  RecompLauncher). At start, NORMAL leaves the priority the game was opened with (for example `start /high` or a
  priority tool). Each change writes a `[prioridad]` line to `F1-05.log` with the class asked for and the one
  Windows reports.
- **Verified disc copy**: every file copied from the disc is written to disk, read back and checked against its CRC32
  (for the supported SCES-53033 v1.02 dump, against the known value of each of its 119 files); a file that comes out
  wrong is copied again, up to 3 times, and if it still fails the copy stops with the file named and exit code 3.
  This guards against files that come out empty or damaged, as seen on Linux with Proton.
- `F1-05.exe --reparar-iso "path\game.iso"` checks every file of the `data\` folder copied from that disc and copies
  again only the damaged ones, without copying the whole 3.5 GB (exit code 0 done, 3 a file still does not copy
  right, 5 no `data\` folder of that disc). `--extraer-iso` on a `data\` folder that already has that disc now checks
  and repairs it too. The `[arranque]` lines of `F1-05.log` list the files repaired.
- **RESOLUTION PS2 / 2X / 4X** (RESOLUCIÓN in Spanish) replaces DOUBLE RESOLUTION on PC OPTIONS > PC GRAPHICS
  (`alta_resolucion = 0 | 1 | 2` in `config\settings.ini`, environment variable `PS2X_GS_ALTA_RES`; also the
  Resolution setting in RecompLauncher). 2X is the old double resolution (supersampling X4 or more). Both need
  SUPERSAMPLING at X4 or more first (it is X2 by default, and the row stays on PS2 until you raise it). 4X draws the
  picture at four times the PS2's width and height and raises SUPERSAMPLING to X16 when chosen; lowering supersampling
  lowers the resolution again (under X16 to 2X, under X4 to PS2). 4X costs more: it copies a bigger picture every
  frame (2048 pixels wide instead of 1024). It is meant for desktop graphics cards: on a ROG Ally X (Radeon 890M)
  supersampling X16 alone, still at PS2 resolution, drops a race to 4-13 fps, so 4X does not fit handheld PCs; if the
  game slows down, go back to 2X or PS2. It needs the graphics-card renderer (`gs = gpu`, the default) and comes from a small patch of
  paraLLEl-GS included with its source in `licenses\`.
- **A more detailed log** (`logs\F1-05.log`), to find out what happened when something goes wrong or the game slows
  down: the time since the start (`t=`) on the lines written every 10 seconds (graphics, sound, IOP, VU1), the
  Windows power mode and its changes (also mains or battery and the battery level), when the game window loses or
  gets back the focus, and the screen, the graphics card with its driver version and the Vulkan driver. The last 5
  sessions are kept (`F1-05.log`, `F1-05.anterior.log`, `F1-05.anterior-2.log` to `-4.log`).
- Besides writing `F1-05.log`, the game now prints a short summary to its console output: the `[version]`,
  `[sistema]`, `[pantalla]`, `[gpu]` and `[opciones]` lines at start, the `[salida]` lines when it closes (the reason
  and the exit code) and the first line of a crash. Some RecompLauncher crash reports attach that output instead of
  the log, and before they only had the log's path. `F1-05.log` itself does not change.

### Changed

- AUDIO LATENCY and SOUND OUTPUT (mono) moved from PC SETTINGS to the new PC SOUND page; PC SETTINGS keeps the
  volume, the vibration and the field of view, and adds the process priority.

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
