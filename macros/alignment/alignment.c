#include <stdio.h>

#define ALIGNMENT_TO_UPPER_BOUNDARY(value, alignment) \
    ((alignment) == 0 ? (value) : \
     (typeof(value)) \
     ((( (unsigned long)(value) + ((unsigned long)(alignment) - 1))) \
     & ~((unsigned long)(alignment) - 1)))

int main(void)
{
    printf("Base value = %lu, Aligned value = %lu\n",
            7, ALIGNMENT_TO_UPPER_BOUNDARY(7, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            8, ALIGNMENT_TO_UPPER_BOUNDARY(8, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            9, ALIGNMENT_TO_UPPER_BOUNDARY(9, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            10, ALIGNMENT_TO_UPPER_BOUNDARY(10, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            11, ALIGNMENT_TO_UPPER_BOUNDARY(11, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            12, ALIGNMENT_TO_UPPER_BOUNDARY(12, 8));
    printf("Base value = %lu, Aligned value = %lu\n",
            13, ALIGNMENT_TO_UPPER_BOUNDARY(13, 8));
    return 0;
}
