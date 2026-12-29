// Tire marks, the tracks a vehicle leaves (z_eff_tire_mark.cpp). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64eff_tire_mark.h, as far as it is used.
#ifndef MM3D_Z3DEFF_TIRE_MARK_H
#define MM3D_Z3DEFF_TIRE_MARK_H

#include "types.h"
#include "color.h"
#include "z3Dmath.h"

struct CollisionPoly;

#define EFFECT_TIRE_MARK_ELEMENT_FLAG_2 (1 << 1)

typedef struct EffectTireMarkElement {
    /* 0x00 */ u16 flags;
    /* 0x02 */ Vec3s p1;
    /* 0x08 */ Vec3s p2;
    /* 0x0E */ s16 life;
    /* 0x10 */ char pad10[0x4];
    /* 0x14 */ struct CollisionPoly* colPoly;
} EffectTireMarkElement; // size = 0x18

typedef struct EffectTireMark {
    /* 0x000 */ EffectTireMarkElement elements[64];
    /* 0x600 */ s16 unk600;
    /* 0x602 */ s16 numElements;
    /* 0x604 */ s16 elemDuration;
    /* 0x606 */ Color_RGBA8 color;
    /* 0x60A */ char unk_60A[0x2];
    /* 0x60C */ class Unk79CEC0* unk_60C;
    /* 0x610 */ struct Unk63C030* unk_610;
} EffectTireMark; // size = 0x614, from the game's sEffectInfoTable

typedef struct EffectTireMarkInit {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 elemDuration;
    /* 0x04 */ Color_RGBA8 color;
} EffectTireMarkInit; // size = 0x8

#ifdef __cplusplus
extern "C" {
#endif

void func_800AE930(struct CollisionContext* colCtx, EffectTireMark* self, Vec3f* pos, f32 arg3, s16 angle,
                   struct CollisionPoly* colPoly, s32 bgId); // 0x220F20
void func_800AEF44(EffectTireMark* self);                    // 0x215ED4

static inline void EffectTireMark_InitElement(EffectTireMarkElement* elem) {
    elem->flags = 0;
    elem->p1.x = elem->p1.y = elem->p1.z = elem->p2.x = elem->p2.y = elem->p2.z = 0;
    elem->life = 0;
    elem->colPoly = NULL;
}

#ifdef __cplusplus
}
#endif

#endif
