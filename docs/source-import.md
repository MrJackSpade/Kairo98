# Source import policy

[← Kairo98](../README.md) · [All documentation](../README.md#documentation)

This repository is independent. Its only Git remote is `origin`, pointing to this project's repository. The first-party Kairo frontend is pinned at `shared/` as a submodule. Do not add an `upstream` remote, fork relationship, other submodule, subtree sync, or automated upstream merge.

## 21/W snapshot

The first source import uses the maintainer's BSD-only 21/W source package corresponding to rev104, published on the [official download page](https://simk98.github.io/np21w/download.html). The Android-specific adapter will remain separate from `third_party/np21w/` where practical.

The downloaded outer archive contains `np21w-src-rev104-bsd.zip`. The source ZIP was extracted using Japanese CP932 filenames. The vendored tree omits the root `.gitignore`, `np2tool/`, and the unused `win9x/resources/nekop2.bmp.bak` backup. The excluded `np2tool/` subtree contains guest utilities and prebuilt disk, executable, and driver files that are not needed for the Android emulator. The original `LICENSES/` directory is preserved.

The copied source has no `sound/fmgen/`, `sound/mame/`, `fpemul_dosbox.c`, or `fpemul_dosbox2.c`. `sound/mamebsd/` and BSD SoftFloat 3 source are present but absent from the Android compile inputs. Distribution license requirements are in [licensing.md](licensing.md).

## ymfm snapshot

A pinned [ymfm](https://github.com/aaronsgiles/ymfm) source snapshot is in `third_party/ymfm/`. Its root `.gitignore` was omitted; the `LICENSE` file, source, and examples are preserved. Android compiles only `ymfm_opn.cpp`, `ymfm_adpcm.cpp`, and `ymfm_ssg.cpp` from this snapshot. The project-owned adapter is `kairo98/src/main/cpp/android_host/ymfm_bridge.cpp`; it receives 21/W OPNA register writes and supplies FM, SSG, and ADPCM-B PCM to the sound mixer, scaling ymfm's FM bus and SSG to the levels 21/W's own opngen and psggen give them (`tools/ymfm_balance_test.cpp` checks this). The adapter uses the existing 21/W 256 KiB ADPCM RAM. It reads an optional user-imported 8 KiB `ym2608_adpcm_rom.bin` for ymfm's rhythm channels; without that ROM, the legacy 21/W rhythm WAV path remains available for external `2608_*.wav` files. No rhythm ROM or WAV is bundled.

## Spleen bitmap font

The ASCII ANK glyphs use [Spleen 8x16](https://github.com/fcambus/spleen), pinned to commit `57f9219328c9f5873085320fe8bc8f7dd34b8791`. The source BDF and BSD-2-Clause license are preserved in `third_party/spleen/`. `generate_ascii.py` produces the 95 printable ASCII glyphs in `spleen_ascii_8x16.h`, which the app UI's pixel-font asset is built from.

## Shinonome bitmap font

Japanese glyphs use the public-domain [Shinonome](http://openlab.ring.gr.jp/efont/shinonome/) 16-dot Gothic fonts from `shinonome-0.9.11p1.tar.bz2`. `third_party/shinonome/` preserves `shnmk16.bdf` (JIS X 0208), `shnm8x16r.bdf` (JIS X 0201), `LICENSE`, and `AUTHORS` byte for byte, in their original EUC-JP encoding.

## Bundled FONT.BMP

`tools/generate_font_bmp.py` writes `kairo98/src/main/assets/font/kairo98-font.bmp`, a 2048x2048 monochrome bitmap in the layout 21/W's FONT.BMP loader reads. It follows 21/W's `font/fontmake.c`: ANK 0x20-0x7E and 0xA1-0xDF and JIS X 0208 kanji and symbols come from Shinonome, and 21/W's built-in `font/fontdata.res` glyphs supply the ANK graphic characters, half-width row 0x2B, and NEC row 0x2C. Half-width rows 0x29-0x2A and the other derived glyphs are converted from those with fontmake.c's `copyglyph` rules. The kanji use fontmake.c's JIS 78 code swaps and PC-98 unassigned-code filter. The app uses this bitmap when no FONT.BMP is imported. It has no NEC row 0x2D special characters or IBM extension kanji in rows 0x78-0x7C, because Shinonome covers only JIS X 0208.

## Kairo98 launcher artwork

The original PNG is preserved as `kairo98/src/main/res/drawable-nodpi/kairo98_icon_art.png` (SHA-256 `855676faeb93c96a852415aa2b305c71479d2603db0fae09fbffddf1109bb947`). Android uses it in both APK variants; the adaptive icon XML adds a dark background and inset without changing the PNG.

## Provenance record

| Component | Source version | SHA-256 or commit | License review | Included |
| --- | --- | --- | --- | --- |
| 21/W BSD-only source | rev104 | Outer ZIP SHA-256 `0630a6f7bc794e9e8a96a090b1a80434f912b6f0c14f744e07e7932e26d0d3fb`; nested source ZIP SHA-256 `5ef56e04c8304b5af527072b3ca356ecd865e11fb293da5eea6a9962b2d491ab` | Current Android compile inputs and notices audited in [licensing.md](licensing.md) | Yes |
| ymfm | `81aec25ccbb98f4873a255f7551ac4dadac59b4a` | ZIP SHA-256 `5be43559f608e53008b6ab742bcb11acfa1f97fc0e24d42e6b36745e49f94f7a` | BSD-3-Clause license and compiled sources audited | Yes |
| Spleen 8x16 | `57f9219328c9f5873085320fe8bc8f7dd34b8791` | BDF SHA-256 `b38b32a66920068965a3101f98071d310c5c74659fe86e55d346140770f8f6e8` | BSD-2-Clause notice packaged and audited | Yes |
| Shinonome 16-dot fonts | 0.9.11p1 | Archive SHA-256 `95663c95c92ba5765f63ccbdf033eb93b707be01812a989c548db943479c838f`; `shnmk16.bdf` `9965accd5bdbe03bf9395b8dd26dfa4465f4ffa6e9f447c5cb8258644fa1f468`; `shnm8x16r.bdf` `26eae5a2a057c5756b26f6343f235c0967996e6c1316eff38b94ccc31396d078` | Public domain; notice packaged | Yes |
| Android NDK LLVM runtime notice | NDK `28.2.13676358` | Toolchain `NOTICE` SHA-256 `f96f763beb66a7ba7a667647fc64c0226ace875e590c831fdd9579ec1c1d91e1` | Includes the LLVM exception and libc++/libc++abi notices for the statically linked runtime | Yes |

21/W archive: <https://drive.google.com/file/d/14_byhfNHKf06-nmC60svoGRehaMniL4D/view?usp=drive_link>. ymfm archive: <https://github.com/aaronsgiles/ymfm/archive/81aec25ccbb98f4873a255f7551ac4dadac59b4a.zip>. Shinonome archive: <http://openlab.ring.gr.jp/efont/dist/shinonome/shinonome-0.9.11p1.tar.bz2>.

Future upstream changes are not merged automatically. Changes needed for this project are reviewed and implemented in this repository with their provenance recorded.

The first-party `shared/` commit supplies the RetroArch Slang runtime. Its pinned librashader v0.11.0 snapshot, Cargo.lock, and 129 checked Rust source archives are recorded in [shared source provenance](../shared/docs/source-import.md). Kairo98 builds that runtime from source through the shared frontend module. The shared frontend also packages two individually reviewed presets from `libretro/slang-shaders` commit `e1d75632a205c70f14a4cc947c46d5abb7b3f7f1`; [the pinned shader snapshot](../shared/third_party/slang-shaders/README.md) lists their exact files, hashes, and licenses.

## Local changes

The local changes below are recorded in `tools/patches.py`, which `shared/tools/local_patches.py .` applies to a fresh snapshot and checks in CI (`--check`: undoing and redoing them must give back the committed tree). Change the snapshot only through it: add or edit a group there, then apply it with `--group`.

## CHD discs

Patch group `kairo98-chd` (Kairo98#127): `fdd/sxsicd.c` opens a `.chd` through the project-owned `diskimage/cd/kairo98_chd.c`, which lays out its tracks as `opencue` lays out a cue sheet's, from the shared CHD reader (`shared/native/chd`, libchdr). `sdl2/dosio.c`'s `file_open_rb` opens a CHD as the image it was made from (`kairo_chd_fopen`), so the existing sector and CD audio reads read it, and `file_getsize` measures a stream without a file descriptor by seeking.

## The PC boot test's Windows build

Patch group `kairo98-windows-host` (Kairo98#126): the shared PC boot test builds the core for Windows, where np2 takes the same POSIX paths it takes on Android (`android_host/compiler.h` undefines `WIN32` and supplies the few POSIX calls Windows lacks). Windows' `dirent` has no `d_type`, so `sdl2/dosio.c`'s `file_listnext` tells a folder by `stat` there.

## Local input observation patch

The vendored rev104 snapshot has two Kairo98-only, additive observation hooks. `bios/bios18.c` records BIOS keyboard waits, completed reads, and polls; `io/mouseif.c` records reads of the PC-98 bus mouse data port. The hooks call project-owned `android_host/input_telemetry.c` and do not branch on telemetry values or change guest-visible results. The Android build replaces the imported SDL2 mouse stub with project-owned `android_host/mousemng.c` to accept guest mouse movement and buttons. These changes are local to this repository; the original archive and its provenance above remain the reference snapshot.

## Android/Linux include portability

The imported `diskimage/fddfile.h` and `fdd/sxsicd.c` used `DiskImage/FD` and `DiskImage/CD` in quoted include paths while the actual directories are lowercase. Kairo98 changes those 11 include paths to `diskimage/fd` and `diskimage/cd` so the pinned snapshot builds on case-sensitive Linux CI runners. No code behavior changes.

## Portable IA-32 core

The Android build now compiles the pinned snapshot's portable `i386c/ia32` CPU core instead of its 286 core. The explicit source list includes the snapshot's disabled FPU, MMX, and SSE stubs, but excludes the DOSBox FPU implementations. Three local source corrections make that configuration compile: `i386c/cpumem.c` uses the non-PC-9821 memory handlers in its 32-bit table, `i386c/ia32/paging.c` removes trailing comment backslashes that accidentally continued preprocessor lines, and `i386c/ia32/instructions/sse2/sse2.c` supplies three undefined-instruction stubs in its disabled-SSE2 branch. The source archive above remains the provenance reference for all three files. The IA-32 source list is included in the current Android binary license audit.

## PC-9821 machine and graphics configuration

The Android core now enables the portable 21/W PC-9821, PEGC, large-memory,
15/31 kHz display, PC-9801-119, PC-9861K, IA-32 paging/reset, and BIOS I/O
features used by the desktop build. `io/pegc.c` is included in the explicit
source list. The pinned `mem/memvga.c` needs one local include of `pegc.h` to
compile its PEGC path on Android. These are project-local build and include
changes to the existing rev104 source; no new source archive was imported.
The Windows-only integrations and excluded fmgen code are not enabled.

## Local idle-loop correction

The project-owned idle detector in
`third_party/np21w/i386c/ia32/kairo98_idle.c` was corrected to skip only complete
loop periods and execute the residual slice normally. This preserves guest
state and instruction-cycle overshoot at event boundaries. Its header comment
was updated with the same rule. These are local changes to the existing
Android idle optimization; no new upstream snapshot or licensed component was
imported, and the existing source notices are retained.

## Save-state disk paths

`statsave.c` reopens each disk a save state names by the path the state recorded. A game's working copy is named by the game's path since v1.4.1 and was named by a hash of its key before (Kairo#70), so a state saved earlier names a file that is no longer there. Kairo98 passes each recorded path in `flagload_fdd` and `flagload_sxsi` through the shared frontend's `kairo_state_path` (`shared/frontend/src/main/cpp/kairo/state_paths.h`). While a state loads, it returns where the running session's disk with that recorded path is now, worked out by the frontend from each game's current and earlier names, and leaves every other path as it is. Nothing about it is stored in the state or its slot. This is a local change to the existing rev104 source; no new source archive was imported.

np2's path buffers are `MAX_PATH` long, which Kairo98's `android_host/compiler.h` sets to the system's `PATH_MAX` (Kairo98#138): rev104's 256 refused any disk whose working copy path was longer. rev104 wrote each disk path record as that buffer's raw bytes, so the FDD and SXSI sections' records have their own version, `STATPATH_VER` in `statsave.c`. Version 0 is rev104's 256-byte record, which a state saved before this change holds and `statflag_readpath` still reads; version 1 holds a path of any length, as its byte count and then its bytes.

## Media activity

`fdd/sxsi.c` (`sxsi_read`, `sxsi_write`) and `cbus/atapicmd.c` (the Mode 1 raw read) call project-owned `kairo98_media_activity` (`android_host/machine.c`) before each hard disk or CD data read or write. The Android build's `android_host/sysmng.h` also maps np2's floppy access lamp, `sysmng_fddaccess`, to it. A frame in which the guest read or wrote its media runs flat out (Kairo#82); CD audio playback does not count. The hooks only count and do not change what the guest reads or writes.

## Repeatable calendar

`sdl2/timemng.c` gains `kairo98_fixed_time` (Kairo98#136): when it is 0 or more, `timemng_gettime` returns that time (UTC) instead of the host's local time. `pc98_core.cpp` sets it to 1993-01-01 00:00:00 for a run that must repeat exactly (`kairo::Launch::repeatable`, the shared tests) and to -1 otherwise, before the machine resets; np2's virtual calendar starts there and runs on emulated time as before, so a test reading the clock (MS-DOS `TIME`) repeats exactly. The app keeps the host's time.
