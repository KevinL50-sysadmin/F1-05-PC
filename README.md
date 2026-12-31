<p align="center"><img src="docs/img/cabecera-readme.png" alt="F1 05 PC: a Renault and a Ferrari racing at Silverstone; the last V10 season, native on Windows" width="100%"></p>

<p align="center">
  <a href="https://recomplauncher.com/game/f1-05-pc"><img src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" alt="Get it on RecompLauncher" height="48"></a>
  <a href="https://recompstore.com/dev/kevinl50-sysadmin"><img src="https://recompstore.com/assets/press/verified-dark.svg" alt="Verified developer on RecompStore" height="48"></a>
  <a href="https://discord.gg/sSFHTNQsmv"><img src="https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white&style=for-the-badge" alt="Join the Formula One 2005/2006 PC Discord" height="48"></a>
</p>

<p align="center"><b>Discord:</b> <a href="https://discord.gg/sSFHTNQsmv">https://discord.gg/sSFHTNQsmv</a></p>

# F1 05 PC: a native Windows port of Formula One 05 (PS2) by static recompilation

> **Fan project. Not affiliated with, endorsed by or connected to Sony Interactive Entertainment, SCE Studio Liverpool, Formula One Group, the FIA or any other rights holder.**
> No game data is distributed: you need your own copy of the game. [Español más abajo](#español).

**F1 05 PC** turns the European PlayStation 2 release of *Formula One 05* (PAL, SCES-53033) into a native Windows
program. This is not an emulator running the disc: the game's MIPS code is translated ahead of time into C++ with
[PS2Recomp](https://github.com/ran-j/PS2Recomp) and compiled into a normal `.exe`, together with a runtime that stands
in for the PS2 hardware (EE, IOP, VU1, SPU2) and draws the GS graphics on your graphics card through
[paraLLEl-GS](https://github.com/Arntzen-Software/parallel-gs) (Vulkan).

The goal is **the original PS2 game, as it is on the console**: the last season of V10 engines, with the full game
and its modes. What the port adds is what a PC needs: a window or full screen, rendering on your graphics card,
controllers, keyboard and wheel, and PC settings, both inside the game's own menus (**PC OPTIONS**) and in a file (or on
the game's page in RecompLauncher). There is no photo mode and no online play.

## Highlights

- **Native PC executable** built by static recompilation, running at **50 fps like the PAL original**.
- **GPU rendering** (paraLLEl-GS over Vulkan, `gs = gpu`, the default) with supersampling and a RESOLUTION of PS2, 2X
  or 4X, and a software renderer (`gs = cpu`) as a fallback when Vulkan or `pgs_puente.dll` is missing. Graphics already prepared
  for your card are kept in `cache\`, so there is less stutter the next time.
- **Display**: window, borderless or full screen, window size, aspect ratio (4:3, 16:9, console pixels), scaling
  filter (nearest, bilinear, sharp pixels, AMD FSR 1, CRT), V-Sync and an FPS counter.
- **Controls**: controller, keyboard and steering wheel, with vibration; the driving buttons and the stick dead zone
  can be changed in the game's menu.
- **Memory cards** in `saves\mc0` and `saves\mc1`.
- **Easy setup**: the installer, the game or RecompLauncher checks your own ISO and copies the game data once.
- **Crash reports** with the log attached (see [Reporting a problem](#reporting-a-problem)).

## Screenshots

| | |
|---|---|
| ![A Renault and a Ferrari side by side through a corner at Silverstone, TV camera, more cars ahead](docs/img/tv-renault-ferrari-silverstone.jpg) | ![A Ferrari through a corner at Silverstone, TV camera](docs/img/tv-ferrari-silverstone.jpg) |
| *Wheel to wheel at Silverstone, TV camera* | *Ferrari through a corner, Silverstone* |
| ![Onboard at the start at Silverstone, last on the grid, the start lights on](docs/img/onboard-start-lights.jpg) | ![A Ferrari and a McLaren past the Silverstone grandstand, TV camera](docs/img/tv-ferrari-mclaren-silverstone.jpg) |
| *Onboard, start lights at Silverstone* | *Past the grandstand, Silverstone* |
| ![The SET UP GRID screen before the start, with the starting order](docs/img/grid-silverstone.jpg) | ![The game's MAIN MENU](docs/img/main-menu.jpg) |
| *SET UP GRID before the start* | *The game's main menu* |

Screenshots are in-game captures from the game's own data; the trademarks and logos visible in them belong to their
owners.

## Requirements

- Windows 10 or 11, 64-bit.
- A graphics card with Vulkan for the normal (GPU) mode; without it the game draws in software mode (much slower).
- **Your own copy of Formula One 05 for PS2, European PAL version (SCES-53033)**: the Redump "Europe, Australia
  (v1.02)" dump, as an `.iso` file made from your own disc. Other regions and versions are not supported.
- About 3.6 GB of free space for the game data copied from your ISO.
- CPU: the game's speed depends mostly on the speed of one processor core. When the CPU cannot keep up, the game does
  not skip frames: it runs in slow motion. AVX2 is not required, but older CPUs (such
  as Intel Ivy Bridge, 2012) may drop below 50 fps in races.

### Performance tips

- Keep the graphics renderer on **GPU** (`gs = gpu`, the default); the CPU (software) mode is much slower.
- **Supersampling** and **RESOLUTION** (PS2, 2X or 4X) only load the graphics card: raise them if it has room, lower
  them if it is very busy. On a slow CPU they do not help. 4X raises supersampling to X16 and costs more (it copies a
  bigger picture every frame); it is for desktop graphics cards: on a ROG Ally X, X16 alone drops a race to 4-13 fps.
- Keep **MULTI-CORE PROCESSING** on (PC GRAPHICS, `multinucleo = 1`, the default): in a race the VU1 and drawing work
  runs on a second thread while the rest of the game prepares the next frame, which helps slow CPUs and CPUs with few
  cores. The picture and the game are the same either way.
- **PROCESS PRIORITY** (PC SETTINGS, `prioridad = normal | por_encima | alta`, normal by default) is the game's
  Windows priority, as in Task Manager, applied at once: ABOVE NORMAL or HIGH give the game CPU time first when other
  programs ask for it. HIGH can take CPU time from other programs.
- Use Windows' *High performance* power plan, and close programs you don't need while you play.

## Installation

1. Download either the **installer** (`.exe`) or the **portable** `.zip` from
   [the latest release](https://github.com/KevinL50-sysadmin/F1-05-PC/releases/latest). What changed in each version
   is in [CHANGELOG.md](CHANGELOG.md).
   - Installer (`F1-05-PC-vX.Y.Z-setup.exe`): creates "F1 05" shortcuts in the Start menu and on the desktop;
     uninstall from Settings > Apps (it asks whether to also delete your saves and options). One installer page lets
     you choose your ISO (already filled in if one is found in your Downloads or on your Desktop) and copies the game
     data during the installation; leave it blank to do it on the first run instead.
   - Portable (`F1-05-PC-vX.Y.Z-portable.zip`): unzip the folder anywhere and open `F1-05.exe`. Everything is saved
     inside that folder, so you can move it or carry it on a USB stick.
   - [RecompLauncher](https://recomplauncher.com/game/f1-05-pc): add F1 05 PC and choose your ISO once. The launcher
     checks it against the known good dump, copies the game data and then starts the game with **Play**. The display
     and graphics settings also appear on the game's page in the launcher.
2. **First run**: if the game data is not there yet, the game asks once for your Formula One 05 ISO. It offers an ISO
   found in your Downloads folder, on your Desktop or next to the `.exe` (or lets you browse for one; the
   `SYSTEM.CNF` of an already extracted disc folder also works), checks that it is the PAL version (SCES-53033),
   copies the game files to `data\` with a progress bar that can be cancelled, and starts. The ISO is only read,
   never changed. After that you just play.
3. Windows may show "Windows protected your PC" (SmartScreen) because the `.exe` is not signed: click **More info**
   and then **Run anyway**.

If the copy is interrupted or cancelled, nothing is left half done and the game asks again. Every file is read back
after copying and checked against its CRC32; a file that comes out wrong is copied again. From the command line,
`F1-05.exe --extraer-iso "path\game.iso"` copies the disc without opening the game, `F1-05.exe --comprobar-iso
"path\game.iso"` only checks it and `F1-05.exe --reparar-iso "path\game.iso"` checks the `data\` folder already
copied from that disc and copies again only its damaged files (exit codes: 0 done, already there or repaired, 1 wrong
usage, 2 not Formula One 05 PAL, 3 read, write or space error, or a file that still does not copy right, 4 cancelled,
5 no `data\` folder of that disc to repair).

Dump your own disc: the project will never tell you where to download a game image, and does not ship one.

## Controls and settings

- Controller, keyboard or wheel. Buttons and keys are set in `config\controls.ini`, which is explained inside; the
  button of each driving action can also be changed in the game (PC CONTROLS, below).
- **F11** switches between window and full screen, **F10** changes the aspect ratio (4:3, 16:9, console pixels).
- To quit, choose QUIT GAME, the last entry of the main menu (X confirms, Triangle goes back), or close the window
  (X or Alt+F4).
- **PC OPTIONS** sits right below DISPLAY SETTINGS in the game's options menu (edit profile options) and in the pause
  menu's options. It has five pages, built with the game's own menus: PC GRAPHICS (scaling filter, supersampling,
  resolution, V-Sync, FPS counter, screen mode, multi-core processing), PC DISPLAY (picture shape, window size,
  graphics renderer), PC SETTINGS (volume, vibration strength, field of view, process priority), PC CONTROLS and PC SOUND (audio
  latency, mono, audio system, log file).
  Each page has a
  DEFAULT VALUES row (on PC CONTROLS only from the main menu, not in the pause); X confirms and saves to
  `config\settings.ini`, Triangle undoes the changes. These settings never touch your memory card profile.
- **PC CONTROLS** changes the button of the six driving actions (accelerate, brake, gear up, gear down, look back,
  change view): press X on an action and then the new button (START cancels), or go through the buttons with left
  and right; if another action had it, that one moves to its own button or to a free one. The triggers keep their
  pressure, so accelerating on R2 (RT on an Xbox controller) is progressive. The new buttons only count while you
  drive (menus, pause and replays are unchanged) and only with the game's own controller configuration A or B. The
  defaults are F1 05's: Cross accelerates, Square brakes, R1/L1 shift up/down, R2 looks back, Triangle changes the
  view. The same page has the sticks' DEAD ZONE: AUTOMATIC (the `zona_muerta` of `config\controls.ini`) or 0 to 30 %
  in steps of 5 %, applied at once. ACCEPT saves the page (`boton_acelerar`, `boton_frenar`, `boton_subir_marcha`,
  `boton_bajar_marcha`, `boton_mirar_atras`, `boton_camara`, `zona_muerta` in `config\settings.ini`).
- The PC settings (window mode and size, aspect ratio, scaling filter, supersampling, resolution, V-Sync, FPS
  counter in the game's own font, volume, audio latency and mono, vibration strength, field of view of the race
  cameras, graphics renderer, multi-core processing, process priority, driving buttons, stick dead zone) are in
  `config\settings.ini`, each one explained inside (in Spanish). Delete the file to go back to the defaults. With
  RecompLauncher you can change them on the game's page.
- **Audio:** the game tries the Windows audio systems in turn, WASAPI, then DirectSound, then WinMM, and keeps the
  first one that plays (one that opens but stays silent for 1.5 s is skipped). `audio_backend = auto | wasapi |
  directsound | winmm` in `config\settings.ini` (or the Audio system setting in RecompLauncher) tries that one first
  and keeps the others as a fallback; it applies the next time the game starts. The `[audio]` lines of `F1-05.log` say
  which system opened, on which device, and whether the sound is playing. **No sound on Linux (Proton/Wine)?** Try
  `audio_backend = directsound` or `winmm`, and if it still fails, send `F1-05.log`. The audio system and the
  `F1-05.log` file can also be chosen in the game, on PC OPTIONS > PC SOUND; the values not in use say ON RESTART and
  apply the next time the game starts.

## Where everything is

| What | Portable | Installed |
|---|---|---|
| Game data copied from your ISO | `data\` | `data\` next to the `.exe` (`%LOCALAPPDATA%\F1-05\data` if the game folder cannot be written) |
| Settings (`settings.ini`, `controls.ini`) | `config\` | `Documents\My Games\F1-05\config` |
| Memory cards (your saves) | `saves\mc0`, `saves\mc1` | `Documents\My Games\F1-05\saves` |
| Log | `logs\F1-05.log` | `%LOCALAPPDATA%\F1-05\logs\F1-05.log` |
| Graphics cache (can be deleted) | `cache\` | `%LOCALAPPDATA%\F1-05\cache` |

The portable version is portable because of the `portable.txt` file next to the `.exe`. Copy `saves\` to back up your
saves.

## Known limitations

- On slower PCs, with 20 cars at the start and in the pit lane the frame rate can dip briefly below 50; the first race
  after installing also compiles the graphics for your card once (the cache avoids it next time).
- Pausing on the starting grid, with all the cars in view, the pause menu runs at 25 fps. The race is not affected.
- With the software renderer (`gs = cpu`) the pause menu sometimes does not appear: the picture stays on the last
  frame of the race. It does not happen with the GPU renderer, the default.
- One player got a black screen when entering a race
  ([#2](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/2)); creating a new save fixed it. If it happens to you, keep
  a copy of `saves\mc0` and send it to us.
- No 60 fps mode (the game runs at the PAL 50 fps). Internal resolution is the PS2's, or 2 or 4 times it (RESOLUTION
  2X or 4X); larger windows are upscaled.
- The executable is not code-signed, so SmartScreen warns on first run.

## FAQ

**Why do I need my own ISO?**
The game's code, graphics, sounds and music belong to their rights holders. This project only distributes its own
work: the recompilation tooling and runtime changes. The executable needs the original game data to run, and the only
legal way to get it is from a disc you own.

**Is it legal?**
The project ships no game data, no ISO and no BIOS, and is not a commercial product. Making a personal backup of a
game you own is treated differently from country to country, so check your local law. If you are a rights holder and
have a concern, please open an issue at https://github.com/KevinL50-sysadmin/F1-05-PC/issues.

**Will it get more PC options, a photo mode or online play?**
The PC OPTIONS in the game's menus will grow over time: the field of view and the driving buttons are there, and
more options that change the game (HUD, car detail, draw distance) are planned. A photo
mode and online play are not planned for now.

**Is this an emulator?**
No. An emulator interprets the PS2 program while it runs; here the game's code was translated to C++ and compiled
for x86-64 ahead of time. Parts of the hardware (graphics synthesiser, sound, I/O processor) are still reproduced by
the runtime, so you can think of it as a native game with a small PS2 "operating layer".

**Which version of the game works?**
Only the European PAL release, SCES-53033 (Redump "Europe, Australia (v1.02)"). Other regions and versions use a
different executable and are not supported.

## Reporting a problem

- **Questions or a quick chat:** the Formula One 2005/2006 PC Discord, the community of F1 05 PC and F1 06 PC:
  https://discord.gg/sSFHTNQsmv (bugs that need a fix are still best as a GitHub issue).
- **With [RecompLauncher](https://recomplauncher.com/game/f1-05-pc):** if the game closes because of a failure (it
  then exits with a code other than 0), the launcher offers to send the report with `F1-05.log` already attached.
- **Otherwise:** open an issue at https://github.com/KevinL50-sysadmin/F1-05-PC/issues (you need a free GitHub
  account), say what you were doing and attach `F1-05.log`.

Where the log is:

- Installed: `%LOCALAPPDATA%\F1-05\logs\F1-05.log` (paste that path into the File Explorer address bar).
- Portable: `logs\F1-05.log` inside the game folder.

Each start begins a new log and the last 5 sessions are kept: the previous one is `F1-05.anterior.log` (then
`F1-05.anterior-2.log` to `-4.log`), so attach that one if you opened the game again after the problem. If the game
freezes, wait about 10 seconds before closing it: the log then records where it got stuck (that wait is `vigilante`
in `config\settings.ini`). The log holds the game version, your Windows, CPU, RAM, screen, graphics card and its
driver, Windows power mode and game settings, plus folder paths that can include your Windows user name; nothing else
from your PC.

## Support the project

If you'd like to support the work, there is a Ko-fi: **https://ko-fi.com/kevinl50**. Donations fund the time spent on
the port and the tools behind it. They never buy builds, features or game content: everything stays free for
everyone.

Bug reports are just as valuable: see [Reporting a problem](#reporting-a-problem).

Follow progress and news on X: **https://x.com/KevinLA50**.

## Legal notice

*Formula One 05* is © its respective owners. "Formula One", "Formula 1", "F1", "PlayStation", "PS2" and related marks
are trademarks of their respective owners and are used here only to describe what the project is compatible with.
This is an independent, non-commercial fan project. It is not affiliated with, endorsed by or sponsored by Sony
Interactive Entertainment, SCE Studio Liverpool, Formula One Group, the FIA or any other rights holder. No game
assets, ISO images or BIOS files are distributed; no official logo is used as project branding.

## Credits and third-party software

- **[PS2Recomp](https://github.com/ran-j/PS2Recomp)**: the PlayStation 2 static recompiler and runtime this port is
  built on (GPL-3.0). This project's changes to it are kept as patches in `parches/`.
- **[paraLLEl-GS](https://github.com/Arntzen-Software/parallel-gs)**: GS rendering on the GPU with Vulkan (LGPL-3.0
  or later), with **[Granite](https://github.com/Themaister/Granite)** (MIT), **volk** (MIT) and **Vulkan-Headers**
  (Apache-2.0 or MIT). Their source and licenses ship in the package's `licenses\` folder.
- **[raylib](https://github.com/raysan5/raylib)** (zlib) and **[Dear ImGui](https://github.com/ocornut/imgui)** (MIT),
  pulled in by PS2Recomp's runtime; other PS2Recomp build dependencies: fmt, ELFIO, toml11, libdwarf, rabbitizer,
  nlohmann/json (each under its own license).
- **AMD FidelityFX Super Resolution 1** (EASU and RCAS, MIT), adapted to GLSL for the FSR scaling filter.
- **FFmpeg** DLLs for the game's videos (LGPL).
- Built on the work done for [F1 06 PC](https://github.com/KevinL50-sysadmin/F1-06-PC).
- Thanks to SCE Studio Liverpool for the original game, and to the PS2 preservation and recompilation communities.

Project license: [GNU GPL-3.0](LICENSE), the same as PS2Recomp, which the runtime derives from. The license covers the
port's own code only; Formula One 05 and its data belong to their owners and are never included.

## Building from source (developers)

Source: https://github.com/KevinL50-sysadmin/F1-05-PC. The repository holds only the project's own work: `src/`
(game-specific overrides), `parches/` (patches over PS2Recomp), `gpu/pgs_puente/` (the paraLLEl-GS bridge DLL),
`config/recomp.toml`, `scripts/` (build, packaging and analysis tools; comments in Spanish) and the root `.cmd` build
scripts. It never contains game data, the game's executable or the C++ code generated from it.

Outline (Windows, from the project root):

1. Clone [PS2Recomp](https://github.com/ran-j/PS2Recomp) into `third_party\PS2Recomp`, check out the base commit
   `2c5fbb9389e11dd95693385969490c9e8e6f57b4` and apply `parches\*.patch` on top of it in numeric order (for example
   `git apply --whitespace=nowarn` for each one, from `0001` up).
2. Put portable MSVC, Windows SDK, CMake and Ninja in `tools\` (`entorno.cmd` sets up a console with them).
3. `compilar-ps2recomp.cmd` builds PS2Recomp in `build\ps2recomp`.
4. Extract your own disc into `juego\` (`scripts\iso_ps2.py`), then `recompilar.cmd` translates `juego\SCES_530.33` to
   C++ and builds the executable (`compilar-runner.cmd` rebuilds it after changes in `src\`).
5. `scripts\obtener-parallel-gs.ps1` fetches paraLLEl-GS at the pinned commit and builds `pgs_puente.dll`.
6. `ejecutar.cmd` runs the development build; `scripts\empaquetar.ps1` makes the portable package and the installer.

---

## Español

> **Proyecto de fans. Sin relación con Sony Interactive Entertainment, SCE Studio Liverpool, Formula One Group, la FIA ni ningún otro titular de derechos, ni respaldado por ellos.**
> No se distribuye nada del juego: necesitas tu propia copia.

**F1 05 PC** convierte la edición europea de PlayStation 2 de *Formula One 05* (PAL, SCES-53033) en un programa nativo
de Windows. No es un emulador que lee el disco: el código MIPS del juego se traduce de antemano a C++ con PS2Recomp y
se compila en un `.exe` normal, con un runtime que hace de hardware de la PS2 y dibuja los gráficos en tu tarjeta
gráfica con paraLLEl-GS (Vulkan). El objetivo es **el juego original de PS2, tal como es en la consola**. Añade
lo que necesita un PC: ventana o pantalla completa, dibujo por GPU, mando, teclado y volante, y opciones de PC dentro de
los menús del propio juego (**OPCIONES PC**) y en un archivo (o en la ficha de RecompLauncher). No tiene modo foto ni
juego en red.

**Funciones:** 50 fps como el original PAL; dibujo por GPU (paraLLEl-GS, Vulkan) con supersampling y
RESOLUCIÓN PS2, 2X o 4X, o por CPU de respaldo; ventana, sin bordes o pantalla completa; aspecto 4:3, 16:9 o píxeles de la consola;
filtros de escalado (más cercano, bilineal, píxeles nítidos, AMD FSR 1, CRT); sincronización vertical y contador de
FPS; mando, teclado y volante, con vibración, y botones de conducción y zona muerta del stick elegibles en el menú;
memory cards en `saves\`; informes de fallo con el log adjunto.

**Requisitos:** Windows 10/11 de 64 bits, tarjeta gráfica con Vulkan (sin ella, modo Software, mucho más lento), unos
3,6 GB libres y **tu propia copia de Formula One 05 PAL (SCES-53033)**, el volcado Redump "Europe, Australia (v1.02)",
en una `.iso` hecha de tu disco. Lo que más cuenta es la velocidad de un núcleo de la CPU: si no llega, el juego va a
cámara lenta (no se salta fotogramas). No hace falta AVX2, pero las CPU antiguas (como Intel Ivy Bridge, de
2012) pueden bajar de 50 fps en carrera.

**Rendimiento:** deja el dibujo en GPU (el de serie). El supersampling y la RESOLUCIÓN (PS2, 2X o 4X) solo cargan la
tarjeta gráfica: con una CPU justa no ayudan. 4X sube el supersampling a X16 y cuesta más (copia una imagen mayor cada
fotograma); es para gráficas de sobremesa: en una ROG Ally X, X16 por sí solo deja la carrera en 4-13 fps. Deja encendido el PROCESADOR MULTINÚCLEO (GRÁFICOS PC, `multinucleo = 1`, el
de serie): en carrera el trabajo de la VU1 y del dibujo va en otro hilo mientras el resto del juego prepara la imagen
siguiente, lo que ayuda a las CPU lentas o de pocos núcleos; la imagen y el juego no cambian. La PRIORIDAD DEL PROCESO
(AJUSTES PC, `prioridad = normal | por_encima | alta`, normal de serie) es la prioridad de Windows del juego, como en el
Administrador de tareas, y se aplica al momento: MEDIA-ALTA o ALTA dan antes tiempo de CPU al juego cuando
otros programas lo piden; ALTA puede quitar tiempo de CPU a otros programas. Usa el plan de energía
Alto rendimiento y cierra lo que no necesites.

**Instalación:** descarga el instalador o el `.zip` portable de
[la última versión](https://github.com/KevinL50-sysadmin/F1-05-PC/releases/latest). El instalador crea los accesos
"F1 05" y puede copiar los datos de tu ISO durante la instalación. Si no, la primera vez el juego te pide la ISO una
sola vez (te ofrece la que encuentre en Descargas, en el Escritorio o junto al `.exe`, o la buscas tú), comprueba que
es la PAL (SCES-53033), copia los datos a `data\` con una barra de progreso que se puede cancelar y arranca; después,
a jugar. La ISO solo se lee. Con [RecompLauncher](https://recomplauncher.com/game/f1-05-pc) eliges la ISO una vez: la
comprueba, copia los datos y luego basta con **Jugar**; las opciones gráficas y de pantalla también salen en la ficha
del juego en el lanzador. Si Windows avisa con SmartScreen ("Windows protegió su PC"), pulsa "Más información" y
"Ejecutar de todas formas". Vuelca tu propio disco: el proyecto no dice dónde descargar imágenes de juegos ni las
distribuye.

**Controles y opciones:** mando, teclado o volante, con vibración; botones y teclas en `config\controls.ini`. F11
pantalla completa o ventana, F10 aspecto (4:3, 16:9, píxeles de la consola). Para salir, SALIR DEL JUEGO (la última entrada del menú principal; ✕ confirma, △ vuelve) o cierra la ventana. Las
opciones de PC (ventana, tamaño, aspecto, filtro de escalado, supersampling, resolución, sincronización
vertical, contador de FPS con la letra del juego, volumen, latencia y mono del sonido, vibración, campo de visión de
las cámaras de la carrera, dibujo por GPU o CPU, procesador multinúcleo, prioridad del proceso, botones de conducción y zona muerta) están en
`config\settings.ini`, explicadas dentro; bórralo para volver a las de serie. Con RecompLauncher se cambian en la
ficha del juego. Dentro del juego, **OPCIONES PC** está justo debajo de OPCIONES DE PANTALLA, en el menú de
opciones del perfil y en el de la pausa, con cinco páginas (GRÁFICOS PC, con el contador de FPS y el procesador
multinúcleo; PANTALLA PC; AJUSTES PC, con el volumen, la vibración, el campo de visión y la prioridad del proceso; CONTROLES PC, y SONIDO PC,
con la latencia, el mono, el sistema de audio y el registro); ✕ confirma y guarda, △ deshace. En **CONTROLES PC** se
cambia el botón de las seis acciones de conducción (acelerar, frenar, subir marcha, bajar marcha, mirar atrás y
cambiar vista): ✕ en una acción y luego el botón nuevo (START cancela), o con izquierda y derecha; si otra acción
lo tenía, pasa al suyo o a uno libre. Los gatillos conservan la presión (acelerar con R2, o RT en un mando de Xbox,
es progresivo). Solo cuentan al conducir (los menús, la pausa y las repeticiones no
cambian) y con la configuración A o B del mando del juego. Los de serie son los de F1 05: ✕ acelera, □ frena, R1/L1
suben y bajan marcha, R2 mira atrás y △ cambia la vista. La misma página tiene la ZONA MUERTA de los sticks:
AUTOMÁTICA (la `zona_muerta` de `config\controls.ini`) o de 0 a 30 % de 5 en 5, al momento. ACEPTAR la guarda en
`config\settings.ini` (`boton_acelerar`, `boton_frenar`, `boton_subir_marcha`, `boton_bajar_marcha`,
`boton_mirar_atras`, `boton_camara`, `zona_muerta`); VALORES POR DEFECTO solo está en la del menú principal.

**Sonido:** el juego prueba los sistemas de audio de Windows por orden, WASAPI, luego DirectSound y luego WinMM, y se
queda con el primero que suena (si uno abre pero no pide sonido en 1,5 s, pasa al siguiente). `audio_backend = auto |
wasapi | directsound | winmm` en `config\settings.ini` (o el ajuste de sistema de audio de RecompLauncher) empieza por
ese y deja los otros de respaldo; se aplica al volver a arrancar el juego. Las líneas `[audio]` de `F1-05.log` dicen
qué sistema se abrió, con qué dispositivo y si suena. **¿Sin sonido en Linux (Proton/Wine)?** Prueba
`audio_backend = directsound` o `winmm` y, si sigue igual, envía `F1-05.log`. El sistema de audio y el registro
(`F1-05.log`) también se eligen dentro del juego, en OPCIONES PC > SONIDO PC; los valores que no están en uso dicen
AL REINICIAR y se aplican al volver a arrancar el juego.

**Dónde está todo:** en la portable, todo dentro de la carpeta del juego (`data\`, `config\`, `saves\mc0` y
`saves\mc1`, `logs\`, `cache\`). Instalado: opciones y partidas en `Documentos\Mis juegos\F1-05`, y el log y la caché en
`%LOCALAPPDATA%\F1-05`.

**Limitaciones conocidas:** con 20 coches en la salida y en boxes las imágenes por segundo pueden bajar un momento
de 50, y la primera carrera tras instalar compila una vez los gráficos para tu tarjeta; con el dibujo por CPU
(`gs = cpu`) el menú de pausa a veces no se ve (con la GPU, la de serie, no pasa); un jugador vio la pantalla en
negro al entrar en carrera ([#2](https://github.com/KevinL50-sysadmin/F1-05-PC/issues/2)) y se arregló al crear una
partida guardada nueva; si te pasa, guarda una copia de `saves\mc0` y envíanosla; sin modo de 60 fps; el `.exe` no está firmado.

**Cómo enviar un fallo:** si juegas con RecompLauncher y el juego se cierra por un fallo, el lanzador te ofrece enviar
el informe con `F1-05.log` ya adjunto. Si no, abre un issue en https://github.com/KevinL50-sysadmin/F1-05-PC/issues
(hace falta una cuenta gratuita de GitHub), cuenta qué estabas haciendo y adjunta `F1-05.log`. Está en
`%LOCALAPPDATA%\F1-05\logs\F1-05.log` (instalado; pega la ruta en la barra del Explorador) o en `logs\F1-05.log`
dentro de la carpeta del juego (portable). Cada arranque empieza uno nuevo y se guardan las 5 últimas partidas: la
anterior es `F1-05.anterior.log` (y luego `F1-05.anterior-2.log` a `-4.log`), adjúntalo si volviste a abrir el juego
después del fallo. Si el juego se congela, espera unos 10 segundos antes de cerrarlo: así el log anota dónde se quedó
parado. El log lleva la versión del juego, tu Windows, CPU, RAM, pantalla, tarjeta gráfica y su driver, modo de
energía de Windows y opciones, y rutas de carpetas que pueden incluir tu nombre de usuario de Windows; nada más de tu
PC.

**Comunidad:** el Discord Formula One 2005/2006 PC (la comunidad de F1 05 PC y F1 06 PC), para dudas y charla:
https://discord.gg/sSFHTNQsmv. Los fallos que haya que arreglar, mejor en una issue de GitHub.

**Apoyo:** Ko-fi en **https://ko-fi.com/kevinl50**. Las donaciones apoyan el trabajo del port y sus herramientas; nunca
compran versiones, funciones ni contenido del juego: todo sigue gratis para todos. Novedades en X:
**https://x.com/KevinLA50**.

**Aviso legal:** proyecto de fans independiente y sin ánimo de lucro. *Formula One 05* y las marcas "Formula One",
"F1", "PlayStation" y relacionadas pertenecen a sus dueños y solo se nombran para describir la compatibilidad. No se
distribuyen recursos del juego, ISO ni BIOS, ni se usa ningún logotipo oficial como imagen del proyecto.

**Créditos y licencia:** PS2Recomp (GPL-3.0), paraLLEl-GS (LGPL-3.0+), Granite, volk y Vulkan-Headers, raylib, Dear
ImGui, AMD FSR 1 y FFmpeg; detalles en la sección en inglés y licencias en `licenses\` del paquete. Licencia del
proyecto: GPL-3.0, solo para el código propio del port.
