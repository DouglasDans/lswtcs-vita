#include <assert.h>
#include "../source/console_hud.h"

int main(void) {
    const int slots[] = {1000, 1008, 1012, 1013, 1016, 1017};
    for (unsigned i = 0; i < sizeof slots / sizeof *slots; ++i) {
        int menu = slots[i];
        assert(hide_dialog_arrow("<<", menu, true, false, false, true));
        assert(!hide_dialog_arrow("<<", menu, false, false, true, true));
        assert(!hide_dialog_arrow("<<", menu, true, true, true, true));
        assert(!hide_dialog_arrow("<<", menu, true, false, true, false));
        assert(!hide_dialog_arrow(">", menu, true, false, true, true));
    }
    assert(hide_dialog_arrow("<<", 3, true, false, true, false));
    assert(!hide_dialog_arrow("<<", 3, true, false, false, true));
    assert(!hide_dialog_arrow("<<", 3, false, false, true, true));
    assert(!hide_dialog_arrow("<<", 3, true, true, true, true));
    assert(!hide_dialog_arrow(NULL, 3, true, false, true, true));
    assert(!hide_dialog_arrow("II", 3, true, false, true, true));
    for (int menu = -1; menu <= 1018; ++menu) {
        if (menu == 3 || menu == 1000 || menu == 1008 || menu == 1012 ||
            menu == 1013 || menu == 1016 || menu == 1017) continue;
        assert(!hide_dialog_arrow("<<", menu, true, false, true, true));
    }
    return 0;
}
