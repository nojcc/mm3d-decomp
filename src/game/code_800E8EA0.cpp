/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/code_800E8EA0.c.
 * Function bodies unchanged, but for Actor_TrackPlayer: it takes the focus position as Vec3fArg, copies each vector
 * through core registers (0x54AAB4 to 0x54AACC, 0x54ABA4 to 0x54ABD8; CopyVec3f, and three CopyF32 for the player's
 * focus position), and calls FUN_001b2650 where mm reads gDbgCamEnabled (0x54AADC, 0x54AB94). */
#include "global.h"
#include "copy_vec3f.h"

extern "C" {

s32 Actor_TrackNone(Vec3s* headRot, Vec3s* torsoRot) {
    Math_SmoothStepToS(&headRot->y, 0, 6, 0x1838, 0x64);
    Math_SmoothStepToS(&headRot->x, 0, 6, 0x1838, 0x64);
    Math_SmoothStepToS(&torsoRot->y, 0, 6, 0x1838, 0x64);
    Math_SmoothStepToS(&torsoRot->x, 0, 6, 0x1838, 0x64);
    return true;
}

void Actor_ContinueText(PlayState* play, Actor* actor, u16 textId) {
    Message_ContinueTextbox(play, textId);
    actor->textId = textId;
}
}

s32 Actor_TrackPlayer(PlayState* play, Actor* actor, Vec3s* headRot, Vec3s* torsoRot, Vec3fArg focusPos) {
    Player* player = GET_PLAYER(play);
    s16 yaw;
    Vec3f target;

    CopyVec3f(&actor->focus.pos, &focusPos);

    if (!((play->csCtx.state != CS_STATE_IDLE) || FUN_001b2650())) {
        yaw = ABS_ALT(BINANG_SUB(actor->yawTowardsPlayer, actor->shape.rot.y));
        if (yaw >= 0x4300) {
            Actor_TrackNone(headRot, torsoRot);
            return false;
        }
    }

    if ((play->csCtx.state != CS_STATE_IDLE) || FUN_001b2650()) {
        CopyVec3f(&target, &play->view.eye);
    } else {
        CopyF32(&target.x, &player->actor.focus.pos.x);
        CopyF32(&target.y, &player->actor.focus.pos.y);
        CopyF32(&target.z, &player->actor.focus.pos.z);
    }

    Actor_TrackPoint(actor, &target, headRot, torsoRot);

    return true;
}
