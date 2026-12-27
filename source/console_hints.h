#pragma once
#include "face_icons.h"
#include <stdint.h>
#include <string.h>
#include <strings.h>

// The main Android table in 2.0.2.02 has 1,805 slots. Other tables and
// unrecognized locales must not be rewritten.
typedef struct {
    const char *file, *square, *triangle, *move, *move_jump, *move_shoot, *fire, *green, *blaster;
} HintLanguage;

static const HintLanguage hint_languages[] = {
    {"english.txt", "Square", "Triangle", "Move with the left stick.",
     "Move with the left stick and press [JUMP] to jump.", "Steer with the left stick and fire with [ACTION].",
     "Press [ACTION] to fire.", "Press [JUMP] to jump at a green marker.",
     "Press [ACTION] to dodge or deflect blaster bolts."},
    {"french.txt", "Carré", "Triangle", "Déplace-toi avec le joystick gauche.",
     "Utilise le joystick gauche et appuie sur [JUMP] pour sauter.", "Dirige-toi avec le joystick gauche et tire avec [ACTION].",
     "Appuie sur [ACTION] pour tirer.", "Appuie sur [JUMP] au repère vert pour sauter.",
     "Appuie sur [ACTION] pour esquiver ou dévier un tir de blaster."},
    {"italian.txt", "Quadrato", "Triangolo", "Muoviti con la levetta sinistra.",
     "Muoviti con la levetta sinistra e premi [JUMP] per saltare.", "Guida con la levetta sinistra e spara con [ACTION].",
     "Premi [ACTION] per sparare.", "Premi [JUMP] sul segnale verde per saltare.",
     "Premi [ACTION] per schivare o deflettere i colpi di blaster."},
    {"german.txt", "Quadrat", "Dreieck", "Bewege dich mit dem linken Stick.",
     "Bewege dich mit dem linken Stick und springe mit [JUMP].", "Steuere mit dem linken Stick und feuere mit [ACTION].",
     "Drücke [ACTION] zum Feuern.", "Drücke an der grünen Markierung [JUMP] zum Springen.",
     "Mit [ACTION] kannst du Blasterschüssen ausweichen oder sie ablenken."},
    {"spanish.txt", "Cuadrado", "Triángulo", "Muévete con el joystick izquierdo.",
     "Muévete con el joystick izquierdo y pulsa [JUMP] para saltar.", "Usa el joystick izquierdo para dirigir y [ACTION] para disparar.",
     "Pulsa [ACTION] para disparar.", "Pulsa [JUMP] en la marca verde para saltar.",
     "Pulsa [ACTION] para esquivar o desviar disparos de bláster."},
    {"danish.txt", "Firkant", "Trekant", "Brug den venstre pind til at bevæge dig.",
     "Brug den venstre pind, og tryk på [JUMP] for at hoppe.", "Styr med den venstre pind, og skyd med [ACTION].",
     "Tryk på [ACTION] for at skyde.", "Tryk på [JUMP] ved det grønne mærke for at hoppe.",
     "Tryk på [ACTION] for at undvige eller aflede laserstrålerne."},
};

