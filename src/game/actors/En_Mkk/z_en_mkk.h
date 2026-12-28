// A Black or White Boe. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Mkk/z_en_mkk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MKK_H
#define MM3D_Z_EN_MKK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMkk;

typedef void (*EnMkkActionFunc)(struct EnMkk*, PlayState*);

// MM3D's offsets.
typedef struct EnMkk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime; // MM3D's
    /* 0x288 */ char unk_288[0x328];
    /* 0x5B0 */ EnMkkActionFunc actionFunc;
    /* 0x5B4 */ u8 primColorSelect;
    /* 0x5B5 */ u8 unk_149; // mm's names, after their offsets there
    /* 0x5B6 */ u8 alpha;
    /* 0x5B7 */ u8 unk_14B;
    /* 0x5B8 */ u8 unk_14C;
    /* 0x5BA */ s16 unk_14E;
    /* 0x5BC */ s16 unk_150;
    /* 0x5BE */ s16 unk_152;
    /* 0x5C0 */ Vec3f unk_154;
    /* 0x5CC */ Vec3f unk_160;
    /* 0x5D8 */ Vec3f unk_16C;
    /* 0x5E4 */ f32 unk_178;
    /* 0x5E8 */ ColliderSphere collider;
} EnMkk;

void FUN_00324dc4(Actor* thisx, PlayState* play);  // 0x324DC4, mm's EnMkk_Destroy
void func_80A4E190(EnMkk* self);                   // 0x30B670
void func_80A4E1F0(EnMkk* self, PlayState* play);  // 0x56BAB0
void func_80A4E2E8(EnMkk* self, PlayState* play);  // 0x55ED84
void func_80A4E60C(EnMkk* self, PlayState* play);  // 0x27172C
void func_80A4EDF0(EnMkk* self);                   // 0x46C4B0
void func_80A4EE48(EnMkk* self, PlayState* play);  // 0x379764
void func_80A4EF74(EnMkk* self, PlayState* play);  // 0x53934C
void func_80A4F16C(Actor* thisx, PlayState* play); // 0x45BFF4
void func_80A4F4C8(Actor* thisx, PlayState* play); // 0x45BF14
void func_80A4E100(EnMkk* self, PlayState* play);  // 0x26FC90
void EnMkk_Update(Actor* thisx, PlayState* play);  // 0x39F9DC
void EnMkk_Draw(Actor* thisx, PlayState* play);    // 0x39F8B4
void func_80A4E2B8(EnMkk* self);                   // 0x303B50

void FUN_002bcd28(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x2BCD28, the limb callback after
extern const u8 D_00624DE8[]; // 0x00624DE8: material colour 0's alpha by primColorSelect

#ifdef __cplusplus
}
#endif

#endif
