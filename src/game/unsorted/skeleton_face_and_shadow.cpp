/* armcc 5.04 b82 matched TU. */
/* FUN_0049cabc (0x49CABC): sets up its skeleton, face and shadow. Written from the game's code. */
#include "global.h"

typedef void (*Unk49CABCActionFunc)(struct Unk49CABC* self, PlayState* play);

typedef struct Unk49CABC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ u32 jointTable[182];
    /* 0x55C */ u32 morphTable[182];
    /* 0x834 */ FaceAnimations faceAnims;
    /* 0xA24 */ Unk49CABCActionFunc actionFunc;
    /* 0xA28 */ char unk_A28[0x4];
    /* 0xA2C */ s16 unk_A2C;
} Unk49CABC;

extern "C" {

void FUN_0049cabc(Unk49CABC* self, PlayState* play) {
    self->actor.colChkInfo.mass = 255;
    Actor_SetScale(&self->actor, 0.01f);
    self->actor.attentionRangeType = 6;
    self->actor.gravity = -3.0f;
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 2, (s32)self->jointTable, (s32)self->morphTable, 14);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, 1, -1);
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 25.0f);
    self->unk_A2C = 1;
    self->actionFunc = (Unk49CABCActionFunc)FUN_00571060;
}
}
