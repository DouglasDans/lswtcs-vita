#include <assert.h>
#include "../source/expanded_scripts.h"

int main(void) {
    char input[2222]={0};
    assert(!expanded_script(NULL,2222).bytes);
    assert(!expanded_script(input,2221).bytes);
    assert(!expanded_script(input,994).bytes);
    assert(!expanded_script(input,2222).bytes);
    char output[32]={0};
    ScriptEdit invalid={4,3,"test"};
    assert(!expand_into(output,sizeof output,input,6,&invalid,1));
    ScriptEdit edits[]={{1,1,"12"},{3,0,"345"}};
    assert(!expand_into(output,6,"abc",3,edits,2));
    assert(expand_into(output,7,"abc",3,edits,2));
    assert(!memcmp(output,"a12c345",7));
}
