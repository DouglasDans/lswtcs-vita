#pragma once
#include <stdio.h>
#include <zlib.h>
#include "route_pack.h"

// WorldInfo_Load opens the obstacles, then the AI, then the flow. Prepare
// all three first. The game borrows both scene buffers until NuFileClose.
typedef struct {
    unsigned char pack[37267], obstacles[11427];
    char flow[7783];
} MaulData;
typedef struct { int flow; bool applied; } MaulSession;
typedef int (*MaulOpen)(const void *,int,int);
typedef void (*MaulClose)(int);

static inline bool maul_name(const char *path,const char *leaf) {
    if (!path) return false;
    const char *start=path;
    for (;*path;++path) if (*path=='/' || *path=='\\') start=path+1;
    for (;*leaf;++leaf,++start) {
        int c=*start;
        if (c>='A' && c<='Z') c+='a'-'A';
        if (c!=*leaf) return false;
    }
    return !*start;
}

static inline void maul_reset(MaulSession *s,MaulClose release) {
    if (s->flow) release(s->flow);
    *s=(MaulSession){0};
}

static inline int open_scene_pair(MaulSession *s,const void *flow,int flow_size,
                                  const void *obstacles,int obstacle_size,
                                  MaulOpen borrow,MaulClose release) {
    if (s->flow) return 0;
    s->flow=borrow(flow,flow_size,0);
    if (!s->flow) return 0;
    int file=borrow(obstacles,obstacle_size,0);
    if (!file) maul_reset(s,release);
    return file;
}

static inline int maul_start(MaulSession *s,const MaulData *data,MaulOpen borrow,MaulClose release) {
    return open_scene_pair(s,data->flow,sizeof data->flow,data->obstacles,sizeof data->obstacles,
                           borrow,release);
}

static inline int take_scene_flow(MaulSession *s,const char *path,const char *expected) {
    if (!s->applied || !maul_name(path,expected)) return 0;
    int file=s->flow;
    *s=(MaulSession){0};
    return file;
}

static inline int maul_take(MaulSession *s,const char *path) {
    return take_scene_flow(s,path,"maul_b.git");
}

static inline bool maul_apply(MaulSession *s,const MaulData *data,unsigned char *pack,size_t n) {
    if (!s->flow || s->applied || !pack || n<sizeof data->pack ||
        pack_word(pack)!=0x1234567a || pack_word(pack+4)!=9 || pack_word(pack+8)!=sizeof data->pack ||
        script_signature((char *)pack+24,sizeof data->pack-24)!=0xf067aef6u) return false;
    memcpy(pack+24,data->pack+24,sizeof data->pack-24);
    s->applied=true;
    return true;
}

static inline bool scene_unpack(unsigned char *out,unsigned bytes,unsigned char *in,unsigned compressed) {
    if (!bytes || compressed<12) return false;
    unsigned at=0, written=0;
    while (written<bytes) {
        unsigned size=bytes-written<8192?bytes-written:8192;
        if (at>compressed-12 || memcmp(in+at,"DFLT",4) || pack_word(in+at+8)!=size) return false;
        unsigned length=pack_word(in+at+4);
        at+=12;
        if (!length || length>compressed-at) return false;
        if (!(in[at]&2)) in[at]|=4;
        z_stream stream={0};
        stream.next_in=in+at;
        stream.avail_in=length;
        stream.next_out=out+written;
        stream.avail_out=size;
        if (inflateInit2(&stream,-15)!=Z_OK) return false;
        bool ok=inflate(&stream,Z_FINISH)==Z_STREAM_END && stream.total_out==size;
        inflateEnd(&stream);
        if (!ok) return false;
        at+=length;
        written+=size;
    }
    return at==compressed;
}

static inline bool maul_unpack(MaulData *data,unsigned char *in) {
    return scene_unpack(data->pack,sizeof data->pack,in,9747) &&
        script_signature((char *)data->pack,sizeof data->pack)==0xe9b0e319u &&
        route_pack(data->pack,sizeof data->pack);
}

// Two existing Force objects already own these meshes. Add their timed
// collision volumes after the original 17, leaving all existing IDs intact.
static inline void maul_volume(unsigned char *p,unsigned index) {
    static const float position[2][3]={
        {7.7723994255f,2.6746199131f,0.92963993549f},
        {8.6639394760f,2.7127199173f,4.0462198257f}
    };
    memset(p,0,139);
    memcpy(p,index?"obstacle6":"obstacle5",10);
    memcpy(p+16,position[index],12);
    memcpy(p+28,position[index],12);
    const float half=0.5f,one=1.f,height=56.f,scale=1.75f;
    for (int i=44;i<=56;i+=4) memcpy(p+i,&half,4);
    p[72]=255; p[73]=3; p[74]=1; p[75]=12;
    memcpy(p+76,index?"polywedge_5":"polywedge_1",12);
    memcpy(p+88,&height,4);
    memcpy(p+92,&one,4);
    memcpy(p+102,&one,4);
    memcpy(p+106,&one,4);
    memcpy(p+133,&scale,4);
}

