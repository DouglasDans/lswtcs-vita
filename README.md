# VitaLab · LEGO Star Wars TCS for PS Vita

[Guia em português](README.pt-BR.md) · [Download 00.82](https://github.com/DouglasDans/lswtcs-vita/releases/tag/vitalab-00.82) · [Credits and licenses](NOTICE.md)

An unofficial ARMv7 loader for the **Android 2.0.2.02 (20202)** edition of LEGO Star Wars: The Complete Saga. The Vita runs the original Android library through a compatibility layer. The loader supplies physical controls, graphics, audio and targeted in-memory adjustments. Xbox 360 and PS3 editions informed the comparison work. No console disc or emulator is needed to play.

**Do not install the release input VPK directly.** It contains only the loader and its metadata. The preparation tool builds the installable VPK locally from your own files. There is no game download or FTP deployment in this tool.

## Players

1. Download the [preparation kit](https://github.com/DouglasDans/lswtcs-vita/releases/download/vitalab-00.82/VitaLab-00.82-kit.zip) and extract it. Open a terminal in the directory containing this README. Use Python 3.11 or newer. No pip packages or SDK are needed.
2. Obtain a compatible homebrew base VPK from [gm666q v0.1](https://github.com/gm666q/lswtcs-vita/releases/tag/v0.1) or [AJ170 0.04](https://github.com/AJ170/lswtcs-vita/releases/tag/0.04). An extracted LSWCS0000 folder containing the same resources works too. The tool takes only the verified LiveArea files and 412 GPU programs. It ignores the old executable.
3. Supply your own Android ARMv7 library and four archives. The library is in `lib/armeabi-v7a/libTTapp.so` in the matching APK or ABI split. Obtain the four data files from the installed game or its corresponding asset packs. See the [upstream setup notes](https://github.com/gm666q/lswtcs-vita#setup-instructions-for-players). Name the files exactly as below. The plural **Others.dat** is intentional.
4. Put those five files in a directory called `lswtcs` or a ZIP containing the files directly or inside `lswtcs/`. Run the command below, substituting local paths. On Windows use `py -3` in place of `python3`.

```sh
python3 tools/prepare.py --base /path/to/lswtcs.vpk --android /path/to/lswtcs.zip
```

The script verifies SHA-256 fingerprints, builds the shader bank and checks all 420 VPK entries. It creates a **private** output folder. Use `--out /new/path` for a different location. Existing output directories are rejected. Allow about 1.4 GB of free space for one copy of the data.

```text
dist/private-kit/
  Lego-Star-Wars-TCS-00.82.vpk
  ux0/data/lswtcs/
    libTTapp.so
    Audio.dat
    Levels.dat
    Others.dat
    Textures.dat
```

### On the Vita

- Use a homebrew-enabled Vita with VitaShell, [kubridge](https://github.com/bythos14/kubridge/releases) 0.3.1 or newer, and the runtime shader compiler `ur0:data/libshacccg.suprx`. Follow the upstream setup for [FdFix](https://github.com/TheOfficialFloW/FdFix/releases) if needed. Do not combine FdFix with rePatch. Restart after changing kernel plugins.
- Close the game. Back up `ux0:data/lswtcs/SavedGames/` and the previous VPK. Copy only the five files above to `ux0:data/lswtcs/`. Preserve existing saves and preferences.
- Copy the **generated** VPK to `ux0:data/` and install it in VitaShell. It uses title ID `LSWCS0000`. Update the existing bubble in place. Replacing only eboot.bin can leave the displayed version unchanged.
- Press START at the title screen. Hold SELECT while launching to choose a language, release SELECT, navigate and confirm with Cross. The six available languages are English, French, German, Italian, Spanish and Danish.

| Input | Action |
| --- | --- |
| Left stick / D-pad | Movement / navigation |
| Cross / Circle | Jump or confirm / special action or back |
| Square / Triangle | Attack / switch character |
| L / R | Cycle characters in Free Play |
| START | Start / pause |

### Scope and limitations

Changes include physical menu navigation, automatic hints, HUD and button glyphs, Free Play selection, sound effects after pause, resource loading, selected stage logic and collision profiles. Adjustments are made in memory. The original archives stay intact.

00.82 is a **test build**. Earlier builds were played on a physical Vita. Local tests for 00.82 include 132 component checks and isolated ARM replays. Full gameplay, frame pacing, audio and the revised Kamino and Palace Rescue surfaces need hardware validation. Some differences from consoles remain. If reporting a problem, include the game mode, level, action and what happened. Never attach game files or saves.

## Developers

Clone the source branch or use the source archive for this tag.

```sh
git clone --single-branch --branch vitalab https://github.com/DouglasDans/lswtcs-vita.git
cd lswtcs-vita
./build.sh Release
python3 tools/check_port.py
```

The build was tested on macOS with Git, patch, tar, Python 3.11+ and Docker supporting Linux ARM64. The first build needs network access for pinned dependencies. The compilation container runs offline. The host tests need a C compiler with sanitizers and zlib. The optional `--arm` check uses Vita3K on macOS. `--arm --bindings` also needs your matching library at `lswtcs/libTTapp.so`. The source ZIP does not contain precompiled binaries. The build produces `dist/VitaLab-00.82-loader.vpk` for the preparation command above.

The new source branch contains the runtime fixes and their build and test tools. The personal lab, research dumps, credentials, FTP configuration and private game archives are excluded. Only `dist/VitaLab-00.82-loader.vpk` is a release input. Keep `dist/private-kit/` local.
