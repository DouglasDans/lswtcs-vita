#include <assert.h>
#include "../source/city_flow.h"
int main(void) {
    char lines[]="\tBoxID 198\r\n\tParent 277 1\r\n\tChild 200\r\n\tChild 197\r\n\tName \"Child 220\"\r\n\tParent -31 1\r\n";
    assert(city_relink(lines,sizeof lines-1)==3);
    assert(!strcmp(lines,"\tBoxID 178\r\n\tParent 257 1\r\n\tChild 180\r\n\tChild 197\r\n\tName \"Child 220\"\r\n\tParent -31 1\r\n"));
    char partial[]="\tChild 27";
    assert(city_relink(partial,sizeof partial-1)==0);
    assert(!city_flow(lines,10,partial,sizeof partial));
    assert(!city_flow(NULL,61800,NULL,66735));
}