enum { MOVE_HINT = 1, MOVE_JUMP_HINT, DRIVE_HINT, FIRE_HINT, GREEN_HINT };
typedef struct { uint16_t target, source; } HintPair;
// Reuse native translations for the same actions, without changing assets or saves.
static const HintPair hint_pairs[] = {
    {360,746}, {374,604}, {375,601}, {377,650}, {378,651}, {379,606},
    {1500,613}, {1502,1501}, {1503,610}, {1506,1505}, {1507,616},
    {1508,605}, {1509,611}, {1510,607}, {1511,608}, {1512,609},
    {1519,1518}, {1520,654}, {1521,MOVE_HINT}, {1522,MOVE_JUMP_HINT}, {1523,MOVE_HINT},
    {1524,602}, {1525,600}, {1526,603}, {1540,632}, {1541,632},
    {1542,632}, {1543,632}, {1545,1544}, {1547,1546}, {1549,1548},
    {1553,631}, {1556,DRIVE_HINT}, {1557,FIRE_HINT}, {1558,649},
    {1560,1559}, {1566,696}, {1568,GREEN_HINT},
    // Free Play restrictions with standalone console translations.
    {1565,643}, {1571,619},
    // Type 5 completes 1575. Use the localized Stormtrooper instruction
    // with its physical button. Type 6 needs its own Bounty Hunter text.
    {1575,612}, {1576,1576}, {1577,632},
    // The Android controller variants are also used on some levels.
    {1501,1501}, {1505,1505}, {1544,1544}, {1546,1546}, {1548,1548}, {1559,1559}
};
#define HINT_PAIRS (sizeof hint_pairs / sizeof hint_pairs[0])
static const unsigned ability_ids[] = {1570,1572,1573};
enum { ABILITY_COUNT = sizeof ability_ids / sizeof ability_ids[0] };
#define HINT_COUNT (HINT_PAIRS + ABILITY_COUNT)
#define HINT_CAPACITY 256

static inline int format_hint(char *out, const char *src, const HintLanguage *lang) {
    const struct { const char *token, *label; } buttons[] = {
        {"[TOGGLELEFT]",shoulder_label(true)}, {"[TOGGLERIGHT]",shoulder_label(false)}, {"[SPECIAL]",circle_label()},
        {"[ACTION]",square_label(lang->square)}, {"[SQUARE]",square_label(lang->square)}, {"[S]",square_label(lang->square)},
        {"[TAG]",triangle_label(lang->triangle)}, {"[T]",triangle_label(lang->triangle)},
        {"[JUMP]",cross_label()}, {"[X]",cross_label()}, {"[O]",circle_label()}
    };
    if (!src || !*src || strchr(src, '%')) return 0;
    size_t used = 0;
    while (*src) {
        if (*src != '[') {
            if (used >= HINT_CAPACITY - 1) return 0;
            out[used++] = *src++;
            continue;
        }
        size_t i;
        for (i = 0; i < sizeof buttons / sizeof buttons[0]; ++i) {
            size_t len = strlen(buttons[i].token);
            if (strncmp(src, buttons[i].token, len)) continue;
            size_t n = strlen(buttons[i].label);
            if (used + n >= HINT_CAPACITY) return 0;
            memcpy(out + used, buttons[i].label, n);
            used += n;
            src += len;
            break;
        }
        if (i == sizeof buttons / sizeof buttons[0]) return 0;
    }
    out[used] = 0;
    return 1;
}

// JumpCode completes the two moves separately. The first prompt can also
// appear for a character without double jump. Keep the full translation
// for slot 632 and only split its formatted copies for the two triggers.
static inline void select_jump_sentence(char *label, unsigned target) {
    char *split = strstr(label, ". ");
    const char *button = cross_label();
    const char *first = strstr(label, button);
    if (!split || !first || first >= split || !strstr(split + 2, button) ||
        strstr(split + 2, ". ")) return;
    switch (target) {
        case 1540: case 1541:
            split[1] = 0;
            break;
        case 1542: case 1543: case 1577:
            memmove(label, split + 2, strlen(split + 2) + 1);
            break;
    }
}

