#include <assert.h>
#include "../source/console_values.h"
int main(void) {
    const char *level = "levels/episode_iii/cruiser/cruiser_a/cruiser_a.txt";
    char file[] = "farclip 218\r\nnearclip 0.1\r\nfognear 1\r\nfogfar 217\r\n";
    const char expected[] = "farclip 218\r\nnearclip 0.021\nfognear 1\nfogfar 217\r\n";
    assert(sizeof file == sizeof expected);
    assert(console_text(level,8634,file,sizeof file-1)==0);
    assert(console_text(level,8635,file,sizeof file-1)==1);
    assert(!memcmp(file,expected,sizeof file));
    assert(console_text(level,8635,file,sizeof file-1)==0);
    char short_line[]="nearclip 0.1\r\n";
    assert(!console_text(level,8635,short_line,sizeof short_line-1));
    assert(!strcmp(short_line,"nearclip 0.1\r\n"));
}
