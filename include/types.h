// Fixed-size types for the decompiled code and the headers. The short names (s8 ... f64)
// follow zeldaret/oot3d (CC0-1.0), commit 3a4fc4f9f997, include/types.h.
#ifndef MM3D_TYPES_H
#define MM3D_TYPES_H

typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef unsigned int uintptr_t;
typedef unsigned int size_t;
typedef int intptr_t;

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL 0
#endif

#endif
