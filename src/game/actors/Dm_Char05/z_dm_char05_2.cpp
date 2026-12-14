/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Char05/z_dm_char05.c. FUN_004c4cec (mm's func_80AACD68) and
 * FUN_00491a1c (mm's func_80AACE5C). FUN_004ad7ec is the same copy with cue 570 and an id == 2 test
 * (mm's func_80AACAE4, without the frame test and Item_Give).
 * `this` is `self`. */
#include "game/actors/Dm_Char05/z_dm_char05.h"

#define CS_CMD_ACTOR_CUE_473 473
#define CS_CMD_ACTOR_CUE_518 518
#define CS_CMD_ACTOR_CUE_570 570

extern "C" {

void FUN_004c4cec(DmChar05* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_473)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_473);

        self->unk_18E = 1;
        self->unk_190.x = play->csCtx.actorCues[cueChannel]->startPos.x;
        self->unk_190.y = play->csCtx.actorCues[cueChannel]->startPos.y;
        self->unk_190.z = play->csCtx.actorCues[cueChannel]->startPos.z;
    }
}

void FUN_00491a1c(DmChar05* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_518)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_518);

        self->unk_18E = 1;
        self->unk_190.x = play->csCtx.actorCues[cueChannel]->startPos.x;
        self->unk_190.y = play->csCtx.actorCues[cueChannel]->startPos.y;
        self->unk_190.z = play->csCtx.actorCues[cueChannel]->startPos.z;
    }
}

// Cue 570. id == 2 copies the start position; any other id clears the flag. No Item_Give.
void FUN_004ad7ec(DmChar05* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_570)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_570);

        if (play->csCtx.actorCues[cueChannel]->id == 2) {
            self->unk_18E = 1;
            self->unk_190.x = play->csCtx.actorCues[cueChannel]->startPos.x;
            self->unk_190.y = play->csCtx.actorCues[cueChannel]->startPos.y;
            self->unk_190.z = play->csCtx.actorCues[cueChannel]->startPos.z;
        } else {
            self->unk_18E = 0;
        }
    }
}
}
