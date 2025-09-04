/*
 * This macro rounds a value to upper boundary to the next multiple of a given
 * alignment. It’s typically used for addresses, buffer sizes, or memory
 * alignment.
 *
 * For example, Suppose you’re allocating buffers for DMA (Direct Memory
 * Access), where the hardware requires the buffer to start at a 64-byte
 * boundary.
 */

#include <stdio.h>

#define ALIGNMENT_TO_UPPER_BOUNDARY(value, alignment) \
     ((alignment) == 0 ? (value) : \
     (typeof(value)) \
     ((((unsigned long)(value) + ((unsigned long)(alignment) - 1))) \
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
    printf("Base value = 0x%X, Boundary = multiple of 64, Aligned value = 0x%X\n",
            0xAA4E1A99, ALIGNMENT_TO_UPPER_BOUNDARY(0xAA4E1A99, 64));
    return 0;
}
