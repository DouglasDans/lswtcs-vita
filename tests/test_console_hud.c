#include <assert.h>
#include "../source/console_hud.h"
int main(void) {
    assert(hide_mobile_prompt(">", true, false, 2));
    assert(hide_mobile_prompt("II", false, false, -1));
    assert(!hide_mobile_prompt("II", false, true, -1));
    assert(!hide_mobile_prompt("<<", true, false, 2));
    assert(!hide_mobile_prompt(">", false, false, 7));
    assert(!hide_mobile_prompt(">", true, false, 27));
    assert(!hide_mobile_prompt("III", false, false, -1));
    assert(!hide_mobile_prompt(NULL, false, false, -1));
    char label[] = "connected";
    assert(hide_connection_row(label, label, true, 2));
    assert(!hide_connection_row("options", label, true, 2));
    assert(!hide_connection_row(label, label, false, 2));
    assert(!hide_connection_row(label, label, true, 7));
}
