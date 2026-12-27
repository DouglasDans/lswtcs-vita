#include <assert.h>
#include "../source/utils/cg_translate.h"

int main(void) {
    char vs[]="attribute vec4 cg_Vertex;\r\nvarying vec4 cg_TexCoord1;\n"
        "float _TMP1;\nuniform highp vec4 scale;\n void main()\n{\n"
        "    gl_Position = cg_Vertex;\n    return;\n}\n";
    char out[1024], small[4], copy[sizeof vs];
    for (size_t n=0;n<=sizeof small;n++) {
        memcpy(copy,vs,sizeof vs);
        assert(!cg_translate(small,n,copy,false));
    }
    assert(cg_translate(out,sizeof out,vs,false));
    assert(strstr(out,"static float _TMP1;") && strstr(out,"uniform vec4 scale;"));
    assert(strstr(out,"vec4 out cg_TexCoord1 : TEXCOORD1,"));
    assert(strstr(out,"gl_PointSize = 1.0f;"));
    char fs[]="varying mediump vec4 cg_FrontColor;\n void main()\n{\n"
        "    if (a) { discard; }\n    cg_FragColor = texture(s, uv);\n    return;\n}\n";
    assert(cg_translate(out,sizeof out,fs,true));
    assert(strstr(out,"vec4 cg_FrontColor : COLOR,") && strstr(out,"discard;"));
    assert(strstr(out,"cg_FragColor = tex(s, uv);") && !strstr(out,"gl_PointSize"));
    char unknown[]="varying vec4 cg_TexCoord7;\n void main()\n{\n    return;\n}\n";
    assert(!cg_translate(out,sizeof out,unknown,true));
    char partial[]="varying vec4 cg_FrontColor;\n void main()\n{\n";
    assert(!cg_translate(out,sizeof out,partial,true));
    return 0;
}
