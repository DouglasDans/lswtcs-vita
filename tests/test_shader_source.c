#include <assert.h>
#include <string.h>
#include "../source/utils/shader_source.h"
#include "../source/utils/shader_alias.h"

int main(void) {
    static char data[SHADER_TEXT_CAPACITY+1];
    memset(data,'~',sizeof data);
    memcpy(data,"abc_envmap_samplerCube",23);
    assert(!shader_prepare_text(data,0x5bf14c,3));
    assert(!shader_prepare_text(data,0x5bf150,-1));
    assert(!shader_prepare_text(data,0x5bf150,0));
    assert(!shader_prepare_text(data,0x5bf150,SHADER_TEXT_CAPACITY));
    assert(!shader_prepare_text(NULL,0x5bf150,3));
    assert(strstr(data,"_envmap_samplerCube"));
    assert(shader_prepare_text(data,0x5bf150,3));
    assert(!strcmp(data,"abc") && data[4]=='e');
    assert(shader_prepare_text(data,0x5bf150,SHADER_TEXT_CAPACITY-1));
    assert(!data[SHADER_TEXT_CAPACITY-1] && data[SHADER_TEXT_CAPACITY]=='~');

    for (size_t i=0;i<sizeof shader_aliases/sizeof shader_aliases[0];++i) {
        const ShaderAlias *a=shader_aliases+i;
        if (i) assert(a[-1].source<a->source);
        assert(shader_program_key(a->source,a->bytes)==a->program);
        assert(shader_program_key(a->source,a->bytes+1)==a->source);
        assert(shader_program_key(a->program,a->bytes)==a->program);
    }
    assert(shader_program_key(0,1)==0);
    assert(shader_program_key(UINT64_MAX,666)==UINT64_MAX);
}
