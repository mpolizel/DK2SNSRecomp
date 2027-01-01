# Donkey Kong Country 2 Recomp

A native recompilation of **Donkey Kong Country 2** (USA), built on
[snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp).

<a href="https://recomplauncher.com/game/dk2snsrecomp"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

Run Donkey Kong Country 2 natively on Windows.



> **You must legally own a copy of the game.** No ROM data is distributed with
> this project, in the repository or in any release. The recompiled C is
> generated locally from your own copy and is never committed.

## ☕ Keep the ports coming

<p align="center">
  <a href="https://buymeacoffee.com/mpolizel"><img src="https://img.shields.io/badge/Buy%20me%20a%20coffee-support%20more%20ports-FFDD00?style=for-the-badge&logo=buymeacoffee&logoColor=black" alt="Buy me a coffee"></a>
</p>

**This project is free and always will be.** Every port in this series,
Donkey Kong Country 2 included, is built with many hours of AI-assisted reverse engineering,
and that AI time is paid. If you enjoy playing it, a coffee at
**[buymeacoffee.com/mpolizel](https://buymeacoffee.com/mpolizel)** keeps the AI running so **more SNES
games can be ported to native Recomp**. Any amount helps, and thank you!

## Download (ready-to-run Windows build)

Get the latest `donkeykongcountry2-<version>-windows-x64.zip` from the
[Releases page](https://github.com/mpolizel/DK2SNSRecomp/releases/latest).

The zip is a **setup pack**: it contains the launcher, the recompiler and this
source tree (with the framework patches already applied), but no game data.
On first run:

1. Unzip anywhere and start `DonkeyKongCountry2SNESRecomp.exe`: the
   menu opens.
2. **CHOOSE ROM FILE**: pick your own `Donkey Kong Country 2 (USA).sfc` — Diddy's Kong Quest,
   USA (En,Fr), CRC32 `006364db`.
3. **BUILD THE GAME**. It downloads the portable build tools (one time per
   machine) and builds the game into `build/`, which takes a few minutes.
4. **START GAME**. Start the same program to play again.

### The menu

START GAME plays; OPTIONS has the controls (with a controller plugged in,
START GAME asks who plays), video, sound, hotkeys, system, saves
and updates. Keyboard, controller and mouse all work. During play
**Ctrl+L** (or **Select+L3**) pauses the game and goes back to the menu, and
START GAME continues from the same moment. With SYSTEM > START GAME DIRECTLY
on, the menu is skipped; hold **Shift** while starting the game to see it.

OPTIONS also has a **MODS** page: ADD A MOD takes a `.snesmod` file, each mod
turns on or off with left/right, and A opens its options or removes it. A
change applies the next time the game starts. If the first build cannot fetch
the build tools, BUILD THE GAME opens the classic setup, which can take them
from a `cmake-clang-v1` zip you already have. The classic launcher described
in the rest of this page is for developers now (it has **Generate &
rebuild**): set `SNESRECOMP_CLASSIC=1` and start the program with
`--launcher`. Both keep their settings in the same files. The menu's
source is in `menu/`; it is built with the setup program and shipped in
`snesmenu\`. Delete that folder and the classic launcher opens instead.

[RecompLauncher](https://recomplauncher.com) can install it too: the release
carries a `recomplauncher.json`, so the launcher asks for your ROM, builds the
game on its own setup screen (no window of ours), and Play opens this menu
with that ROM. The window, renderer, shader, picture and sound settings are on the
game's page, and Big Picture mode opens it full screen. RecompLauncher keeps
the game up to date itself, so the game's own update check steps aside when
the launcher starts it; started any other way, it checks as before.

Started from RecompLauncher, the game also works with
[Recomp Achievements](https://recomplauncher.com/achievements): it tells the
launcher that it was opened and lets it read the console's memory, so the
launcher can see a finished level or the end of the game. The list of
achievements is kept by RecompLauncher. Loading a save state makes the rest of
that session count as Casual. The code is `src/dkc2_achievements.c`; started any
other way, it does nothing.

In the launcher, **Settings → Shader** lists the scanline, CRT and upscaler
presets; choosing one switches the renderer to OpenGL automatically. A fresh
install starts with no shader (the plain picture), the lightest option for
any graphics card; pick a CRT or upscaler preset there if yours has room.
Your choice is saved in `config.ini` and kept. The upscalers include
**ScaleFX** and the neural **NNEDI3** presets.

When the game was started from the classic launcher (see above), **Ctrl+L** (or
**Select+L3** on a controller) reopens it: shader, window scale, volume and controls apply when you press
**Resume**, without restarting the game. **I** cycles the audio interpolation
between **Gaussian** (the console's own, the default), **Cubic** (crisper
highs) and **Sinc**; it only changes what you hear, never the game, and the
choice is saved in `audio_interpolation.txt`.

On laptops with two graphics cards (NVIDIA Optimus, AMD switchable graphics)
the game asks the driver for the dedicated one. If it still runs slowly,
set the game's executable to **High performance** in Windows Settings →
System → Display → Graphics.

### Updates

With OPTIONS > UPDATES > **CHECK ON START** on (the default; on the classic launcher's main
screen, next to **Skip launcher on boot**), the game asks GitHub for the latest
release when it starts and offers to install a newer one. Accepting closes the
game, downloads the new setup pack, copies it over the install folder and
opens the menu again: press **BUILD THE GAME**. Nothing is deleted;
`build\` (the rebuilt game, `saves\`, save states, `config.ini`,
`keybinds.ini`) and `rom.cfg` are kept. Untick the box to turn the check off
(saved in `update.ini`). Version 0.1.0 has no updater: update from it by hand
once.

The prompt shows what changed in the new version (its release notes) and
offers **Update now**, **Skip this version** and **Later**. A skipped
version is not offered again (it is saved in `update.ini`); the next one is.

**Your saves are never lost or broken by an update.** In-game saves and save
states made by any earlier release keep working in every later one. Before
installing, the updater copies `build\saves\` to
`save-backups\<date>_before_<version>\` and never deletes those copies; save
files are left out of the copy, and if they changed anyway the backup is put
back. Every release is checked against the one before it with
`tools/check_update_compat.ps1`. That script builds the previous release,
makes an in-game save and a save state with it, installs the new pack with the
previous release's own updater and rebuilds. It fails unless every save file
is byte-identical and the new build continues the old save state.

See [CHANGELOG.md](CHANGELOG.md) for what changed in each release.

## Status

Boots through the copyright and title screen into the attract-mode demo
(Pirate Panic gameplay). Most code still runs through the snesrecomp interpreter; levels,
saves and full play-through are not yet verified. See
[Porting from here](#porting-from-here).

### Framework patches

`patches/` holds changes to the `snesrecomp` and `recomp-ui` submodules.
Reapply them after updating the submodules:

```sh
git -C snesrecomp apply ../patches/snesrecomp-apu-first-read-timeline.patch
git -C snesrecomp apply ../patches/snesrecomp-audio-interpolation.patch
git -C snesrecomp apply ../patches/snesrecomp-glsl-passprev-and-vao.patch
git -C snesrecomp apply ../patches/snesrecomp-joypad-manual-strobe.patch
git -C snesrecomp apply ../patches/snesrecomp-mosaic-frame-model.patch
git -C snesrecomp apply ../patches/snesrecomp-nmi-idle-loop-wai.patch
git -C snesrecomp apply ../patches/snesrecomp-nmi-wai-in-handler.patch
git -C snesrecomp apply ../patches/snesrecomp-raster-oam-and-hdma.patch
git -C snesrecomp apply ../patches/snesrecomp-raster-vram-live-regs.patch
git -C snesrecomp apply ../patches/snesrecomp-recomplauncher.patch
git -C snesrecomp apply ../patches/snesrecomp-resume-state-restart.patch
git -C snesrecomp apply ../patches/snesrecomp-setup-env-crlf.patch
git -C snesrecomp apply ../patches/snesrecomp-setup-moved-folder.patch
git -C snesrecomp apply ../patches/snesrecomp-shader-forces-opengl.patch
git -C snesrecomp apply ../patches/snesrecomp-state-load-raster-reset.patch
git -C snesrecomp apply ../patches/snesrecomp-v10-savestates.patch
git -C snesrecomp apply ../patches/snesrecomp-x-rewind-hotkey.patch
git -C snesrecomp apply ../patches/snesrecomp-x-rom-gate.patch
git -C snesrecomp apply ../patches/snesrecomp-z-path-brackets.patch
git -C snesrecomp apply ../patches/snesrecomp-zz-seat-guid.patch
git -C snesrecomp apply ../patches/snesrecomp-zzz-menu-exit.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-fast-renderer-default.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-pad-labels.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-performance-log.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-raster-journal-rollback.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-runahead-between-frames.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-runahead-wai-latch.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzz-wine-rebuild-log.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzzz-gpu-warm-up.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzzz-wine-toolchain-fetch.patch
git -C snesrecomp apply ../patches/snesrecomp-zzzzzz-save-during-play.patch
git -C recomp-ui apply ../patches/recomp-ui-host-toggle.patch
git -C recomp-ui apply ../patches/recomp-ui-x-host-extras.patch
```

`snesrecomp-zz-seat-guid.patch` lets a menu outside the game say which
controller is which player. `config.ini` `[Controller] GuidP1` / `GuidP2`
(an SDL joystick GUID) gives that seat to a controller of that model, and
while one is plugged in no other controller takes the seat. The launcher
inside the game still names the exact device and wins over the GUID. Without
a GUID the seats fill in plug order, as before.

`snesrecomp-zzz-menu-exit.patch` lets that menu own Ctrl+L. When the menu
starts the game it sets `SNESRECOMP_MENU=1`; then Ctrl+L (or the pad's
Select+L3) keeps the exact moment in `saves/menu_resume.sav`, the game exits
with code 42, and the menu passes `--resume-state` back on the next start, so
the player continues from where they were. Started any other way, Ctrl+L
opens the launcher inside the game, as before.

`snesrecomp-zzzz-fast-renderer-default.patch` makes the optimized picture
renderer the default when `config.ini` does not name one. Only the file the
game writes itself had `NewRenderer = 1`; one made by RecompLauncher or by the
menu had no such line, and the game used the reference renderer, which takes
over twice the time per picture. `NewRenderer = 0` still selects it.

`snesrecomp-zzzz-pad-labels.patch` names the buttons of the save-state
browser and of rewind as the player's controller names them. They showed the
SNES names while the default mapping follows position, so "A LOAD" was the B
button of an Xbox pad and pressing its A closed the menu. The hints now follow
the controller (Xbox, PlayStation shapes, Nintendo) and any remapping; without
a controller they keep the SNES names. What each button does is unchanged.

`snesrecomp-zzzz-performance-log.patch` makes a "the game is slow" report
answerable. The session log names the graphics card and the settings a frame's
cost depends on (filter, Run-Ahead, vsync, HD Mode 7, display rate), again when
one changes, and once a minute gives the fps, the milliseconds per frame spent
on the game, the picture and the graphics driver, and whether the machine runs
on battery.

`snesrecomp-zzzz-runahead-wai-latch.patch`, `snesrecomp-zzzz-raster-journal-rollback.patch`
and `snesrecomp-zzzz-runahead-between-frames.patch` make Run-Ahead work here.
Run-Ahead plays one to three frames ahead, shows the last one and goes back.
Going back did not restore that the CPU was waiting for the next picture
(`WAI`), so with the option on from the start the game stayed on a black
screen. The second and third restore the renderer's per-line journals and draw
nothing between the hidden frames, so the picture is the same with Run-Ahead on
or off. Save states keep their size and format: the wait flag uses a byte that
was always zero, and older states load as before.

`snesrecomp-zzzz-wine-rebuild-log.patch` makes the first-start build work
under Wine and Proton. The rebuild script sent the build output through
PowerShell to write the log; Wine's `powershell.exe` never reads its input, so
the build stopped once the pipe was full. The output now goes straight to
`build\snesrecomp_rebuild.log`, which also keeps cmake's own exit code; on a
failure the window lists the error lines from the log.

`snesrecomp-zzzzz-gpu-warm-up.patch` prepares the graphics card before the
first picture. HD Mode 7 built its programs on the first Mode 7 picture, so the
game could stop for about a tenth of a second in the middle of play. They, and
the screen filter in use, are now built and drawn once at start. Adapted from
the framework's own later change (snesrecomp f4e40283).

`snesrecomp-zzzzzz-save-during-play.patch` writes saves to disk while the game
runs. The battery save and Autosave's state were written only on a normal exit,
so a game that was killed, crashed or lost power lost every in-game save of the
session. `saves/save.srm` is now written within a few seconds of saving in the
game, off the main thread; `save.srm.bak` is still the save from before the
session. With Autosave on, a state goes to `saves/autosave.sav` along with it
and once a minute, and the next start resumes it after such a session. When
`save.srm` is newer than both, the game starts normally, so an old state no
longer undoes it.

`snesrecomp-zzzzz-wine-toolchain-fetch.patch` lets the setup get the build
tools without `curl.exe` and `tar.exe`, which Windows 10 and 11 include and a
plain Wine prefix does not. When they are missing or fail, the toolchain is
downloaded with WinHTTP and unpacked by a small zip reader inside the setup
(stored and deflated entries, every CRC checked, no path outside the folder).
`SNESRECOMP_BUILTIN_FETCH=1` uses these directly.

`snesrecomp-nmi-idle-loop-wai.patch` is required for this game: DKC2's NMI handler resets the stack and
falls into a `WAI / BRA` idle loop instead of returning with RTI, and without
the patch that loop runs to the interpreter's step cap every frame (black
screen at ~4 fps). The patch also lets such a handler outlast a frame:
DKC1's NMI uploads sound data with NMI off for several frames, and
without it the upload was cut and the game froze on the intro screen.

`snesrecomp-nmi-wai-in-handler.patch` makes any `WAI` inside an interrupt
handler halt until the next interrupt, as on hardware. In Donkey Kong Country
(same Rare engine) a `WAI` left inside NMI after saving at Candy's was skipped,
the interpreter spun to its step cap and the screen stayed black; this game
gets the same fix preventively. With the same input, its memory matches the
previous build frame for frame (a 3-frame timing difference in the boot logos
of Donkey Kong Country 2 reconverges at once).

`snesrecomp-raster-oam-and-hdma.patch` is the renderer fix shared with the
Super Mario Kart port. The renderer draws after the CPU frame and replays the
frame's display writes line by line. It now keeps each sprite table (OAM) with
the line it takes effect on, initializes HDMA channels enabled in vblank before
line 1, and files a write made early in a line with the line before it, but
never across the start of vblank: the NMI's first writes (screen mode,
brightness) belong to the next frame. Filed one line early they were applied
only after that frame was drawn, which in DKC2's boot showed the Rare logo
over the Nintendo screen. It also counts HDMA's first transfer, made in V=0's
H-blank, as a table line, as the hardware does. Every HDMA split landed one
line late without it; on the Gangplank Galleon island map the palette and
layer splits fall on the same table line, and the late one drew a bright line
across the screen.

`snesrecomp-audio-interpolation.patch` adds the Cubic and Sinc audio
interpolation (I key). They resample the dry output only; the echo buffer,
OUTX, pitch modulation and save states stay those of the console's Gaussian
filter, so the game runs identically in every mode.

`snesrecomp-glsl-passprev-and-vao.patch` fixes two shader bugs: a pass that
reads `PassPrev<n>` back to the game frame got nothing (ScaleFX drew black),
and switching to no shader mid-game drew a black screen because the shader
path left the plain path's vertex attributes disabled.

`snesrecomp-apu-first-read-timeline.patch` lets the sound chip run from power
on when the game reads its ports before writing them. Kirby Super Star read
the sound port once, right after the SA-1 finishes its start-up, and uploads
its sound driver only if the chip's boot ROM answers; the framework started
the sound chip's clock at the first port write, so the read found nothing and
the game waited forever on a black screen.

`snesrecomp-joypad-manual-strobe.patch` passes the manual-read strobe
($4016 write) to the controller. The reads already reached it, the strobe did
not, so a game that reads the pad by hand got its sixteen buttons once and then
every button held, for good. Bart's Nightmare reads the pad that way in the
doors and the nightmares: it chose a door by itself and, inside a nightmare,
fell into its pause screen and waited for a Start press that could never come
(the picture frozen, the music still playing).

`snesrecomp-mosaic-frame-model.patch` builds the mosaic table on every visible
line. The optimized renderer built it only on line 0, which frame-model hosts
never render, so every line of a mosaic-enabled layer sampled the layer's
first row.

`snesrecomp-resume-state-restart.patch` makes a setting that needs a restart
come back to the same moment. The in-game launcher saves `saves\resume.sav`,
restarts and loads it before the first frame, when no session exists yet. A
save state holds the machine but not the CPU half's registers or resume
point (a load during play keeps the session's own, the game's idle loop), so
the frame driver booted from the reset vector over it. The restart file is
now written in the rollback format (machine plus execution residue), and the
frame driver takes the interpreter's resume point at the start of a frame.
Save-state slots keep their format.

`snesrecomp-shader-forces-opengl.patch` switches the renderer to OpenGL when a
shader is picked, since the presets only run there.

`snesrecomp-state-load-raster-reset.patch` re-arms the raster journal when a
save state loads. The journal keeps the register file as the last field
started and puts it back before drawing, so after a load the previous scene's
BG mode, tilemaps and windows replaced the state's; a scene that sets them only
once (Bart's Nightmare's title, its doors) stayed garbled until it changed.

This project also saves the CPU's place in each save state
(`src/game_rtl.c`): the memory alone does not say where the CPU was, and a
load resumed at the running session's place, so a state loaded during
another scene (a cutscene, a menu) ran that scene's code over the state's
memory and went off the rails. A state from an earlier release still loads
as before.

`snesrecomp-v10-savestates.patch` keeps every save state players already
have. The framework's current access-exact SPC/DSP timing writes v11 states
and refused the v10 ones every earlier release wrote. With this patch a v10
state loads again: the APU's timer/DSP advance debt and the SPC's access
cursor start at zero (a v10 state always stands at an opcode boundary), the
per-clock S-DSP is rebuilt from the old model's voices (BRR block, position
and interpolation window, envelope, echo history), and an older execution
chunk converts to the current one. A save state made in 0.1.5 resumes where
it was made, with the music playing on.

`snesrecomp-recomplauncher.patch` follows RecompLauncher's recommendations:
`--prepare` builds the game from the ROM with no window, printing progress
lines (the launcher's setup step); started by RecompLauncher
(`RECOMPLAUNCHER=1`) the setup opens the built game straight on the ROM
instead of its own window, and in Big Picture mode
(`RECOMPLAUNCHER_MODE=bigpicture`) full screen; controllers are no longer
read while the window is in the background (`[General] BackgroundInput = 1`
turns that back on). Without those arguments and variables nothing changes.

`recomp-ui-host-toggle.patch` lets a title add one checkbox of its own beside
"Skip launcher on boot"; this project uses it for the update check.

`recomp-ui-x-host-extras.patch` is the launcher's EXTRAS card, for options a
game brings itself. This game has none, so the card does not show; the menu's
source, shared by all the ports, needs its types to compile.

## ROM identity

| | |
|---|---|
| File | `Donkey Kong Country 2 (USA).sfc` |
| Publisher | — |
| Developer | — |
| Year | — |
| Mapping | hirom |
| Region | USA (North America) |
| Coprocessor | none |
| CRC32 | `006364db` |
| SHA-256 | `35421a9af9dd011b40b91f792192af9f99c93201d8d394026bdfb42cbf2d8633` |

`tools/regen.sh` refuses to run against anything else, so a mismatched
revision fails immediately instead of producing subtly wrong output.

## Build

```sh
git submodule update --init --recursive
bash tools/regen.sh --rom /path/to/Donkey Kong Country 2 (USA).sfc
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

The ROM does not have to live in the repository — keeping it on your own
drive is the better habit, and `SNESRECOMP_ROM` sets the path once for a
shell. Without either, `tools/regen.sh` finds `Donkey Kong Country 2 (USA).sfc` at the repo root,
then the path the setup wizard recorded in `rom.cfg`; `.gitignore` blocks
both from ever being committed.

`tools/regen.sh` verifies the ROM, generates `src/gen/*.c`, and re-syncs
`recomp/funcs.h`. Re-run it whenever you change anything under `recomp/`.

## Run

```sh
./build/DonkeyKongCountry2SNESRecomp                     # launcher picks the ROM
./build/DonkeyKongCountry2SNESRecomp /path/to/Donkey Kong Country 2 (USA).sfc # or name it and skip the launcher
```

With no ROM on the command line the build opens the recomp-ui launcher: a ROM
picker with a verification badge, plus display / audio / input settings. Your
choice is cached in `rom.cfg` beside the executable, so the next launch opens
on it and "Skip launcher on boot" makes it immediate. If the launcher is not
built in (`--no-recomp-ui`), the host falls back to a native file picker.

Either way the ROM is checked against the digests above before anything boots
— a dump that could not have produced this build is refused at the door rather
than mis-executing ten frames in.

## Layout

| Path | What lives there |
|---|---|
| `recomp/` | Analysis input: `bank*.cfg`, `symbols.toml`, generated `funcs.h` |
| `rom_identity.txt` | ROM digests — read by the build, `tools/regen.sh` and CI |
| `src/` | Host code you own: `main.c`, `game_rtl.c`, `dkc2_achievements.c` |
| `ext/rl-achievements/` | Recomp Achievements library (its own license) |
| `src/gen/` | Generated C. Never committed — regenerate locally |
| `snesrecomp/` | Framework submodule (owns `lib/recomp-net`, `lib/retcomm-rbengine`) |
| `tools/` | `regen.sh` — the ROM → C pipeline |
| `scripts/` | `package_release.sh` — player-facing zip |
| `framework_pins.txt` | Exact framework commits this project was scaffolded against |

## Porting from here

The scaffold stops where the game-specific work starts. In rough order:

1. **Make it boot.** `src/game_rtl.c` holds the frame driver. It starts on
   the framework's beam-aligned driver (`snesrecomp/runner/src/beam_frame_driver.h`):
   one frame per PPU field, interrupts taken where the beam latches them,
   the field rasterized from the raster journal. A title whose main loop it
   does not fit replaces those calls with its own driver.
2. **Name things.** Add entries to `recomp/symbols.toml` as you identify
   routines, then re-run `tools/regen.sh`. Set `emit = true` to promote one
   into ahead-of-time analysis; leave it false to keep it interpreted.
   Regen synchronizes the marked blocks in each bank cfg, creating missing
   configs. Only proven variants become AOT code. See `recomp/README.md`.
3. **Resolve dispatch misses.** After every run, deal with unresolved
   indirect targets before anything else — they are the reason a port
   diverges, and they are cheap to fix early.
4. **Never synthesise a result** to get past uncovered code, and never edit
   `src/gen/` by hand. Fix the config or the framework and regenerate.

## Multiplayer

Two players, one controller per port.

## License

This project's own source is under the MIT license in `LICENSE`. The
framework carries its own terms (PolyForm Noncommercial 1.0.0) — see
`snesrecomp/LICENSE` and `snesrecomp/THIRD_PARTY_ATTRIBUTION.md`, with the
additional permission in `snesrecomp/PERMISSIONS.md`
(<https://github.com/mstan/snesrecomp/blob/main/PERMISSIONS.md>) for voluntary
donations such as the Buy Me a Coffee link above: the game stays free; the changes
in `patches/` apply to that framework and falls under its terms. The
shaders under `assets/shaders/_libretro/` come from libretro/glsl-shaders and
keep each author's license in their file headers. The library in
`ext/rl-achievements/` keeps its own license there. None of these cover the
game data, which is not distributed here.

---

<p align="center">
  Enjoying Donkey Kong Country 2 Recomp? <a href="https://buymeacoffee.com/mpolizel"><b>☕ Buy me a coffee</b></a> to help
  bring the next SNES game to native Recomp.
</p>
