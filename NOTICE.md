# Credits and redistribution

VitaLab is an unofficial community modification. The game, its artwork, trademarks and data belong to their respective owners. This project is independent of LEGO, Lucasfilm, Disney, Warner Bros., TT Games and Sony. Owning this repository does not grant rights to the game.

The loader is based on the [DouglasDans fork](https://github.com/DouglasDans/lswtcs-vita/tree/467f19055c9add1225e897d4d18d923ed7d15d09) of [gm666q/lswtcs-vita](https://github.com/gm666q/lswtcs-vita). The original credits include Andy Nguyen (TheFloW), Rinnegatamante, Volodymyr Atamanenko, Jan Smialkowski, GrapheneCt and contributors. See [LICENSE](LICENSE) and individual source notices. Retain these notices in distributions.

| Component | Source and notices |
| --- | --- |
| FalsoJNI | [Source](https://github.com/v-atamanenko/FalsoJNI/tree/9c0522dc7f27063da6a1f52948cbc5757eb1007a), [MIT](licenses/FalsoJNI.txt), [Unicode notice](licenses/Unicode.txt) |
| VitaGL | [Source](https://github.com/Rinnegatamante/vitaGL/tree/176a4a0157352dccaa63d6f4abe42f45048a2b0d), [LGPL](licenses/LGPL-3.0.txt), [GPL](licenses/GPL-3.0.txt). VitaLab changes mip allocation in sdk/softfp/mip.patch. |
| OpenSL ES | [Source](https://github.com/gm666q/opensles/tree/05e195d7f9ac4c6575146187655553892ab6fc27), [Apache 2.0](licenses/Apache-2.0.txt). VitaLab changes conversion, mixing, voice lifecycle, clocks and device handling in sdk/softfp. |
| xxHash | [BSD notice](licenses/xxHash.txt) |
| ARM ELF definitions | See the GNU C Library notice in lib/so_util/elf.h. |
| Other linked components | See build.sh, CMakeLists.txt, the pinned VitaSDK image and component-specific notices. |

For a source rebuild or relink, use the instructions in README.md. The build fetches pinned source revisions. To link a modified VitaGL, change its revision in build.sh to your commit and point the fetch at your fork, then rebuild. The supplied packaging verifier pins official build hashes. A developer who changes the binary must review and update its checksum for their own distribution.

No game APK, Android shared object, game data archives, console images, audio tracks, menu artwork, shader binaries or save data are bundled in the release input. The source includes compatibility code, binary layout descriptions, patch tables, script edits and localized UI strings. Only distribute files you are authorized to share. Do not redistribute the personal kit.
