// Madame Aroma. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ah/z_en_ah.h, as far as func_80BD3768 reads it.
#ifndef MM3D_Z_EN_AH_H
#define MM3D_Z_EN_AH_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnAh;

typedef void (*EnAhActionFunc)(struct EnAh*, PlayState*);

typedef struct EnAh {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x4];
    /* 0x288 */ EnAhActionFunc actionFunc;
    /* 0x28C */ char unk_28C[0x5C];
    /* 0x2E8 */ u8 scheduleResult;
    /* 0x2E9 */ char unk_2E9[0x3];
    /* 0x2EC */ s32 msgScriptPos;
    /* 0x2F0 */ Actor* unk_1E4; // mm's unk_1E4
    /* 0x2F4 */ char unk_2F4_pad[0x6A4];
    /* 0x998 */ u16 unk_2D8; // mm's unk_2D8
    /* 0x99A */ char unk_99A[0x2];
    /* 0x99C */ f32 animPlaySpeed; // the word at skelAnime + 0x50, copied through a core register
    /* 0x9A0 */ char unk_9A0[0x14];
    /* 0x9B4 */ s16 unk_2F4; // mm's unk_2F4
    /* 0x9B6 */ char unk_9B6[0xA];
    /* 0x9C0 */ s32 animIndex;
    /* 0x9C4 */ char unk_9C4[0x574];
    /* 0xF38 */ s16 unk_2FE; // mm's unk_2FE
} EnAh;

extern AnimationInfoS sEnAhAnimationInfo[]; // 0x0066E988, mm's sAnimationInfo

s32 FUN_0028f87c(EnAh* self, s32 animIndex); // 0x28F87C, mm's EnAh_ChangeAnim
s32 FUN_0028f8dc(EnAh* self, s32 animIndex); // 0x28F8DC, the same body with different indices

// mm's message scripts. Not from C yet.
extern MsgScript D_80BD3DE8[]; // 0x0066E8D0
extern MsgScript D_80BD3DF0[]; // 0x0066E8D5
extern MsgScript D_80BD3DF8[]; // 0x0066E92A
extern MsgScript D_80BD3E08[]; // 0x0066E939

void func_80BD36B8(EnAh* self, PlayState* play); // 0x348298
void FUN_00330798(EnAh* self, PlayState* play);  // 0x330798
void func_80BD3768(EnAh* self, PlayState* play); // 0x51A458

#ifdef __cplusplus
}
#endif

#endif
