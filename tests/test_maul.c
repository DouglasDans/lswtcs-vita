#include <assert.h>
#include "../source/maul_route.h"

static int closed, calls, fail;
static int open_file(const void *data,int bytes,int mode) {
    assert(data && !mode && bytes==(calls?11427:7783));
    ++calls;
    return fail==calls?0:1023+calls;
}
static void close_file(int file) { assert(file==1024); ++closed; }

int main(void) {
    static MaulData data;
    MaulSession session={0};
    assert(maul_name("Levels\\Maul_B\\MAUL_B.GIZ","maul_b.giz"));
    assert(!maul_name("a_maul_b.giz","maul_b.giz"));
    assert(!maul_name("maul_b.git2","maul_b.git"));
    assert(!maul_name(NULL,"maul_b.git"));
    unsigned char bad[9747]={0};
    assert(!maul_unpack(&data,bad));
    fail=1;
    assert(!maul_start(&session,&data,open_file,close_file) && !closed);
    fail=2; calls=0;
    assert(!maul_start(&session,&data,open_file,close_file) && closed==1);
    fail=0; calls=0;
    assert(maul_start(&session,&data,open_file,close_file)==1025);
    assert(!maul_take(&session,"maul_b.git"));
    assert(!maul_apply(&session,&data,bad,sizeof bad));
    maul_reset(&session,close_file);
    assert(closed==2 && !session.flow);
    calls=0;
    assert(maul_start(&session,&data,open_file,close_file)==1025);
    session.applied=true;
    assert(!maul_take(&session,"maul_a.git"));
    assert(maul_take(&session,"maul_b.git")==1024);
    assert(!maul_take(&session,"maul_b.git"));
    maul_reset(&session,close_file);
    assert(closed==2);
}
