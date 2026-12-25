// The bugs that dig into soft soil. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mushi2/z_en_mushi2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MUSHI2_H
#define MM3D_Z_EN_MUSHI2_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMushi2;
struct ObjBean;

typedef void (*EnMushi2ActionFunc)(struct EnMushi2*, PlayState*);

// mm's fields from actionFunc on are at their mm offset + 0x394.
typedef struct EnMushi2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4A4];
    /* 0x69C */ EnMushi2ActionFunc actionFunc;
    /* 0x6A0 */ char unk_6A0[0x4];
    /* 0x6A4 */ Vec3f unk_310; // mm's names, after their offsets there
    /* 0x6B0 */ Vec3f unk_31C;
    /* 0x6BC */ Vec3f unk_328;
    /* 0x6C8 */ char unk_6C8[0x18];
    /* 0x6E0 */ struct ObjBean* unk_34C;
    /* 0x6E4 */ char unk_6E4[0x4];
    /* 0x6E8 */ f32 unk_354;
    /* 0x6EC */ f32 unk_358;
    /* 0x6F0 */ f32 unk_35C;
    /* 0x6F4 */ f32 unk_360;
    /* 0x6F8 */ s16 unk_364;
    /* 0x6FA */ s16 unk_366;
    /* 0x6FC */ s16 unk_368;
    /* 0x6FE */ s16 unk_36A;
} EnMushi2; // size = 0x700 (at least)

void func_80A69388(EnMushi2* self);                  // 0x49272C
void func_80A6A508(Actor* thisx);                    // 0x313B80
void func_80A6A5C0(EnMushi2* self, PlayState* play); // 0x58ECC8
void func_80A6A794(EnMushi2* self);                  // 0x3118CC
void func_80A6A824(EnMushi2* self, PlayState* play); // 0x580ACC

#ifdef __cplusplus
}
#endif

#endif
