#pragma once
#include "button_colors.h"
#include "face_icons.h"

// The text routines send a whole run of encoded glyphs to PrintW. Let the
// game own kerning, line breaking, scale, shadows and the display list.
typedef uintptr_t (*FontPrint)(const unsigned char *,const uint16_t *);
static struct {
    FontPrint print;
    uintptr_t base;
    unsigned char ***list, ***stream, **count_at;
    const int *half_rgb;
    const unsigned char *overbright;
} button_draw;

static inline bool button_atlas(const unsigned char *font) {
    if (!font || pack_word(font+12)<7) return false;
    const float *metrics;
    memcpy(&metrics,font+52,sizeof metrics);
    // Verify the button cells in the active font too. A different font
    // can use the same numeric glyph IDs for ordinary letters.
    return metrics && metrics[3]==454 && metrics[6]==453 &&
           metrics[9]==115 && metrics[10]==96 && metrics[12]==159 &&
           metrics[15]==207 && metrics[18]==257 && metrics[19]==96;
}

static __attribute__((noinline)) uintptr_t button_print(const unsigned char *font,
                                                         const uint16_t *codes) {
    uintptr_t site=(uintptr_t)__builtin_return_address(0)-button_draw.base;
    if (!face_font_ready || !codes || !*codes ||
        (site!=0x3f4318 && site!=0x3f4594 && site!=0x3f4720 && site!=0x3fe344) ||
        !button_atlas(font)) return button_draw.print(font,codes);

    unsigned char **list=*button_draw.list;
    unsigned char *begin=list?*list:NULL;
    uintptr_t result=button_draw.print(font,codes);
    if (!begin || list!=*button_draw.list || list!=*button_draw.stream) return result;
    // Render-state commands can precede the text in this allocation. Use
    // the native count field to find the newly completed primitive only.
    unsigned char *count=*button_draw.count_at;
    uintptr_t first=(uintptr_t)begin, at=(uintptr_t)count, end=(uintptr_t)*list;
    if (at>=first && at-first>=10 && end>=at && end-at>=6)
        tint_buttons(count,*list,codes,*button_draw.half_rgb!=0,*button_draw.overbright!=0);
    return result;
}

static void (*native_encode)(const unsigned char *,uint16_t *,const unsigned char *);

static void encode_buttons(const unsigned char *source,uint16_t *codes,const unsigned char *font) {
    native_encode(source,codes,font);
    if (face_font_ready && codes && !atomic_load_explicit(&shoulder_font_ready,memory_order_relaxed) &&
        button_atlas(font)) resolve_shoulders(codes);
}

static void install_button_colors(so_module *module) {
    uintptr_t base=module->text_base;
    uintptr_t print=so_symbol(module,"NuQFntPrintW");
    uintptr_t *slot=hud_slot(module,print);
    uintptr_t list=so_symbol(module,"display_list_buffer");
    uintptr_t stream=so_symbol(module,"g_NuPrim_StreamBufferPtr");
    uintptr_t half=so_symbol(module,"apitext_half_rgb");
    uintptr_t bright=so_symbol(module,"g_NuPrim_NeedsOverbrightening");
    if (!slot || print!=base+0x53a740 || list!=base+0x865030 || stream!=base+0xa7a280 ||
        half!=base+0x655ee4 || bright!=base+0xa7a288 ||
        so_symbol(module,"NuPrim2DEnd")!=base+0x56e72c ||
        pack_word((void *)(base+0x56e514))!=0xe481400au ||
        pack_word((void *)(base+0x56e588))!=0x0050bda0u ||
        pack_word((void *)(base+0x56e754))!=0x0050bb94u ||
        pack_word((void *)(base+0x538b60))!=0xe580200cu ||
        pack_word((void *)(base+0x56e7f8))!=0xe2800018u) return;
    button_draw.print=(FontPrint)print;
    button_draw.base=base;
    button_draw.list=(void *)list;
    button_draw.stream=(void *)stream;
    button_draw.count_at=(void *)(base+0xa7a2d8);
    button_draw.half_rgb=(void *)half;
    button_draw.overbright=(void *)bright;
    *slot=(uintptr_t)button_print;
    uintptr_t encode=so_symbol(module,"_Z22Text3DStringEncodeFontPhPtPv");
    uintptr_t *encoder=hud_slot(module,encode);
    if (encoder && encode==base+0x3fd5d4 &&
        pack_word((void *)(base+0x3fd6d0))==0xe1c400b0u) {
        native_encode=(void *)encode;
        *encoder=(uintptr_t)encode_buttons;
        deferred_shoulders=true;
    }
}
