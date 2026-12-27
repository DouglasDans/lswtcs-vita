#include <assert.h>
#include "../source/console_values.h"

int main(void) {
    const char *path="levels/episode_ii/pursuit/pursuit_a/pursuit_a.txt";
    char a[]="specialminikit at_gizmo \"spin_a11\" pickup \"MINTIE\"\r\nnext";
    char c[]="specialminikit at_gizmo \"spin_a31\" pickup \"TIEMIN\"";
    assert(!console_text(path,3235,c,strlen(c)));
    assert(!console_text(path,5552,a,strlen(a)));
    assert(console_text(path,3235,a,strlen(a))==1);
    assert(strspn(a," ")==50 && !strcmp(a+50,"\r\nnext"));
    assert(!console_text(path,3235,a,strlen(a)));
    assert(console_text("levels/episode_ii/pursuit/pursuit_c/pursuit_c.txt",5552,c,strlen(c))==1);
    assert(strspn(c," ")==50);
    return 0;
}
