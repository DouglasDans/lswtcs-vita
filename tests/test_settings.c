#define DATA_PATH "unused/"
#include "../source/utils/settings.c"
#include <assert.h>
int main(void) {
    settings_reset();
    read_setting("setting_patchControls 0\r\n");
    assert(!setting_patchControls);
    read_setting("setting_patchControls 1junk");
    read_setting("setting_patchControls");
    read_setting("setting_patchControls 9999999999999999999999999");
    read_setting("this_unrecognized_setting_is_longer_than_thirty_characters 1");
    assert(!setting_patchControls && !setting_openWebBrowser);
    read_setting(" setting_patchControls\t1\n");
    assert(setting_patchControls);
    read_setting("setting_openWebBrowser 1");
    assert(setting_openWebBrowser);
}
