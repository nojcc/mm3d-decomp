/* armcc 5.04 b82 matched TU. */
/* FUN_00564654 (0x564654): once its cutscene starts, puts itself in its place and says so. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk564654ActionFunc)(struct Unk564654* self, PlayState* play);

typedef struct Unk564654 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ Unk564654ActionFunc actionFunc;
    /* 0x288 */ char unk_288[0xA28];
    /* 0xCB0 */ s32 animIndex;
    /* 0xCB4 */ char unk_CB4[0xC];
    /* 0xCC0 */ s16 csLength;
    /* 0xCC2 */ char unk_CC2[0x2];
    /* 0xCC4 */ Vec3f csPos;
    /* 0xCD0 */ Vec3s csRot;
    /* 0xCD6 */ char unk_CD6[0x16];
    /* 0xCEC */ s16 csId;
} Unk564654;

extern "C" {

void FUN_00564654(Unk564654* self, PlayState* play) {
    if (self->actor.params >= 0) {
        if (SubS_StartCutscene(&self->actor, self->csId, self->actor.params, 0)) {
            self->csLength = CutsceneManager_GetLength(self->csId);
            Message_ContinueTextbox(play, 0x1411);
            self->actor.speed = 10.0f;
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, 5, &self->animIndex);
            Math_Vec3f_Copy(&self->actor.world.pos, &self->csPos);
            Math_Vec3f_Copy(&self->actor.prevPos, &self->csPos);
            Math_Vec3s_Copy(&self->actor.world.rot, &self->csRot);
            Math_Vec3s_Copy(&self->actor.shape.rot, &self->csRot);
            self->actionFunc = (Unk564654ActionFunc)FUN_002a89d8;
        }
    }
}
}
