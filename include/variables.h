// The game's globals, as far as decompiled code refers to them. Addresses are in
// symbols/data.csv.
#ifndef MM3D_VARIABLES_H
#define MM3D_VARIABLES_H

#include "z3D.h"

#ifdef __cplusplus
extern "C" {
#endif

extern Color_RGBA8 gWhiteColor;
extern Vec3f gZeroVec3f; // 0x0076F51C
extern u16 sATan2Tbl[];  // sys_math_atan.c's arctangent table

#ifdef __cplusplus
}
#endif

#endif
