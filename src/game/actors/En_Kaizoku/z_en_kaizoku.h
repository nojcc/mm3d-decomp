// The Gerudo pirate fighter. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.h, as far as it is used. mm's PictoActor is the actor here; MM3D's
// fields sit 0xB28 bytes after mm's.
#ifndef MM3D_Z_EN_KAIZOKU_H
#define MM3D_Z_EN_KAIZOKU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KAIZOKU_BODYPART_MAX 15

typedef struct EnKaizoku {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x8];
    /* 0x200 */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xB50];
    /* 0xDD8 */ s16 action; // KAIZOKU_ACTION_*
    /* 0xDDA */ s16 combatTimer;
    /* 0xDDC */ s16 lookTimer;
    /* 0xDDE */ s16 iceTimer;
    /* 0xDE0 */ s16 drawDmgEffTimer;
    /* 0xDE2 */ s16 drawDmgEffType;
    /* 0xDE4 */ char unk_DE4[0x14];
    /* 0xDF8 */ s16 spinAttackState;
    /* 0xDFA */ s16 swordState;
    /* 0xDFC */ char unk_DFC[0x4];
    /* 0xE00 */ u8 animationsDisabled;
    /* 0xE01 */ char unk_E01[0x3];
    /* 0xE04 */ f32 animEndFrame;
    /* 0xE08 */ char unk_E08[0x30];
    /* 0xE38 */ Vec3f bodyPartsPos[KAIZOKU_BODYPART_MAX];
    /* 0xEEC */ char unk_EEC[0x10];
    /* 0xEFC */ ColliderCylinder bodyCollider; // MM3D's cylinder is 0xC bytes larger, so what follows is 0xC later
    /* 0xF54 */ ColliderQuad swordCollider;
    /* 0xFD4 */ char unk_FD4[0xE0];
    /* 0x10B4 */ Vec3f rightFootPos;
    /* 0x10C0 */ Vec3f leftFootPos;
} EnKaizoku;

void EnKaizoku_Stunned(EnKaizoku* self, PlayState* play);                // 0x2C6E60
void EnKaizoku_SetupReady(EnKaizoku* self);                              // 0x30B2DC
void EnKaizoku_SetupRollBack(EnKaizoku* self);                           // 0x4135E0
void EnKaizoku_SetupBlock(EnKaizoku* self);                              // 0x3BB9E4
void EnKaizoku_SetupCircle(EnKaizoku* self);                             // 0x4FF91C
void EnKaizoku_SetupSpinDodge(EnKaizoku* self, PlayState* play);         // 0x2C2C1C
void EnKaizoku_SetupJump(EnKaizoku* self);                               // 0x414310
void EnKaizoku_SetupSlash(EnKaizoku* self);                              // 0x2FF6E8
s32 EnKaizoku_ReactToPlayer(EnKaizoku* self, PlayState* play, s16 arg2); // 0x3B6BCC

#define KAIZOKU_ACTION_SPIN_DODGE 2
#define KAIZOKU_ACTION_CIRCLE 3
#define KAIZOKU_ACTION_JUMP 6
#define KAIZOKU_ACTION_ROLL_BACK 7
#define KAIZOKU_ACTION_SLASH 9
void EnKaizoku_SpinAttack(EnKaizoku* self, PlayState* play); // 0x37D658

#ifdef __cplusplus
}
#endif

#endif
