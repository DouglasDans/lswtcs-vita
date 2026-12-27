#!/bin/sh
set -eu
cp -R /graphics /tmp/vitaGL
cp /audio/mip_reserve.h /tmp/vitaGL/source/utils/
(cd /tmp/vitaGL && patch -s -p1 < /audio/mip.patch)
make -C /tmp/vitaGL -j6 SOFTFP_ABI=1 HAVE_SBRK=1 NO_DEBUG=1 install
cp -R /audio /tmp/opensles
make -C /tmp/opensles/libopensles -j4 LSWTCS=1 install
cp /src/lib/kubridge/libkubridge_stub.a "$VITASDK/arm-vita-eabi/lib/"
cmake -S /src -B /out -DCMAKE_CXX_STANDARD_LIBRARIES="-lmpg123 -lmp3lame -lopus -lm" -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE="$MODE"
# Static OpenSLES is rebuilt in each container and is linked by name.
cmake --build /out --clean-first -j4 --target eboot.bin-self
test -s /out/eboot.bin
