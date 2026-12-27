#include <assert.h>
#include "../source/language_input.h"
int main(void) {
    LanguageInput s = {0};
    assert(language_step(&s, 6, 0, 0) == 0);
    assert(language_step(&s, 6, 2, 0) == 1);
    assert(language_step(&s, 6, 2, 1) == 1);
    assert(language_step(&s, 6, 0, 1) == 1);
    assert(language_step(&s, 6, 1, 0) == 0); // already moved by the game
    language_step(&s, 6, 0, 0);
    assert(language_step(&s, 6, 1, 0) == 5);
    language_step(&s, 6, 0, 5);
    assert(language_step(&s, 6, 2, 5) == 0);
    assert(language_step(&s, 6, 4, 0) == 0 && s.confirm);
    language_step(&s, 6, 4, 0);
    assert(!s.confirm);
    assert(language_step(&s, 0, 0, 0) == -1);
    assert(language_step(&s, 6, 4, 6) == -1 && !s.confirm);
}
