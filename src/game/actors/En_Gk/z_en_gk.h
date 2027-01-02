// The Goron Elder's son. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Gk/z_en_gk.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GK_H
#define MM3D_Z_EN_GK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGk;

// From mm's z_en_gk.c.
typedef enum {
    /*  -1 */ ENGK_ANIM_NONE = -1,
    /* 0x0 */ ENGK_ANIM_0,
    /* 0x1 */ ENGK_ANIM_1,
    /* 0x2 */ ENGK_ANIM_2,
    /* 0x3 */ ENGK_ANIM_3,
    /* 0x4 */ ENGK_ANIM_4,
    /* 0x5 */ ENGK_ANIM_5,
    /* 0x6 */ ENGK_ANIM_6,
    /* 0x7 */ ENGK_ANIM_7,
    /* 0x8 */ ENGK_ANIM_8,
    /* 0x9 */ ENGK_ANIM_9,
    /* 0xA */ ENGK_ANIM_10,
    /* 0xB */ ENGK_ANIM_11,
    /* 0xC */ ENGK_ANIM_12,
    /* 0xD */ ENGK_ANIM_MAX
} EnGkAnimation;

typedef void (*EnGkActionFunc)(struct EnGk*, PlayState*);

typedef struct EnGk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x5C];
    /* 0x254 */ SkelAnime skelAnime;
    /* 0x2E0 */ char unk_2E0[0x1F4];
    /* 0x4D4 */ EnGkActionFunc actionFunc;
    /* 0x4D8 */ char unk_4D8[0xC];
    /* 0x4E4 */ u16 unk_4E4;
    /* 0x4E6 */ char unk_4E6[0x2];
    /* 0x4E8 */ Path* path;
    /* 0x4EC */ s32 unk_1EC; // mm's name: the point of the path it walks to
    /* 0x4F0 */ char unk_4F0[0x7BC];
    /* 0xCAC */ s16 animIndex;
    /* 0xCAE */ char unk_CAE[0x2];
    /* 0xCB0 */ Vec3f unk_2E8; // mm's names: where the two bubbles start, and their speeds (0x538468 to 0x5384F8)
    /* 0xCBC */ Vec3f unk_2F4;
    /* 0xCC8 */ Vec3f unk_300;
    /* 0xCD4 */ Vec3f unk_30C;
    /* 0xCE0 */ s16 csId;
    /* 0xCE2 */ char unk_CE2[0x2];
    /* 0xCE4 */ u16 unk_31C;
} EnGk;

#define ENGK_GET_SWITCH_FLAG(thisx) (((thisx)->params & 0x3F00) >> 8)

void func_80B509A8(EnGk* self, PlayState* play); // 0x5383A4
void func_80B51EA4(EnGk* self, PlayState* play); // 0x2DED24
void func_80B52430(EnGk* self, PlayState* play); // 0x3FAD2C
void func_80B525E0(EnGk* self, PlayState* play); // 0x32226C
void FUN_00243c5c(EnGk* self, PlayState* play);  // 0x243C5C, mm's func_80B5216C
void FUN_005463b0(EnGk* self, PlayState* play);  // 0x5463B0, mm's func_80B5202C
void FUN_002dec84(EnGk* self, PlayState* play);
void FUN_003222d0(EnGk* self, PlayState* play); // 0x3222D0, mm's func_80B521E8
void FUN_00322344(EnGk* self, PlayState* play); // 0x322344, mm's func_80B51698
void FUN_003593ec(EnGk* self, PlayState* play); // 0x3593EC, mm's func_80B51970
void FUN_00359648(EnGk* self, PlayState* play); // 0x359648, mm's func_80B51760
void FUN_00266610(EnGk* self, PlayState* play); // 0x266610, mm's func_80B51D9C
u16 FUN_003b93f4(EnGk* self, PlayState* play);  // 0x3B93F4, mm's func_80B50410
void FUN_0039a838(EnGk* self, PlayState* play); // 0x39A838, mm's func_80B51B40

static inline void func_80B51398(EnGk* self, PlayState* play) {
    s16 endFrame = FUN_00240c08(&self->skelAnime, D_0067746C[ENGK_ANIM_9].animation);

    if ((self->animIndex == ENGK_ANIM_9) && FUN_0022dc60(&self->skelAnime, endFrame, 2.0f / 3)) {
        self->animIndex = ENGK_ANIM_10;
        FUN_00503698(&self->skelAnime, D_0067746C, ENGK_ANIM_10);
    }
}

#ifdef __cplusplus
}
#endif

#endif
