#include <stdio.h>

void test_pointer(long *value) {
    printf("Pointer value: %ld\n", *value);
    *value = 42;
}
