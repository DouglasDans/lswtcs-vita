#include <assert.h>
#include "../source/bonus_progress.h"

int main(void) {
    static unsigned char entries[69*156], original[sizeof entries];
    static const char *names[]={"Senate","Utapau","Hoth","NB_Kamino","NB_Kashyyyk","NB_Dagobah"};
    for (unsigned i=60;i<66;i++) {
        unsigned char *row=entries+156*i;
        strcpy((char*)row,"NewBonus\\");
        strcpy((char*)row+9,names[i-60]);
        strcpy((char*)row+64,names[i-60]);
        row[122]=4;
        row[124]=i;
        row[125]=2;
        row[132]=44;
        row[133]=1;
    }
    assert(!optional_trials(entries,68));
    assert(!optional_trials(NULL,69));
    entries[65*156+125]=3;
    assert(!optional_trials(entries,69) && !entries[60*156+123]);
    entries[65*156+125]=2;
    memcpy(original,entries,sizeof entries);
    assert(optional_trials(entries,69));
    for (unsigned i=60;i<66;i++) original[i*156+123]=0x28;
    assert(!memcmp(entries,original,sizeof entries));
    assert(!optional_trials(entries,69));
    assert(!trial_image(entries,sizeof entries));
    return 0;
}
