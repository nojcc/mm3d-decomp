/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ge2/z_en_ge2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - SkelAnime_Update is FUN_004cfab0. EnGe2_ThrowPlayerOut is static: MM3D inlines it into EnGe2_CapturePlayer.
 *   After mm's transitionType it clears PlayState.unk_C535 (MM3D only).
 * - FUN_00260c60, FUN_00260cd8, FUN_00260d50 and FUN_00260dc8 are four byte-identical copies of mm's pirate
 *   ValidatePictograph (EnGe1, EnGe2, EnGe3 and EnKaizoku have that body), so none can be named; MM3D's distances
 *   are 800 and 1500 (mm's 400 and 1200). */
#include "game/actors/En_Ge2/z_en_ge2.h"

extern "C" {

static void EnGe2_ThrowPlayerOut(EnGe2* self, PlayState* play) {
    if (self->timer > 0) {
        self->timer--;
    } else if (play->nextEntrance != play->setupExitList[GERUDO_PURPLE_GET_EXIT(&self->actor)]) {
        play->nextEntrance = play->setupExitList[GERUDO_PURPLE_GET_EXIT(&self->actor)];
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = TRANS_TYPE_38;
        play->unk_C535 = 0;
    }
}

void EnGe2_TurnToPlayerFast(EnGe2* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x1000, 0x200);
}

void EnGe2_CapturePlayer(EnGe2* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 2, 0x400, 0x100);
    EnGe2_ThrowPlayerOut(self, play);
}

s32 FUN_00260c60(PlayState* play, Actor* thisx) {
    s32 ret = Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_GOOD, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                      800.0f, -1);

    ret |= Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_TOO_FAR, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                   1500.0f, -1);
    return ret;
}

s32 FUN_00260cd8(PlayState* play, Actor* thisx) {
    s32 ret = Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_GOOD, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                      800.0f, -1);

    ret |= Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_TOO_FAR, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                   1500.0f, -1);
    return ret;
}

s32 FUN_00260d50(PlayState* play, Actor* thisx) {
    s32 ret = Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_GOOD, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                      800.0f, -1);

    ret |= Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_TOO_FAR, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                   1500.0f, -1);
    return ret;
}

s32 FUN_00260dc8(PlayState* play, Actor* thisx) {
    s32 ret = Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_GOOD, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                      800.0f, -1);

    ret |= Snap_ValidatePictograph(play, thisx, PICTO_VALID_PIRATE_TOO_FAR, &thisx->focus.pos, &thisx->shape.rot, 10.0f,
                                   1500.0f, -1);
    return ret;
}
}
