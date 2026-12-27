#include <assert.h>
#include <stddef.h>
#include <stdbool.h>
typedef unsigned GLuint;
typedef int GLint;
enum { GL_TEXTURE_2D, GL_TEXTURE_BINDING_2D, GL_UNPACK_ROW_LENGTH };
static GLuint active,changes[4];
static int stride,binds;
static bool missing,refuse;
static void glGetIntegerv(int key,GLint *value) {
    *value=key==GL_TEXTURE_BINDING_2D?(int)active:stride;
}
static void glBindTexture(int target,GLuint texture) {
    assert(target==GL_TEXTURE_2D && binds<4);
    changes[binds++]=texture;
    if (!refuse) active=texture;
}
static void *vglGetTexDataPointer(int target) {
    assert(target==GL_TEXTURE_2D && active==7);
    return missing?NULL:&active;
}
#include "../source/reimpl/shoulder_binding.h"

int main(void) {
    active=5;
    assert(!shoulder_storage(7,false) && !binds);
    assert(shoulder_storage(7,true) && active==5 && binds==2);
    assert(changes[0]==7 && changes[1]==5);
    missing=true;
    assert(!shoulder_storage(7,true) && active==5 && binds==4);
    binds=0; missing=false; stride=1024;
    assert(!shoulder_storage(7,true) && active==5 && !binds);
    stride=0; refuse=true;
    assert(!shoulder_storage(7,true) && active==5 && binds==2);
    refuse=false; binds=0; active=7;
    assert(shoulder_storage(7,false) && !binds);
    active=0;
    assert(shoulder_storage(7,true) && !active && binds==2 && changes[1]==0);
    assert(!shoulder_storage(0,true));
}
