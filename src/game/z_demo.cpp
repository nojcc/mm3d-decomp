/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_demo.c.
 * Function body unchanged; MM3D's CutsceneContext is in include/z3Dcutscene.h. */
#include "global.h"

extern "C" {

void Cutscene_ActorTranslateAndYawSmooth(Actor* actor, PlayState* play, s32 cueChannel) {
    Vec3f startPos;
    Vec3f endPos;
    CsCmdActorCue* cue;
    f32 lerp;

    startPos.x = play->csCtx.actorCues[cueChannel]->startPos.x;
    startPos.y = play->csCtx.actorCues[cueChannel]->startPos.y;
    startPos.z = play->csCtx.actorCues[cueChannel]->startPos.z;
    endPos.x = play->csCtx.actorCues[cueChannel]->endPos.x;
    endPos.y = play->csCtx.actorCues[cueChannel]->endPos.y;
    endPos.z = play->csCtx.actorCues[cueChannel]->endPos.z;

    cue = play->csCtx.actorCues[cueChannel];
    lerp = Environment_LerpWeight(cue->endFrame, cue->startFrame, play->csCtx.curFrame);

    VEC3F_LERPIMPDST(&actor->world.pos, &startPos, &endPos, lerp);

    Math_SmoothStepToS(&actor->world.rot.y, Math_Vec3f_Yaw(&startPos, &endPos), 10, 0x3E8, 1);
    actor->shape.rot.y = actor->world.rot.y;
}

u8 Cutscene_IsPlaying(PlayState* play) {
    return (gCommonData.cutsceneTrigger != 0) || (play->csCtx.state != CS_STATE_IDLE);
}
}
