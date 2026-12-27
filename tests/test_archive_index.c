#include <assert.h>
#include "../source/encounters.h"
int main(void) {
    unsigned total=sizeof encounters/sizeof encounters[0];
    assert(first_archive(0)==0);
    assert(first_archive(UINT32_MAX)==total);
    for (unsigned i=0;i<total;++i) {
        const Encounter *e=&encounters[i];
        unsigned at=first_archive(e->archive_bytes);
        assert(at<=i && encounters[at].archive_bytes==e->archive_bytes);
        assert(!at || encounters[at-1].archive_bytes<e->archive_bytes);
        assert(first_archive(e->archive_bytes+1)>i);
        if (i && encounters[i-1].archive_bytes==e->archive_bytes)
            assert(encounters[i-1].item<e->item);
    }
}
