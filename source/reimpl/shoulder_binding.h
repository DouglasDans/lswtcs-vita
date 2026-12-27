#pragma once
#include <stddef.h>
#include <stdbool.h>

// Pbuffer binds only update the loader's thread-local texture slots.
// During the game's GL critical section, query the target on the current
// VitaGL unit and restore its previous binding before any allocation.
// Subimages are then sent by explicit texture ID.
static inline bool shoulder_storage(GLuint texture,bool pbuffer) {
    if (!texture) return false;
    GLint bound=0,row=0;
    glGetIntegerv(GL_TEXTURE_BINDING_2D,&bound);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH,&row);
    if (row) return false;
    if ((GLuint)bound==texture) return vglGetTexDataPointer(GL_TEXTURE_2D)!=NULL;
    if (!pbuffer) return false;
    glBindTexture(GL_TEXTURE_2D,texture);
    GLint current=0;
    glGetIntegerv(GL_TEXTURE_BINDING_2D,&current);
    bool valid=(GLuint)current==texture && vglGetTexDataPointer(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,(GLuint)bound);
    return valid;
}
