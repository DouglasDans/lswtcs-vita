#!/bin/sh
set -eu
cd "$(dirname "$0")"
project=$PWD
sdk=$(cd sdk/softfp && pwd)
mode=${1:-Release}
case "$mode" in Debug|Release) ;; *) echo "Expected Debug or Release" >&2; exit 2;; esac
image=atamanenko/vitasdk-softfp@sha256:fa66f683d397885ffec3dcccf915ca977c19e20fc895c2d7e9ce25201c39ecdd

# Only pinned build dependencies are exported into the temporary loader.
mkdir -p .deps "build/$mode"
fetch() {
    repo=$1
    commit=$2
    dest=$3
    if [ ! -d "$dest/.git" ]; then
        git init -q "$dest"
        git -C "$dest" remote add origin "https://github.com/$repo.git"
    fi
    if ! git -C "$dest" cat-file -e "$commit^{commit}" 2>/dev/null; then
        git -C "$dest" fetch --depth=1 origin "$commit"
    fi
    git -C "$dest" checkout -q --detach "$commit"
    test -z "$(git -C "$dest" status --porcelain)"
}
base=467f19055c9add1225e897d4d18d923ed7d15d09
fetch DouglasDans/lswtcs-vita "$base" .deps/base
fetch v-atamanenko/FalsoJNI 9c0522dc7f27063da6a1f52948cbc5757eb1007a .deps/jni
fetch gm666q/opensles 05e195d7f9ac4c6575146187655553892ab6fc27 .deps/opensles
fetch Rinnegatamante/vitaGL 176a4a0157352dccaa63d6f4abe42f45048a2b0d .deps/vitaGL
audio=$(mktemp -d "$project/build/audio.XXXXXX")
trap 'rm -rf "$audio"' EXIT
git -C ".deps/opensles" archive 05e195d7f9ac4c6575146187655553892ab6fc27 libopensles include > "$audio/source.tar"
tar -xf "$audio/source.tar" -C "$audio"
(cd "$audio" && patch -s -p1 < "$sdk/opensles.patch")
(cd "$audio" && patch -s -p1 < "$sdk/voice.patch")
(cd "$audio" && patch -s -p1 < "$sdk/mix.patch")
(cd "$audio" && patch -s -p1 < "$sdk/clock.patch")
(cd "$audio" && patch -s -p1 < "$sdk/release.patch")
(cd "$audio" && patch -s -p1 < "$sdk/device.patch")
cp "$sdk/mip_reserve.h" "$sdk/mip.patch" "$audio/"
cp "$sdk/vita_device.c" "$audio/libopensles/Vita.c"
cp "$sdk/vita_output.h" "$sdk/release.h" "$sdk/play_clock.h" "$sdk/vita_mix.h" "$sdk/voice.h" "$sdk/pcm.h" "$audio/libopensles/"
mkdir -p "$audio/loader/lib"
cp -R CMakeLists.txt source "$audio/loader/"
cp -R lib/so_util .deps/base/lib/fios .deps/base/lib/kubridge .deps/base/lib/libc_bridge .deps/base/lib/sha1 .deps/base/lib/xxhash "$audio/loader/lib/"
git -C .deps/jni archive HEAD > "$audio/jni.tar"
mkdir "$audio/loader/lib/falso_jni"
tar -xf "$audio/jni.tar" -C "$audio/loader/lib/falso_jni"
docker run --rm --platform linux/arm64 --network none -e "MODE=$mode" \
    -v "$audio/loader:/src:ro" -v "$audio:/audio:ro" \
    -v "$project/.deps/vitaGL:/graphics:ro" -v "$sdk/compile.sh:/compile.sh:ro" -v "$project/build/$mode:/out" \
    "$image" sh /compile.sh

# The public input VPK contains only the executable and its metadata.
if [ "$mode" = Release ]; then
    mkdir -p dist
    docker run --rm --platform linux/arm64 --network none \
      -v "$project/build/Release:/build:ro" -v "$project/dist:/out" -w /out "$image" sh -ec '
      vita-mksfoex -s TITLE_ID=LSWCS0000 -s APP_VER=00.82 -d ATTRIBUTE2=12 "Lego Star Wars TCS" /tmp/param.sfo
      vita-pack-vpk -s /tmp/param.sfo -b /build/eboot.bin VitaLab-00.82-loader.vpk'
fi