// Teleport_UpdateHints and GizPanel_UpdateHint show these in Free Play
// when the required ability is unavailable. Keep the specific requirement,
// not the action prompt for a character the player cannot select.
static inline unsigned format_ability_hints(char **table) {
    const unsigned *ids = ability_ids;
    enum { count = ABILITY_COUNT };
    static char labels[count][HINT_CAPACITY];
    size_t lengths[count];
    const char *shop = NULL;
    for (unsigned i = 0; i < count; ++i) {
        const char *src = table[ids[i]];
        if (!src || strchr(src,'%') || strchr(src,'[')) return 0;
        const char *split = strstr(src,". ");
        if (!split || split == src || !split[2] || strstr(split+2,". ")) return 0;
        // All six locales repeat the same shop sentence across this trio.
        if (shop && strcmp(shop,split+2)) return 0;
        shop = split+2;
        lengths[i] = (size_t)(split-src)+1;
        if (lengths[i] >= HINT_CAPACITY) return 0;
    }
    for (unsigned i = 0; i < count; ++i) {
        memcpy(labels[i],table[ids[i]],lengths[i]);
        labels[i][lengths[i]] = 0;
        table[ids[i]] = labels[i];
    }
    return count;
}

// Only apply edits shared by the PS3 and Xbox 360 catalogs, before both
// control columns consume the translated button tokens.
static inline void console_hint_wording(const char *file, char **table) {
    static const struct {
        const char *language;
        unsigned id;
        const char *from, *to;
    } edits[] = {
        {"english.txt",617,"some areas.","these areas."},
        {"english.txt",618,"some areas.","these areas."},
        {"spanish.txt",609,"cazarrecompensas","cazadores de recompensas"},
        {"spanish.txt",618,"cazarrecompensas","cazadores de recompensas"},
        {"german.txt",617,"Bereichen wie diesem.","diesen Bereichen."},
        {"german.txt",618,"Bereichen wie diesem.","diesen Bereichen."},
        {"german.txt",696,"Drück [O],","[O] drücken,"},
        {"danish.txt",601,"LEGO-objekter","LEGO objekter"},
        {"danish.txt",617,"få adgang til","kommer ind på"},
        {"danish.txt",643,"dusørjægeres","Bounty Hunter"},
        {"danish.txt",696,"dusørjæger.","Bounty Hunter"}
    };
    static char text[sizeof edits / sizeof edits[0]][HINT_CAPACITY];
    for (size_t i=0; i<sizeof edits / sizeof edits[0]; ++i) {
        if (strcmp(file,edits[i].language)) continue;
        unsigned id=edits[i].id;
        const char *src=table[id];
        if (!src || src==text[i] || strchr(src,'%')) continue;
        const char *match=strstr(src,edits[i].from);
        if (!match) continue;
        const char *suffix=match+strlen(edits[i].from);
        size_t prefix=match-src, replacement=strlen(edits[i].to), tail=strlen(suffix)+1;
        if (prefix+replacement+tail>sizeof text[i]) continue;
        memcpy(text[i],src,prefix);
        memcpy(text[i]+prefix,edits[i].to,replacement);
        memcpy(text[i]+prefix+replacement,suffix,tail);
        table[id]=text[i];
    }
}

