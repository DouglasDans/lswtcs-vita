#include <assert.h>
#include "../source/utils/program_uniforms.h"

int main(void) {
    ProgramUniforms a={0}, b={0};
    assert(uniform_lookup(&a,0)==-1);
    assert(uniform_index(&a,-1)==-1 && a.count==0);
    assert(uniform_index(&b,88)==0);
    for (int i=0; i<GLUTIL_MAX_UNIFORMS; ++i) {
        int token=-100-i;
        assert(uniform_index(&a,token)==i);
        assert(uniform_index(&a,token)==i);
        assert(uniform_lookup(&a,i)==token);
        assert((a.extra!=NULL)==(i>=LOCAL_UNIFORMS));
    }
    assert(uniform_index(&a,919)==-1);
    assert(uniform_lookup(&a,-1)==-1);
    assert(uniform_lookup(&a,GLUTIL_MAX_UNIFORMS)==-1);
    for (int i=0; i<GLUTIL_MAX_UNIFORMS; ++i)
        assert(uniform_lookup(&a,i)==-100-i);
    uniform_release(&a);
    assert(!a.extra && !a.count && uniform_lookup(&a,0)==-1);
    for (int i=0; i<2048; ++i) {
        assert(uniform_index(&a,100+i)==0);
        assert(uniform_lookup(&a,0)==100+i && uniform_lookup(&a,1)==-1);
        uniform_release(&a);
    }
    assert(uniform_lookup(&b,0)==88);
    uniform_release(&b);
    uniform_release(&b);
}
