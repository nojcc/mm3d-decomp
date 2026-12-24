// The Beamos. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Vm/z_en_vm.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_VM_H
#define MM3D_Z_EN_VM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnVm;

typedef void (*EnVmActionFunc)(struct EnVm*, PlayState*);

// MM3D's skeleton animations are indices; mm's gBeamosAnim is the first.
#define ENVM_ANIM_BEAMOS ((struct AnimationHeader*)0)

typedef struct EnVm {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x270];
    /* 0x4F4 */ EnVmActionFunc actionFunc;
    /* 0x4F8 */ u8 unk_210;    // mm's name, after its offset there
    /* 0x4FA */ s16 unk_212;   // likewise
    /* 0x4FC */ s16 unk_214;   // likewise
    /* 0x4FE */ s16 unk_216;   // likewise
    /* 0x500 */ s16 unk_218;   // likewise
    /* 0x504 */ f32 unk_21C;   // likewise
    /* 0x508 */ f32 unk_220;   // likewise
    /* 0x50C */ f32 unk_224;   // likewise
    /* 0x510 */ Vec3f unk_228; // likewise
    /* 0x51C */ Vec3f unk_234; // likewise
    /* 0x528 */ ColliderJntSph colliderJntSph;
    /* 0x548 */ ColliderJntSphElement colliderJntSphElements[2];
    /* 0x5E8 */ ColliderTris colliderTris;
    /* 0x608 */ ColliderTrisElement colliderTrisElements[1];
} EnVm; // size = 0x664; mm's offsets + 0x2E8 from actionFunc to colliderJntSph

void EnVm_Destroy(Actor* thisx, PlayState* play); // 0x2E8EC4
void func_808CC420(EnVm* self);                   // 0x30B580
void func_808CC490(EnVm* self, PlayState* play);  // 0x56B730
void func_808CC610(EnVm* self, PlayState* play);  // 0x3BA8EC
void func_808CC820(EnVm* self, PlayState* play);  // 0x270B90
void func_808CCB50(EnVm* self, PlayState* play);  // 0x2FC9A8
void func_808CCCF0(EnVm* self, PlayState* play);

#ifdef __cplusplus
}
#endif

#endif
