// Takkuri, the bird that steals items. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_THIEFBIRD_H
#define MM3D_Z_EN_THIEFBIRD_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TAKKURI_LIMB_STOLEN_ITEM 3 // MM3D's number (0x3EF0F0); mm's is 16

typedef enum EnThiefbirdBodyPart {
    /*  0 */ EN_THIEFBIRD_BODYPART_0,
    /*  1 */ EN_THIEFBIRD_BODYPART_1,
    /*  2 */ EN_THIEFBIRD_BODYPART_2,
    /*  3 */ EN_THIEFBIRD_BODYPART_3,
    /*  4 */ EN_THIEFBIRD_BODYPART_4,
    /*  5 */ EN_THIEFBIRD_BODYPART_5,
    /*  6 */ EN_THIEFBIRD_BODYPART_6,
    /*  7 */ EN_THIEFBIRD_BODYPART_7,
    /*  8 */ EN_THIEFBIRD_BODYPART_8,
    /*  9 */ EN_THIEFBIRD_BODYPART_9,
    /* 10 */ EN_THIEFBIRD_BODYPART_10,
    /* 11 */ EN_THIEFBIRD_BODYPART_MAX
} EnThiefbirdBodyPart;

struct EnThiefbird;

typedef void (*EnThiefbirdActionFunc)(struct EnThiefbird*, PlayState*);

typedef struct EnThiefbirdUnkStruct {
    /* 0x00 */ Vec3f unk_00;
    /* 0x0C */ Vec3f unk_0C;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
} EnThiefbirdUnkStruct; // size = 0x24

typedef struct EnThiefbird {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ struct Model* unk_904; // mm's unk_3E8: the stolen item it holds
    /* 0x908 */ char unk_908[0x18];
    /* 0x920 */ s32 unk_920; // MM3D's: picks the held model's offset, turns and scale (0x3EF110)
    /* 0x924 */ EnThiefbirdActionFunc actionFunc;
    /* 0x928 */ u8 drawDmgEffType;
    /* 0x929 */ char unk_929[0x1];
    /* 0x92A */ s16 unk_18E;
    /* 0x92C */ s16 unk_190;
    /* 0x92E */ s16 unk_192;
    /* 0x930 */ s16 unk_194;
    /* 0x932 */ s16 unk_196[6];
    /* 0x93E */ char unk_93E[0x2];
    /* 0x940 */ ColliderJntSph collider;
    /* 0x960 */ ColliderJntSphElement colliderElements[3];
    /* 0xA50 */ Vec3f bodyPartsPos[EN_THIEFBIRD_BODYPART_MAX];
    /* 0xAD4 */ f32 drawDmgEffAlpha;
    /* 0xAD8 */ char unk_AD8[0x8];
    /* 0xAE0 */ f32 unk_3E0;
    /* 0xAE4 */ struct EnItem00* unk_3EC; // mm's name, after its offset there
    /* 0xAE8 */ EnThiefbirdUnkStruct unk_3F0[6];
} EnThiefbird;

void func_80C11338(EnThiefbird* self, PlayState* play); // 0x4D41E0
void func_80C12378(EnThiefbird* self, PlayState* play); // 0x33C698
void func_80C11538(EnThiefbird* self);                  // 0x2C3118
void func_80C11590(EnThiefbird* self, PlayState* play); // 0x53C510
void func_80C126D8(EnThiefbird* self, PlayState* play); // 0x2FA344
void func_80C10984(EnThiefbird* self, s32 arg1);        // 0x4725A0
void func_80C11DF0(EnThiefbird* self, PlayState* play); // 0x555A54
void func_80C124B0(EnThiefbird* self, PlayState* play); // 0x27C2C0
void func_80C127F4(EnThiefbird* self, PlayState* play); // 0x2C3364

extern Vec3f D_80C13920; // 0x0079B9CC, mm's file static (the point the bird flies off to)

// 0x3EF0CC, mm's EnThiefbird_PostLimbDraw
void FUN_003ef0cc(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx);

#ifdef __cplusplus
}
#endif

#endif