// Keep the existing numbering used by GizFlowStoreProgress. Each switch
// returns to its starting state four seconds after moving its platform.
static inline bool maul_flow(char *flow) {
    static const char groups[]=
        "Collapse {\r\n\tBoxID -4\r\n\tChild 31\r\n\tx -1200.000000\r\n\ty 300.000000\r\n"
        "\tName \"Force platform1\"\r\n}\r\n\r\n"
        "Collapse {\r\n\tBoxID -5\r\n\tChild 33\r\n\tx -400.000000\r\n\ty 300.000000\r\n"
        "\tName \"Force platform2\"\r\n}\r\n\r\n";
    memmove(flow+516+sizeof groups-1,flow+516,6136-516);
    memcpy(flow+516,groups,sizeof groups-1);
    size_t at=6136+sizeof groups-1;
    for (int i=0;i<8;++i) {
        int side=i<4?i/2:i%2;
        int x=-1200+800*side;
        char box[320];
        int n;
        if (i<4 && !(i%2)) {
            const char *parents=side?"-5 0\r\n\tParent 34":"32 0\r\n\tParent -4";
            n=snprintf(box,sizeof box,
                "FlowBox {\r\n\tBoxID %d\r\n\tParent %s 0\r\n\tChild %d\r\n"
                "\tx %d.000000\r\n\ty 0.000000\r\n\tName \"force%d_1\"\r\n"
                "\tNum_Gizmos 1\r\n\tGizmo {\r\n\t\tType \"GizForce\"\r\n"
                "\t\tName \"force%d\"\r\n\t}\r\n}\r\n\r\n",
                31+i,parents,37+side,x,1+side,1+side);
        } else if (i<4) {
            n=snprintf(box,sizeof box,
                "FlowBox {\r\n\tBoxID %d\r\n\tParent %d 0\r\n\tChild %d\r\n"
                "\tx %d.000000\r\n\ty -200.000000\r\n\tName \"obstacle%d_1\"\r\n"
                "\tNum_Gizmos 1\r\n\tGizmo {\r\n\t\tType \"GizObstacle\"\r\n"
                "\t\tName \"obstacle%d\"\r\n\t\tStartInvisible\r\n\t\tFinishedInvisible\r\n\t}\r\n}\r\n\r\n",
                31+i,35+side,30+i,x+200,5+side,5+side);
        } else if (i<6) {
            n=snprintf(box,sizeof box,
                "FlowBox {\r\n\tBoxID %d\r\n\tParent %d 0\r\n\tChild %d\r\n"
                "\tx %d.000000\r\n\ty -400.000000\r\n\tName \"GizTimer_%d\"\r\n"
                "\tNum_Gizmos 1\r\n\tGizmo {\r\n\t\tType GizTimer\r\n"
                "\t\tName \"GizTimer_%d\"\r\n\t\tTimer 4.000000\r\n\t}\r\n}\r\n\r\n",
                31+i,37+side,32+2*side,x,1+side,1+side);
        } else {
            n=snprintf(box,sizeof box,
                "FlowBox {\r\n\tBoxID %d\r\n\tParent %d 0\r\n\tChild %d\r\n"
                "\tx %d.000000\r\n\ty -200.000000\r\n\tName \"Default Condition %d\"\r\n"
                "\tCondition {\r\n\t\tType Loop\r\n\t}\r\n}\r\n\r\n",
                31+i,31+side*2,35+side,x-200,3-side);
        }
        if (n<=0 || (size_t)n>=sizeof box || at+n>7783) return false;
        memcpy(flow+at,box,n);
        at+=n;
    }
    return at==7783 && script_signature(flow,at)==0xbce064b8u;
}

static inline bool maul_prepare(MaulData *data,const char *path) {
    FILE *f=fopen(path,"rb");
    if (!f) return false;
    unsigned char *block=malloc(9747);
    bool ok=block && !fseek(f,39342080,SEEK_SET) && fread(block,1,9747,f)==9747 &&
        maul_unpack(data,block) && !fseek(f,39414272,SEEK_SET) &&
        fread(data->flow,1,6136,f)==6136 && script_signature(data->flow,6136)==0xdb28fb53u &&
        maul_flow(data->flow) && !fseek(f,39420416,SEEK_SET) &&
        fread(data->obstacles,1,11149,f)==11149 &&
        script_signature((char *)data->obstacles,11149)==0x8e264fceu;
    free(block);
    fclose(f);
    if (!ok) return false;
    unsigned char *p=data->obstacles;
    memmove(p+3413,p+3135,11149-3135);
    p[19]=62; p[20]=13; p[24]=19;
    maul_volume(p+3135,0);
    maul_volume(p+3274,1);
    return script_signature((char *)p,sizeof data->obstacles)==0xf802f69au;
}
