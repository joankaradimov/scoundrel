# Star Wars: Rogue Squadron 3D, rewritten in C

This is the complete source code of the game, rewritten from the original program `Rogue Squadron.EXE`. It has 352 modules
with 4309 functions: 189,700 lines of code and 19,800 lines of data. It covers the game itself, its menus, the libraries its
developers brought along (INSANE, HAL and GSYS), the sound system MusyX, and the player for the speech. Only two open-source
libraries are not here; the build downloads them (see "What `lib/` is").

The original source code was not available. Everything comes from the program file: its machine code, its texts and its
data. Other versions of the game, the public headers of Windows, DirectX and Glide, and the public source code of the
libraries in the game only helped with names and types.

The game builds and runs. A proof compares nearly every function with the original (see "What the proof says").

The tag `faithful` marks the game as it was written in 1998, including its bugs. You cannot really play that version: the
craft does not steer. The default control settings depend on a variable that nothing sets. In the original it happens to
hold a usable value, but here it does not. Later commits fix this and other problems. They are listed under "What is
different from the original", and `git diff faithful -- src include` shows them in the code.

The code and the data come from the original program, so keep this repository private.

## Folders

| Folder | What is in it |
|---|---|
| `src/RoguePC` | the game: main loop, craft, level scripts, objects, world, menus |
| `src/Fett` | the forms used in the menus (the game's own user interface library) |
| `src/crazyBastard` | the game's side of the video player |
| `src/INSANE` | the library for animation, bitmaps, files and windows |
| `src/HAL` | the layer between the game and Windows: Direct3D and Glide, sound, input, files, memory |
| `src/musyx` | the sound system MusyX: music, sound effects, sounds with a place in the world, and the mixer |
| `src/stream` | the player and the decoder for the speech |
| `src/intrinsics.c` | six small functions that a modern compiler calls; the original compiler put their code directly where it was needed |
| `include` | the headers for everything: types, functions and variables with their addresses in the original program, and the Windows functions the game uses |
| `lib` | what the build needs for the two libraries from outside, and for the icon (see "What `lib/` is") |
| `run` | three small files that start the game: in full screen, in a window, and in a window that covers the screen |
| `proof.tsv` | one line per function: address and size in the original, name, file, and the result of the proof |

For 139 modules, the original program contains the name of the source file, and the file has the same place here. The other
modules are next to the ones they sit beside in the original program, or directly in the folder of their part.

Files with `_data` in their name hold the global variables of a module, with the values from the original program.
`src/shared_data.c` holds the variables that do not belong to a single module.

## Building it

You need:

- Visual Studio 2026 or 2022 with the C++ tools
- CMake: 4.2 or newer for Visual Studio 2026, 3.21 or newer for Visual Studio 2022
- your own copy of the original `Rogue Squadron.EXE`, from the CD or from GOG, if you want the program to have its icon
- an internet connection the first time: CMake downloads the source code of zlib and of the JPEG library (730 KB) and checks
  that the files are the right ones

Run these two commands in this folder, with the path to your copy. Without a copy, leave out `-DSCOUNDREL_ORIGINAL=...`:

```
cmake --preset vs2026 -DSCOUNDREL_ORIGINAL="C:/Games/Rogue Squadron 3D/ROGUE/Rogue Squadron.EXE"
cmake --build --preset vs2026
```

You get `scoundrel.exe` in `build/Release`. The build only reads the original file and does not change it.

There are two more presets. `vs2022` is for Visual Studio 2022. `ninja` is the fastest (about ten seconds), but you have to run
it from the "x86 Native Tools" command prompt, and it puts the program directly in `build`.

You can add these options to the first command:

| Option | What it does |
|---|---|
| `-DSCOUNDREL_DISC_CHECK=OFF` | the game does not look for its CD-ROM |
| `-DSCOUNDREL_WARNINGS=ON` | the compiler shows all warnings |
| `-DFETCHCONTENT_SOURCE_DIR_ZLIB=<folder>` | uses zlib 1.0.9 from a folder of yours instead of downloading it |
| `-DFETCHCONTENT_SOURCE_DIR_JPEG=<folder>` | the same for the JPEG library, version 6b |
| `-DSCOUNDREL_CODE_OPTIONS="/O2;..."` | uses other compiler options than the proof did; the result has not been compared with the original |

With the Visual Studio presets, `cmake --build build --config Debug` builds the same code with debug information. The sources
also compile with clang (`--target=i686-pc-windows-msvc -fms-extensions -std=c17`).

## Running it

The game looks for its files in the folder it is started from. That folder needs `BUNDLE.000` to `BUNDLE.003`, `DATA` and a
folder called `PlayerProfiles`, like the `ROGUE` folder of the original game, and `IFORCE2.DLL` for a joystick with force
feedback. This command copies the program there, together with `start.cmd`, `start-window.cmd` and `start-full-screen.cmd`.
It does not replace any file of the original game:

```
cmake --install build --prefix <that folder>
```

Good to know:

- **Windows:** the sound needs Windows 10 or newer. On an older one the game is silent.
- **CD:** the game needs its CD in the drive, like the original. If you build with `SCOUNDREL_DISC_CHECK=OFF`, it does not, like
  the GOG version.
- **Patches for the original:** the folder must not contain a `winmm.dll` that patches the original game, for example for wide
  screens. Such patches write to fixed addresses of the original program.
- **Settings:** the game reads the same registry settings as the original
  (`HKLM\SOFTWARE\WOW6432Node\LucasArts Entertainment Company LLC\Rogue Squadron\v1.0`).
- **Log file:** if the environment variable `SCOUNDREL_ENABLE_LOGFILE` is 1, the game writes `SCOUNDREL.LOG`. Both names follow
  the name of the program file.
- **One game at a time:** two running copies disturb each other and quit, because they use the same names for their
  semaphores.

**In a window:** if the environment variable `SCOUNDREL_WINDOW` is set, the game runs in a window and never changes the display
mode. The video settings then offer the usual sizes up to the size of your screen. `start-window.cmd` and
`start-full-screen.cmd` are examples. The variables are:

| Variable | What it does |
|---|---|
| `SCOUNDREL_WINDOW=1` | shows the game in a window |
| `SCOUNDREL_WINDOW=full` | makes the window cover the whole screen. The picture is as large as fits, with black bars where its shape is different |
| `SCOUNDREL_SCALE` | makes the window this many times larger, or as large as the screen allows |
| `SCOUNDREL_SIZE` | adds a size to the video settings, for example `1720x720`. It can be larger than the screen |
| `SCOUNDREL_SOFTWARE=1` | draws without the graphics card |
| `SCOUNDREL_RATE` | frames per second (60 if not set) |

**The main menu and the videos** always have 640x480 pixels, on wide screens too. The full-screen window shows them in the
middle, with black bars at the sides. In real full screen, the settings of your screen and graphics card decide whether they
are stretched. The intro, the briefing room, the hangar, the text that leads into a mission and the score screen have the size
of the missions.

## What is different from the original

Each change has its own commit, and a comment marks every changed place in the source.

- **CD check:** you can turn it off with `SCOUNDREL_DISC_CHECK=OFF`. By default it is on.
- **Enter and letter keys in the menus** did not work. `rogue_keyboard_TranslateKey` reads two bytes from `ToAscii`, but today's
  Windows fills in only one. The original has this bug too.
- **Steering** did not work. `game_get_game_data` returns the default setting of a control only if `present` is set, and for most
  controls nothing sets it. In the original it happens to hold something other than 0. Here it was 0, so the mouse sensitivity
  was 0 and the game divided 0 by 0 for every turn.
- **Other variables that were used without being set:** 151 places were checked, found by compiler warnings and by notes in the
  source. These could cause problems and are fixed:
  - the joystick switch in the player profile: with no joystick connected, the game could think a control was being held down
  - the date and time of a saved game, if Windows uses a long date format
  - the names of two kinds of materials
  - the number of the current player: the variable has one byte, but the game read four
  - the end of the text in `lngm.dat`

  These five are fixed too, although no problem was found with them: the text data when `language.tab` is missing, a script that
  starts when no thread is free, one setting of a force-feedback effect, the check for a change in that effect's direction, and
  the empty boxes in a color table. The remaining places are harmless.
- **Camera:** it could fall behind the craft and never catch up again. The original has this bug, and so does the GOG version.
  `camera_UpdatePosition` remembers the shortest frame time it has ever seen and uses that to decide how much faster the camera
  may get. On today's computers, a level starts with a frame shorter than a thousandth of a second, and after that the camera
  could only slow down. Now the gain in speed depends on the real frame time. At a steady 30 frames per second nothing changes.
- **Screen sizes:** the original offers nine sizes, up to 1280x1024. Now the video settings offer every size from 640x480 up
  that the graphics card has. Direct3D 6 does not draw pictures with more than 2048 pixels in width or height. The game
  removes this limit from Windows' `d3dim.dll` in its own memory; the file does not change. If the place is not found there,
  larger sizes are not offered.
- **Size at the start:** in the original, a new player starts with 640x480. Now they start with the size the screen has at
  that moment, if the game offers it. Players who already have a file keep the size saved in it. In a window that does not
  cover the screen it is still 640x480.
- **Display scaling:** where Windows' display settings enlarge everything, for example to 125%, Windows also enlarges the
  original's full-screen picture at many sizes. Its right and lower parts are then not on the screen. Now the game tells
  Windows that it does not need this.
- **Wide screens:** the original always draws a picture for a 4:3 screen and stretches it on any other. Now the picture has the
  shape of the screen. A wide screen shows more at the sides and just as much above and below; a 5:4 screen shows a little less
  at the sides. The ground and the sky reach to the edges, and the crosshairs point where the shots go.
- **Holes in the ground:** in the scenes between the missions, the original has room for only 400 to 700 pieces of ground. A
  few could be missing when the camera moved fast, and on a wide screen many were. Now there is room for at least 2048, as in
  the missions, and for more on wide screens.
- **Displays, subtitles and pause menu:** the radar and the other displays keep their shape on every screen and stay near its
  corners. The subtitles and the pause menu grow with the screen. In the original, their letters have the same number of
  pixels at every size and are tiny on a large screen.
- **Squares around the displays:** when the game was drawn without the graphics card, a slightly darker, greenish square could
  be seen around the radar and the other displays, and dark boxes around the letters of the score screen. The empty part of
  these pictures is fully transparent, but drawing it still made what is behind it one step darker. Now the game leaves out
  what is fully transparent.
- **Distant craft and vehicles:** the game draws them with simpler models the farther away they are, and the simplest have no
  textures. The original changes models at fixed distances, chosen for the small screens of 1998: a TIE fighter loses its
  textures at the same distance on every screen, and on a large one it is still easy to see there. Now these distances grow
  with the height of the picture, so that a model changes when it is as many pixels large as in the original at 640x480.
- **Briefing room, hangar and opening text:** in the original they always have 640x480 pixels. Now they have the size that is
  chosen for the missions, and show more at the sides on a wide screen. Their letters and pictures grow with the screen. If the
  chosen size is smaller than 640x480, they stay at 640x480.
- **Intro:** the copyright notice and the scene with the logos also have the chosen size, that of the current player.
- **Score screen:** it has the chosen size too. On a wide screen its background is enlarged until it reaches the sides, so that
  its upper and lower edges are cut off.
- **Switching to another program:** after Alt+Tab the full-screen game stayed black. When the picture size changes, the original
  does not release the old depth buffer. It belongs to another screen mode, and while it exists, Windows does not restore the
  surfaces that it took away. Now the game releases it. If Windows still does not restore them, the game makes them again.
- **End of a mission:** the original can crash when a mission ends and the choice of missions comes back. It then puts a picture
  for the whole screen 70 lines too low, past the end of the screen's memory. Now the picture starts at the top.
- **Frame rate:** most of the game goes by the time that has passed, but some parts take a fixed step in every frame. The game
  seems to have been made for 30 frames per second. `scoundrel.exe` draws as many as the screen shows, so those parts went too
  fast, and a few too slowly. Now they go as they do at 30, however many frames there are:
  - speeding up and braking
  - loops, the jolt of a hit, the turning of the AT-ST, the sway of the cockpit, the camera's lean into a turn, and the damage
    from scraping along something. At a high rate, a gentle push of the stick did nothing, and a craft that touched the ground
    was thrown up steeply.
  - the weaving and bobbing of enemies, the hovering of probe droids, and how far fighters lean into a curve
  - lasers: your own fired faster the more frames there were, those of enemies a little, and the V-wing's hardly ever overheated
  - missiles, which turned less and fell faster, the end of a laser shot, and the smoke of explosions
  - craft and vehicles that fall, spin or slide after they are shot down
  - lamps, trails, shadows and other small effects, the time until distant objects disappear, and how fast the view gets shorter
    when the computer is too slow
  - explosions and debris in the scenes between the missions, the movements in the menu and the hangar, and the volume
    sliders
- **Jerking fighters:** enemy and allied fighters weave from side to side while they follow their path, and turn their nose the
  way they swerve. In the original, the nose jumps to the other side within one frame, at 30 frames per second about once a
  second and at higher rates many times a second. Now it swings over in about a third of a second.
- **Mixing the sound:** the original mixes with MMX instructions, and without them in another way. MMX is out of date, and
  today's compilers write fast code by themselves. Now the mixer is plain C, and the compiler may optimize that one file. It
  gives the same values as the original. Mixing takes about one percent of the time of one processor core.
- **Late sound:** the original mixes its sound 340 ms ahead, and 680 ms ahead on Windows NT and every Windows since 2000. So a
  laser was heard more than half a second after the shot. DirectSound, which it uses for the output, is also out of date. Now
  the game uses XAudio2, and a sound is on its way to the speakers 80 ms after it is mixed. It goes to the standard sound
  device; while there is none, the game looks for one every two seconds. The four functions that MusyX calls for this are in
  `salXAudio2.c`, and `xaudio_out.c` holds the device.
- **Ends of tables in MusyX:** in four places MusyX went past the end of a table. At full volume it read one number too many
  and multiplied it by 0, and two commands of its sound scripts could write behind a table. Now two tables have one entry more,
  and the commands check first. None of this can be heard.
- **C runtime:** the game now has that of Visual Studio, not the one of 1998. All functions that the game uses were called in
  both with the same values. Where that showed a difference that could matter to the game, `lib/runtime.c` keeps the old way.
- **`IFORCE2.DLL` and `DINPUT.DLL`:** the original does not start without them. Now the game loads them when it needs them.
- **Window:** the original always takes the whole screen. Now the game can also run in a window, or in one that covers the whole
  screen, at 60 frames per second. `src/HAL/hal_window.c` does this; without `SCOUNDREL_WINDOW` it does nothing.

## What the proof says

The proof was made for the first commit in this repository, and for MusyX and the speech player when they were added. It does
not cover the other commits; their messages say how each change was tested.

**How it works:** each function was compiled with the options in `CMakeLists.txt` and the compiler of Visual Studio 2026 (19.52).
A program then followed the compiled code and the original code step by step, for all possible values at once. A function counts
as **the same** if, on every path through it, both versions make the same calls with the same arguments in the same order, write
the same values to memory, and return the same result.

The compiler of Visual Studio 2022 (19.44) produces the same code for every function except `score_HudHandler`. Its version of
that function was not compared with the original.

**The result:** 3883 of the first 3888 functions are the same (1,485,331 of 1,489,142 bytes of code).

The other 5 are not proven. Each has one small difference that the proof cannot handle, but that does not change what the function
does. For each one, a copy of the source without that difference is proven to be the same:

- `video_DrawTileLayer` (0x4dc896, `src/RoguePC/video_tilelayer.c`): the original calls `vid_video_Lock` and `vid_video_Unlock`
  without an argument. Both are declared with one, but never use it. The rewrite passes NULL.
- `vid_sprite_handler` (0x4e6f13, `src/RoguePC/vid_sprite.c`): the original passes one extra argument, a 0, to `vid_video_Lock`,
  which never uses it. The rewrite leaves it out.
- `hal_d3d_CreateTexture` (0x5724b0, `src/HAL/d3d_texture.c`): at 0x572687, the original looks up a surface's function table
  first and then calls `hal_d3d_GetDDPalette`. The rewrite's compiled code does it the other way round.
- `hal_d3d_InitTextures` (0x573190, `src/HAL/d3d_texture.c`): some loops look for the best match when they convert 4-bit indexed
  colors to 4-bit intensity with alpha. The original writes the best match to memory once, after each loop. The rewrite writes
  it every time it finds a better one.
- `__gsys_FindResource` (0x587060, `src/HAL/gsys_res.c`): at 0x5871ec, the original uses the fixed distance between two local
  arrays, `part` and `path`, to calculate an address. The proof mistakes the result for an address inside one of them. In the
  copy that is proven, both arrays are in one struct.

**MusyX and the speech player** have 421 functions, and 389 of them are the same (68,829 of 78,872 bytes). One, which asks
the processor for MMX, was left out. The other 31 are not proven, because the proof does not know the instructions or the
runtime functions that one side uses: MMX, some of the old floating-point instructions, and multiplying and shifting numbers
of 64 bits. Each of them was read against the original by someone who did not write it.

These functions were also run beside the original. A test program loads the original program's code, starts both MusyX
versions with the game's own sound files, and gives them the same calls, chosen at random: all kinds of music, sound effects,
moving sounds, streams, volumes and pitches. It then compares every value the two mix. In 400 runs with 32 hours of sound, no
value and no result was different. The mixer was the one that the optimizer makes, and the sound left through
`salXAudio2.c`. The original's part for DirectSound, 20 functions in `salDirectSound.c`, was not in this test. `proof.tsv` still
lists them, but XAudio2 has taken their place.

**A second test** for the first 3888 functions works in a different way and has nothing in common with the proof except the
code it looks at. It runs both versions of each function with the same made-up arguments, memory and call results, and
compares what they do. It made 1.08 million runs, which reached 99.0% of the original's instructions and 97.2% of its branch
directions. 3835 functions never differed. The other 53 differed in a few runs, and only for these reasons:

- the function reads a variable that nothing has set
- one version keeps a number in a register, and the other has rounded it
- the address of a local variable is used as a number
- the made-up pointers overlap, or a call changes something the function has already read

**What the proof does not check:**

- comparisons with NaN
- rounding, when one version keeps a number in memory and the other in a register
- the order of two writes that cannot affect each other
- `errno` in the math functions
- the declared size of local arrays
- what comes after the end of a text in a block of data
- variables that are read without being set; these count as the same in both versions

The last two are how some bugs got past the proof and showed up only when the game was run. The proof also assumes that every
function restores the registers its caller needs, which compiled code always does.

One more difference: here, each global variable is defined on its own. Code that runs past the end of one variable no longer finds
the variable that came next in the original.

## Names

180 functions have a name that appears in a text of the original program, for example in an error message or a script
command. 15 have a name from another version of the game. 280 of the 400 functions of MusyX have the name they have in other
games or in MusyX's published headers. 26 have no real name, because their code gives no hint (`FUN_00573d40`). All other
function names are guesses based on what the code does, and so are most names of types, members and variables. A member
called `field_0x5c` is one whose purpose is unknown.

## What `lib/` is

The game also contains two open-source libraries: zlib 1.0.9, and version 6b of the JPEG library. CMake downloads their
published source code and compiles it. In the original they were changed to read through the game's own file functions, and
`services.c` does the same from outside. The game comes with no file that needs either of them: its background pictures are
JPEGs too, but the game has a decoder of its own for those. This software is based in part on the work of the Independent JPEG
Group.

`lib/` contains:

- `services.c`, through which zlib and the JPEG library read the game's files
- `runtime.c`, for what the game got from the C runtime of 1998 and would not get from today's: how a number that is too large
  for 32 bits is converted, and what new memory contains
- `old_dlls.c`, which calls the functions of two DLLs that the Windows SDK no longer has import libraries for
- `icon.c`, a small program that copies the icon and the version information out of your own copy of the original program

**Do not pass on the finished program.** It contains data from the original game, and its icon.
