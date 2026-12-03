#include <stdlib.h>
#define BARDLIB_IMPLEMENTATION
#include "bardlib.h"

int main() {
    String_Builder sb = {};
    read_entire_file("build.sh", &sb.capacity, sb.buffer, &sb.length);

    printf("%.*s", (int32_t)sb.length, sb.buffer);

    return 0;
}