static inline unsigned apply_console_hints(const char *path, char **table, int count) {
    if (!path || !table || count != 1805 || !table[360] || !table[746]) return 0;
    const char *file = path;
    for (const char *s = path; *s; ++s) if (*s == '/' || *s == '\\') file = s + 1;
    const HintLanguage *lang = NULL;
    for (size_t i = 0; i < sizeof hint_languages / sizeof hint_languages[0]; ++i)
        if (!strcasecmp(file, hint_languages[i].file)) lang = &hint_languages[i];
    if (!lang) return 0;
    console_hint_wording(lang->file,table);
    static char labels[HINT_PAIRS][HINT_CAPACITY];
    const char *custom[] = {NULL, lang->move, lang->move_jump, lang->move_shoot, lang->fire, lang->green};
    // Negotiations C triggers only 613. The console teaches both defenses
    // there. Keep both Android trigger IDs and their completion state.
    static char blaster[HINT_CAPACITY];
    if (table[613] && table[1501] && strstr(table[613],"[ACTION]") &&
        strstr(table[1501],"[ACTION]") && !strchr(table[613],'%') &&
        !strchr(table[1501],'%') && strlen(lang->blaster)<sizeof blaster) {
        strcpy(blaster,lang->blaster);
        table[613]=table[1501]=blaster;
    }
    unsigned changed = format_ability_hints(table);
    for (size_t i = 0; i < HINT_PAIRS; ++i) {
        HintPair pair = hint_pairs[i];
        if (!table[pair.target] || !*table[pair.target] || strchr(table[pair.target], '%')) continue;
        const char *source = pair.source <= GREEN_HINT ? custom[pair.source] : table[pair.source];
        // The console Jedi attack label is present in all six local tables.
        // Keep the native registered hint ID for availability and completion.
        if (pair.source == 1546 && table[630] && strstr(table[630],"[SQUARE]"))
            source = table[630];
        if (pair.source == 1544 && !strcmp(lang->file, "french.txt"))
            source = "Saute puis appuie sur [ACTION] pour attaquer en avant.";
        if (pair.source == 1505 && !strcmp(lang->file, "italian.txt"))
            source = "Tieni premuto [SPECIAL] per attivare una bomba intelligente.";
        if (pair.source == 1505 && !strcmp(lang->file, "spanish.txt"))
            source = "Mantén pulsado [SPECIAL] para activar una bomba inteligente.";
        // Lever_MoveCode completes 1548. Both input columns can use the
        // console instruction without changing the registered hint.
        if (pair.source == 1548 && table[656] && strstr(table[656],"[O]") && !strchr(table[656],'%'))
            source = table[656];
        else if (pair.source == 1548 && !strcmp(lang->file, "danish.txt"))
            source = "Tryk på [SPECIAL] ved et håndtag. Droider kan ikke bruge det.";
        // Both HatMachine types use Special. Only type 5 has a translated
        // button prompt. Keep type 6's native wording and completion ID.
        if (pair.target == 1576) {
            const char *button = circle_label();
            size_t n = strlen(button);
            if (source == labels[i]) {
                if (!strncmp(source,button,n)) continue;
                const char *space = strchr(source,' ');
                if (!space) continue;
                source = space + 1;
            }
            size_t len = strlen(source);
            if (len >= HINT_CAPACITY - n - 1 || strchr(source,'[')) continue;
            memmove(labels[i]+n+1,source,len+1);
            memcpy(labels[i],button,n);
            labels[i][n]=' ';
            table[pair.target]=labels[i];
            ++changed;
            continue;
        }
        if (source == labels[i]) continue;
        if (format_hint(labels[i], source, lang)) {
            if (pair.source == 632) select_jump_sentence(labels[i],pair.target);
            table[pair.target] = labels[i];
            ++changed;
        }
    }
    return changed;
}

// The engine selects the primary column when a physical controller is
// connected. Format its tags after the mobile overrides have consumed them.
static inline unsigned format_primary_hints(const char *path, char **table, int count) {
    static const unsigned ids[] = {600,601,602,603,604,605,606,607,608,609,610,611,613,616,
                                   630,631,632,649,650,651,654,696,1518};
    static char formatted[sizeof ids / sizeof ids[0]][HINT_CAPACITY];
    if (!path || !table || count != 1805 || !table[360] || !table[746]) return 0;
    const char *name = path;
    for (const char *p = path; *p; ++p) if (*p == '/' || *p == '\\') name = p + 1;
    const HintLanguage *lang = NULL;
    for (size_t i=0; i<sizeof hint_languages / sizeof hint_languages[0]; ++i)
        if (!strcasecmp(name,hint_languages[i].file)) lang = &hint_languages[i];
    if (!lang) return 0;
    unsigned changed = 0;
    for (size_t i=0; i<sizeof ids / sizeof ids[0]; ++i) {
        unsigned id = ids[i];
        if (table[id] && table[id] != formatted[i] && strchr(table[id],'[') &&
            format_hint(formatted[i],table[id],lang)) {
            table[id] = formatted[i];
            ++changed;
        }
    }
    return changed;
}
