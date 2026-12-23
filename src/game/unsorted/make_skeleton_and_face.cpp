/* armcc 5.04 b82 matched TU. */
/* FUN_003187a8 (0x3187A8): makes the skeleton and its face animations and sets the draw function. FUN_0032cc68
 * (0x32CC68): makes the skeleton and its face animations, hides a joint and sets the draw function. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk3187A8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ FaceAnimations faceAnims;
    /* 0x474 */ char unk_474[0x19C];
    /* 0x610 */ SkelJoint jointTable[17];
    /* 0x984 */ SkelJoint morphTable[17];
} Unk3187A8;

extern "C" {

void FUN_003187a8(Unk3187A8* self, PlayState* play) {
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 11, (s32)self->jointTable, (s32)self->morphTable, 15);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.draw = (ActorFunc)FUN_0052ab44;
}

void FUN_0032cc68(Unk3187A8* self, PlayState* play) {
    FUN_00222064(&self->actor, play, &self->skelAnime, 0, 8, (s32)self->jointTable, (s32)self->morphTable, 17);
    FUN_0021aa14(self->skelAnime.model, 2);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.draw = (ActorFunc)FUN_0052d220;
}
}
