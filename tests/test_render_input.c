#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "../source/utils/render_input.h"

int main(void) {
    unsigned char blob[128] = {'G','X','P',0,0,0,0,0,125};
    assert(valid_gxp(blob, sizeof blob));
    assert(!valid_gxp(NULL, sizeof blob));
    assert(!valid_gxp(blob, 0));
    assert(!valid_gxp(blob, 124));
    blob[8] = 129;
    assert(!valid_gxp(blob, sizeof blob));
    blob[8] = 0;
    assert(!valid_gxp(blob, sizeof blob));
    blob[8] = 128;
    blob[0] = 'A';
    assert(!valid_gxp(blob, sizeof blob));
    const char *parts[] = {"void ", "main()discard", " {}"};
    const int lengths[] = {-1, 6, -1};
    size_t size = 0;
    char *joined = join_sources(3, parts, lengths, &size);
    assert(joined && size == 14 && !strcmp(joined, "void main() {}"));
    free(joined);
    assert(!join_sources(0, parts, NULL, &size));
    assert(!join_sources(1, NULL, NULL, &size));
    parts[1] = NULL;
    assert(!join_sources(2, parts, NULL, &size));
    assert(valid_uniform(0, 0));
    assert(valid_uniform(1023, 1023));
    assert(!valid_uniform(1024, 0));
    assert(!valid_uniform(0, -1));
    assert(!valid_uniform(UINT32_MAX, 0));
    assert(!valid_uniform(0, 1024));
}
