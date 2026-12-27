#pragma once
#include "language_input.h"
#include "language_focus.h"
#include "language_preference.h"
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/clib.h>
#include <stddef.h>

// Android 2.0.2.02. The engine owns the language list and its cursor bounds.
typedef struct {
    unsigned char reserved[52];
    int selected;
    unsigned char unused[44];
    int accepted;
    int cancelled;
} LanguageMenu;
_Static_assert(offsetof(LanguageMenu, accepted) == 100, "Language menu ABI");
typedef void (*MenuUpdate)(LanguageMenu *);
typedef struct {
    int id;
    uintptr_t init, draw;
    MenuUpdate update;
    uintptr_t extra[3];
} MenuEntry;
_Static_assert(sizeof(MenuEntry) == 28, "GameMenuInfo ABI");

static MenuUpdate original_language;
static const int *language_count;
static LanguageInput lang_input;
static unsigned trace_lines;
static const LanguageEntry *const *language_list;
static int (*device_language)(void);
static uintptr_t startup_language_site;
static bool manual_language;
#define LANGUAGE_FILE DATA_PATH "vitalab-language.txt"

static int read_language(void) {
    int fd=sceIoOpen(LANGUAGE_FILE,SCE_O_RDONLY,0);
    if (fd<0) return 0;
    char text[3];
    int n=sceIoRead(fd,text,sizeof text);
    sceIoClose(fd);
    return language_preference(text,n);
}

static void remember_language(int index) {
    if (!language_list || !*language_list || *language_count!=6 || (unsigned)index>=6) return;
    int id=(*language_list)[index].id;
    if (!supported_language(id) || read_language()==id) return;
    char text[]={(char)('0'+id),'\n'};
    int fd=sceIoOpen(LANGUAGE_FILE,SCE_O_WRONLY|SCE_O_CREAT|SCE_O_TRUNC,0777);
    if (fd<0) return;
    int written=sceIoWrite(fd,text,sizeof text);
    sceIoClose(fd);
    if (written!=sizeof text) sceClibPrintf("Language preference not saved.\n");
}

// Resolve only LoadPerm's first query. Let it validate the ID, set the text
// language and synchronize with the font loader using its native path.
static __attribute__((noinline)) int console_device_language(void) {
    int native=device_language();
    if ((uintptr_t)__builtin_return_address(0)!=startup_language_site) return native;
    SceCtrlData pad={0};
    bool select=sceCtrlPeekBufferPositive(0,&pad,1)>0 && (pad.buttons&SCE_CTRL_SELECT);
    int id=startup_language(*language_list,*language_count,native,read_language(),select);
    manual_language=select && id==-1;
    return id;
}

static void lang_log(const char *event, int rc, int index, unsigned keys) {
#ifndef DEBUG_SOLOADER
    (void)event; (void)rc; (void)index; (void)keys;
#else
    if (trace_lines >= 20) return;
    int fd = sceIoOpen(DATA_PATH "language-input.log", SCE_O_WRONLY | SCE_O_CREAT |
                      (trace_lines ? SCE_O_APPEND : SCE_O_TRUNC), 0600);
    if (fd < 0) return;
    char line[96];
    int len = sceClibSnprintf(line, sizeof line, "%s rc=%d index=%d keys=%u\n", event, rc, index, keys);
    if (len > 0 && len < (int)sizeof line) sceIoWrite(fd, line, len);
    sceIoClose(fd);
    ++trace_lines;
#endif
}

static void update_language(LanguageMenu *menu) {
    SceCtrlData pad = {0};
    int rc = sceCtrlPeekBufferPositive(0, &pad, 1);
    if (rc > 0) {
        unsigned keys = 0;
        if ((pad.buttons & SCE_CTRL_UP) || pad.ly < 60) keys |= LANG_UP;
        if ((pad.buttons & SCE_CTRL_DOWN) || pad.ly > 196) keys |= LANG_DOWN;
        if (pad.buttons & SCE_CTRL_CROSS) keys |= LANG_OK;
        bool report = !lang_input.ready || keys != lang_input.previous;
        int index = language_step(&lang_input, *language_count, keys, menu->selected);
        if (index >= 0) {
            if (index!=menu->selected) {
                if (!menu->accepted && !menu->cancelled &&
                    language_sync_focus(menu,*language_count,menu->selected,index))
                    menu->selected=index;
                else
                    lang_input.index=menu->selected;
            }
            if (lang_input.confirm) menu->accepted = 1;
        }
        if (report) lang_log("language", rc, index, keys);
    } else if (trace_lines == 1) {
        lang_log("pad unavailable", rc, menu->selected, 0);
    }
    if (menu->accepted) {
        if (manual_language) remember_language(menu->selected);
        manual_language=false;
        lang_input = (LanguageInput){0};
    }
    original_language(menu);
}

static void install_language_input(so_module *module) {
    MenuEntry *entries = (MenuEntry *)so_symbol(module, "GameMenuInfo");
    language_count = (const int *)so_symbol(module, "LANGUAGECOUNT");
    if (!entries || !language_count || entries[7].id != 7 || !entries[7].update) {
        lang_log("unsupported menu", -1, -1, 0);
        return;
    }
    original_language = entries[7].update;
    entries[7].update = update_language;
    lang_log("installed", 0, 7, 0);
}
