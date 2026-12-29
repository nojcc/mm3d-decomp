// The Ghost Hut's keeper. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gb2/z_en_gb2.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GB2_H
#define MM3D_Z_EN_GB2_H

#include "global.h"

#define WEEKEVENTREG_76_80 PACK_WEEKEVENTREG_FLAG(76, 0x80)

#ifdef __cplusplus
extern "C" {
#endif

#define WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_NO_MASK PACK_WEEKEVENTREG_FLAG(80, 0x20)
#define WEEKEVENTREG_TALKED_TO_CANYON_GUARD_WITH_CAPTAINS_HAT PACK_WEEKEVENTREG_FLAG(80, 0x40)

#define EVENTINF_47 0x47
#define SET_EVENTINF(flag) (gCommonData.save.eventInf[(flag) >> 4] |= (1 << ((flag) & 0xF)))

struct EnGb2;

typedef void (*EnGb2ActionFunc)(struct EnGb2*, PlayState*);

typedef struct EnGb2 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x410];
    /* 0x694 */ EnGb2ActionFunc actionFunc;
    /* 0x698 */ ColliderCylinder collider;
    /* 0x6F0 */ Actor* unk_268;
    /* 0x6F4 */ u16 unk_26C;
    /* 0x6F6 */ u16 textId;
    /* 0x6F8 */ Vec3s headRot;
    /* 0x6FE */ char unk_6FE[0xC];
    /* 0x70A */ s16 csIdList[3];
    /* 0x710 */ s16 unk_288;
    /* 0x712 */ u8 unk_28A; // the alpha EnGb2_Draw draws at
    /* 0x714 */ s32 unk_28C;
    /* 0x718 */ s16 csIdIndex;
} EnGb2;

void FUN_003211d4(Actor* thisx, PlayState* play); // 0x3211D4, mm's EnGb2_Destroy
void EnGb2_Draw(Actor* thisx, PlayState* play);   // 0x39922C
void func_80B0FFA8(EnGb2* self, PlayState* play); // 0x546B18
void func_80B10DAC(EnGb2* self, PlayState* play); // 0x546A4C
void func_80B10634(EnGb2* self, PlayState* play); // 0x546E04
void func_80B11048(EnGb2* self, PlayState* play); // 0x2B7D6C
void func_80B111AC(EnGb2* self, PlayState* play); // 0x2B7DF0
void func_80B10868(EnGb2* self, PlayState* play); // 0x5468C0
void func_80B109DC(EnGb2* self, PlayState* play); // 0x29992C
void func_80B10A48(EnGb2* self, PlayState* play); // 0x546960
void func_80B110F8(EnGb2* self, PlayState* play); // 0x5472C0

#ifdef __cplusplus
}
#endif

#endif
