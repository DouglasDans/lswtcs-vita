#pragma once
#include <stdbool.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>

// The game's main font maps these UTF-8 codes to glyphs 4, 3, 5 and 6.
// Only enable this mapping for the verified table and DDS header.
#define FACE_CROSS    "\xc3\xbd"
#define FACE_CIRCLE   "\xc3\xbe"
#define FACE_SQUARE   "\xc3\xbb"
#define FACE_TRIANGLE "\xc3\xbf"
static bool face_font_ready;
static atomic_bool shoulder_font_ready;
static bool deferred_shoulders;

// Resolve only the temporary, zero-terminated main-font run. Both width
// measurement and drawing see the same glyphs. Never retain a table pointer.
static inline void resolve_shoulders(uint16_t *codes) {
    if (atomic_load_explicit(&shoulder_font_ready,memory_order_relaxed)) return;
    for (; *codes; ++codes) {
        if (*codes==2) *codes='L';
        else if (*codes==1) *codes='R';
    }
}

// The main font maps U+00B6 to cell 2 (left) and U+007C to cell 1 (right).
static inline const char *shoulder_label(bool left) {
    if (!face_font_ready || (!deferred_shoulders && !atomic_load_explicit(&shoulder_font_ready,memory_order_relaxed)))
        return left?"L":"R";
    return left?"\xc2\xb6":"|";
}

static inline bool matches_face_font(const unsigned char *data, size_t n) {
    if (!data || n!=4096) return false;
    uint32_t hash=2166136261u;
    for (size_t i=0;i<n;++i) hash=(hash^data[i])*16777619u;
    return hash==0xa1275f9cu;
}

static inline bool check_face_font(const char *path) {
    FILE *asset=fopen(path,"rb");
    if (!asset) return false;
    unsigned char header[4096];
    bool ok=fseek(asset,84269312,SEEK_SET)==0 &&
        fread(header,1,sizeof header,asset)==sizeof header &&
        matches_face_font(header,sizeof header);
    fclose(asset);
    return ok;
}

static inline const char *cross_label(void) { return face_font_ready ? FACE_CROSS : "X"; }
static inline const char *circle_label(void) { return face_font_ready ? FACE_CIRCLE : "O"; }
static inline const char *triangle_label(const char *word) { return face_font_ready ? FACE_TRIANGLE : word; }
static inline const char *square_label(const char *word) { return face_font_ready ? FACE_SQUARE : word; }
