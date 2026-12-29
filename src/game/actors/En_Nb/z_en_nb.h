// Anju's grandmother. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Nb/z_en_nb.h, as
// far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NB_H
#define MM3D_Z_EN_NB_H

#include "global.h"
#include "z3Dmsgevent.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's values of mm's flags (func_80BC0800).
#define EN_NB_FLAG_20 0x20
#define EN_NB_FLAG_100 0x80
#define EN_NB_FLAG_400 0x200

#define EN_NB_ANIM_0 0
#define EN_NB_ANIM_1 1
#define EN_NB_ANIM_TALK_ONCE 2
#define EN_NB_ANIM_TALK_LOOP 3
#define EN_NB_ANIM_RELIEVED 5

struct EnNb;

typedef void (*EnNbActionFunc)(struct EnNb*, PlayState*);

// MM3D's offsets.
typedef struct EnNb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ EnNbActionFunc actionFunc;
    /* 0x28C */ char unk_28C[0x4];
    /* 0x290 */ ColliderCylinder collider;
    /* 0x2E8 */ u8 scheduleResult;
    /* 0x2E9 */ char unk_2E9[0x3];
    /* 0x2EC */ MsgScript* msgScript;
    /* 0x2F0 */ s32 msgScriptPos;
    /* 0x2F4 */ char unk_2F4[0x35C];
    /* 0x650 */ u16 talkFlags; // func_80BC0EAC's flags, where mm uses stateFlags (bits 0x20 and 0x400)
    /* 0x652 */ char unk_652[2];
    /* 0x654 */ f32 animPlaySpeed;
    /* 0x658 */ char unk_658[0x16];
    /* 0x66E */ s16 talkTimer; // func_80BC0EAC's timer, where mm uses unk_282
    /* 0x670 */ s16 unk_284;
    /* 0x672 */ s16 behaviour; // mm's behaviour
    /* 0x674 */ MsgScriptCallback msgScriptCallback;
    /* 0x678 */ s32 animIndex;
    /* 0x67C */ char unk_67C[0x8];
    /* 0x684 */ u16 unk_684[2]; // layout archives, freed by Destroy
    /* 0x688 */ char unk_688[0x4];
    /* 0x68C */ struct UiLayout* unk_68C;
    /* 0x690 */ char unk_690[0x500];
    /* 0xB90 */ Actor* unk_1E8;
    /* 0xB94 */ char unk_B94[0x2C];
    /* 0xBC0 */ u16 stateFlags;
    /* 0xBC2 */ char unk_BC2[0x16];
    /* 0xBD8 */ s16 headRotZ;
    /* 0xBDA */ s16 headRotY;
    /* 0xBDC */ s16 timePathTimeSpeed;
    /* 0xBDE */ s16 unk_282;
} EnNb;

extern AnimationInfoS sEnNbAnimationInfo[]; // 0x0067F348, mm's sAnimationInfo

void EnNb_Destroy(Actor* thisx, PlayState* play);      // 0x2E52CC
void func_80BC0800(EnNb* self);                        // 0x2D3324
void func_80BC0EAC(EnNb* self, PlayState* play);       // 0x51DB80
void EnNb_FollowSchedule(EnNb* self, PlayState* play); // 0x36F238
s32 EnNb_ChangeAnim(EnNb* self, s32 animIndex);        // 0x29A3C0
void func_80BC0978(EnNb* self, PlayState* play);       // 0x389404
void func_80BC08E0(EnNb* self, PlayState* play);       // 0x389378
s32 func_80BC00AC(Actor* thisx, PlayState* play);      // 0x2B3378

typedef enum EnNbBehaviour {
    /* 0 */ ENNB_BEHAVIOUR_0,
    /* 1 */ ENNB_BEHAVIOUR_1,
    /* 2 */ ENNB_BEHAVIOUR_2,
    /* 3 */ ENNB_BEHAVIOUR_3,
    /* 4 */ ENNB_BEHAVIOUR_4,
    /* 5 */ ENNB_BEHAVIOUR_5,
    /* 6 */ ENNB_BEHAVIOUR_6,
    /* 7 */ ENNB_BEHAVIOUR_7,
    /* 8 */ ENNB_BEHAVIOUR_8,
    /* 9 */ ENNB_BEHAVIOUR_9
} EnNbBehaviour;

#ifdef __cplusplus
}
#endif

#endif
