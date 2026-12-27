#pragma once
#include <stdbool.h>
#include <string.h>

// Only used with the audited generated shaders, never arbitrary GLSL.
// Input is a private, writable, NUL-terminated copy. Output is separate.
typedef struct { char *at; size_t left; } CgWriter;
static inline bool cg_put(CgWriter *w,const char *s) {
    size_t n=strlen(s);
    if (n>=w->left) return false;
    memcpy(w->at,s,n+1);
    w->at+=n;
    w->left-=n;
    return true;
}

static inline bool cg_translate(char *dst,size_t size,char *src,bool pixel) {
    CgWriter out={dst,size};
    char *attrs[16], *vary[8];
    unsigned a=0,v=0;
    bool main_fn=false,done=false;
    if (!cg_put(&out,"#define fract(x) frac(x)\n#define inversesqrt(x) rsqrt(x)\n"
                "#define vec2 float2\n#define vec3 float3\n#define vec4 float4\n")) return false;
    if (pixel && !cg_put(&out,"#define cg_FragColor gl_FragColor\n#define cg_FragData1 gl_FragColor\n"
        "#define samplerCube samplerCUBE\n"
        "vec4 tex(sampler2D samp, vec2 s) { return tex2D(samp, s); }\n"
        "vec4 tex(samplerCube samp, vec3 s) { return texCUBE(samp, s); }\n")) return false;
    char *next;
    for (char *s=src;s;s=next) {
        next=strchr(s,'\n');
        if (next) *next++=0;
        size_t len=strlen(s);
        while (len && (s[len-1]=='\r' || s[len-1]==' ')) s[--len]=0;
        if (!len) continue;
        if (main_fn) {
            if (done) return !strcmp(s,"}") && cg_put(&out,"}\n");
            if (!strcmp(s,"    return;")) {
                done=true;
                if (!pixel && !cg_put(&out,"gl_PointSize = 1.0f;\n")) return false;
                continue;
            }
            char *call;
            while ((call=strstr(s,"texture("))) {
                *call=0;
                if (!cg_put(&out,s) || !cg_put(&out,"tex(")) return false;
                s=call+8;
            }
        } else if (!strcmp(s," void main()")) {
            if (!v || (pixel ? a!=0 : !a) || !cg_put(&out,"void main(\n")) return false;
            for (unsigned i=0;i<a;i++)
                if (!cg_put(&out,attrs[i]) || !cg_put(&out,",\n")) return false;
            for (unsigned i=0;i<v;i++) {
                const char *name=vary[i], *semantic=NULL;
                char uv[]="TEXCOORD0";
                if (!strcmp(name,"cg_FrontColor")) semantic="COLOR";
                else if (!strcmp(name,"cg_FrontSecondaryColor")) semantic="COLOR1";
                else if (!strncmp(name,"cg_TexCoord",11) && name[11]>='0' &&
                         name[11]<='5' && !name[12]) {
                    uv[8]=name[11];
                    semantic=uv;
                }
                if (!semantic || !cg_put(&out,pixel?"vec4 ":"vec4 out ") ||
                    !cg_put(&out,name) || !cg_put(&out," : ") || !cg_put(&out,semantic) ||
                    !cg_put(&out,",\n")) return false;
            }
            main_fn=true;
            s=pixel?"vec4 out gl_FragColor : COLOR)":
                    "vec4 out gl_Position : POSITION, float out gl_PointSize : PSIZE)";
        } else if (!strncmp(s,"attribute ",10) || !strncmp(s,"varying ",8)) {
            if (s[len-1]!=';') return false;
            s[len-1]=0;
            if (*s=='a') {
                if (a>=16 || strncmp(s+10,"vec4 ",5)) return false;
                attrs[a++]=s+10;
            } else {
                s+=8;
                if (!strncmp(s,"mediump ",8)) s+=8;
                if (v>=8 || strncmp(s,"vec4 ",5)) return false;
                vary[v++]=s+5;
            }
            continue;
        } else if (!strncmp(s,"uniform ",8)) {
            if (!cg_put(&out,"uniform ")) return false;
            s+=8;
            if (!strncmp(s,"highp ",6)) s+=6;
            else if (!strncmp(s,"mediump ",8)) s+=8;
            else if (!strncmp(s,"lowp ",5)) s+=5;
        } else if (!strncmp(s,"//",2) || !strncmp(s,"precision ",10) ||
                   !strncmp(s,"vec4 texture(",13) || !strncmp(s,"#define ",8)) continue;
        else if (*s!=' ' && *s!='}' && strncmp(s,"struct ",7) && !cg_put(&out,"static ")) return false;
        if (!cg_put(&out,s) || !cg_put(&out,"\n")) return false;
    }
    return false;
}
