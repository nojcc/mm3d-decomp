/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/boot/libc64/qrand.c. Rand_Next, unchanged. sRandInt is
 * D_00656B9C (0x656B9C), which FUN_001393d0 (unsorted/global_byte_loads.cpp, likely mm's Rand_Seed) sets. */
#include "global.h"

extern "C" {

#define RAND_MULTIPLIER 1664525
#define RAND_INCREMENT 1013904223

extern u32 D_00656B9C; // mm's sRandInt

u32 Rand_Next(void) {
    D_00656B9C = (D_00656B9C * RAND_MULTIPLIER) + RAND_INCREMENT;

    return D_00656B9C;
}
}
