#!/bin/sh
# Build only the C contract tests. Each original main keeps its return semantics.
set -eu
cd /out
cat > runner.c <<'C'
#include <stdio.h>
#include <psp2/kernel/processmgr.h>
int main(void) {
    FILE *fp = fopen("ux0:data/vitalab-results.txt", "w");
    if (!fp) return 2;
C
for path in /loader/tests/test_*.c /audio/test_*.c; do
    name=$(basename "$path" .c)
    arm-vita-eabi-gcc -O3 -ffast-math -std=c11 -Wall -Wextra -Werror -c "$path" -o "$name.o"
    arm-vita-eabi-objcopy --redefine-sym "main=$name" "$name.o"
    cat >> runner.c <<C
    extern int $name(void);
    fprintf(fp, "START $name\\n");
    fflush(fp);
    if ($name() != 0) return 3;
    fprintf(fp, "PASS $name\\n");
C
done
if [ "${CHECK_BINDINGS:-0}" = 1 ]; then
    arm-vita-eabi-gcc -O3 -ffast-math -std=c11 -Wall -Wextra -Werror -I/loader/lib -c /loader/tests/binding_check.c -o test_bindings.o
    cat >> runner.c <<'C'
    extern int binding_check(FILE *);
    fputs("START binding_check\n",fp);
    fflush(fp);
    if (binding_check(fp)) { fclose(fp); return 4; }
    fputs("PASS binding_check\n",fp);
C
fi
cat >> runner.c <<'C'
    fputs("ALL OK\n", fp);
    fclose(fp);
    sceKernelExitProcess(0);
    return 0;
}
C
arm-vita-eabi-gcc -O2 -o runner.elf runner.c test_*.o -lz -lSceCtrl_stub -lpthread -lm
vita-elf-create runner.elf runner.velf
vita-make-fself -s runner.velf eboot.bin
vita-mksfoex -s TITLE_ID=VLABTEST1 "VitaLab Tests" param.sfo
