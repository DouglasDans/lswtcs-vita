#include <assert.h>
#include "../source/language_preference.h"
int main(void) {
    LanguageEntry list[]={{1,"en"},{2,"fr"},{4,"de"},{5,"it"},{3,"es"},{8,"da"}};
    for (int i=0;i<6;i++) {
        int id=list[i].id;
        char pref[]={(char)('0'+id),'\n'};
        assert(language_preference(pref,2)==id);
        assert(startup_language(list,6,id,0,false)==id);
        assert(startup_language(list,6,7,id,false)==id);
        assert(startup_language(list,6,id,1,true)==-1);
    }
    assert(!language_preference("7\n",2));
    assert(!language_preference("3x",2));
    assert(!language_preference("3\n1",3));
    assert(!language_preference(NULL,-1));
    assert(startup_language(list,6,7,0,false)==1);
    assert(startup_language(NULL,6,7,1,false)==7);
    assert(startup_language(list,5,7,1,false)==7);
    list[4].id=2;
    assert(startup_language(list,6,7,1,false)==7);
}
