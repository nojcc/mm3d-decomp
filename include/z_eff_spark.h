// The spark effect. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64eff_spark.h, at MM3D's offsets.
#ifndef MM3D_Z_EFF_SPARK_H
#define MM3D_Z_EFF_SPARK_H

#include "global.h"

typedef struct EffectSparkElement {
    /* 0x00 */ Vec3f velocity;
    /* 0x0C */ Vec3f position;
    /* 0x18 */ Vec3s unkVelocity;
    /* 0x1E */ Vec3s unkPosition;
    /* 0x24 */ f32 unk_24; // MM3D's: a random number from each update
} EffectSparkElement;      // size = 0x28

typedef struct EffectSpark {
    /* 0x000 */ Vec3s position;
    /* 0x008 */ s32 numElements;
    /* 0x00C */ EffectSparkElement elements[32];
    /* 0x50C */ f32 speed;
    /* 0x510 */ f32 gravity;
    /* 0x514 */ u32 uDiv;
    /* 0x518 */ u32 vDiv;
    /* 0x51C */ Color_RGBA8 colorStart[4];
    /* 0x52C */ Color_RGBA8 colorEnd[4];
    /* 0x53C */ s32 timer;
    /* 0x540 */ s32 duration;
    /* 0x544 */ char unk_544[0x8];
} EffectSpark; // size = 0x54C

#endif
