#include <assert.h>
#include "../source/option_rows.h"

int main(void) {
    assert(replace_control_row(0x195f38, true));
    assert(!replace_control_row(0x195e88, true));
    assert(!replace_control_row(0x195f38, false));
    assert(volume_row(1, false, true));
    assert(!volume_row(0, false, true));
    assert(!volume_row(1, true, true));
    assert(!volume_row(1, false, false));
    assert(!volume_row(2, false, true));
}
