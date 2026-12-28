/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_demo.c. Function bodies unchanged; MM3D's CutsceneContext is in include/z3Dcutscene.h, and its
 * sCueTypeList has 16 cue channels where mm's has 10.
 * CutsceneHandler_StartManual and CutsceneHandler_StartScript: MM3D calls ShrinkWindow_Letterbox_SetSizeTarget with 0
 * where mm passes 32, and the cutscene-flag call is FUN_001b2574 (unnamed, called
 * where mm calls Audio_SetCutsceneFlag). CutsceneHandler_RunScript calls Cutscene_ProcessCommands where mm calls
 * Cutscene_ProcessScript.
 * FUN_0031aa18 (0x31AA18): mm's Cutscene_StopManual is a candidate. As there, the state is set to stop unless the
 * cutscene is unstoppable, but MM3D then clears csCtx->unk_265, calls FUN_001c10f0 on the cutscene camera when there is
 * one and FUN_001b2574(false), and sets the state to idle, whatever it was (0x31AA38-0x31AA50).
 */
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

s32 Cutscene_GetCueChannel(PlayState* play, u16 cueType) {
    s32 i;
    s32 cueChannel = -1;

    for (i = 0; i < ARRAY_COUNT(sCueTypeList); i++) {
        if (cueType == sCueTypeList[i]) {
            cueChannel = i;
        }
    }

    return cueChannel;
}

s32 Cutscene_IsCueInChannel(PlayState* play, u16 cueType) {
    if (play->csCtx.state != CS_STATE_IDLE) {
        s32 cueChannel = Cutscene_GetCueChannel(play, cueType);

        if (cueChannel != -1) {
            return play->csCtx.actorCues[cueChannel] != NULL;
        }
    }
    return false;
}

static s32 Cutscene_StepTimer(PlayState* play, CutsceneContext* csCtx, f32 target) {
    return Math_StepToF(&csCtx->timer, target, 0.1f);
}

void CutsceneHandler_StartManual(PlayState* play, CutsceneContext* csCtx) {
    Interface_SetHudVisibility(1); // HUD_VISIBILITY_NONE
    ShrinkWindow_Letterbox_SetSizeTarget(0);

    if (Cutscene_StepTimer(play, csCtx, 1.0f)) {
        FUN_001b2574(true);
        csCtx->state++; // CS_STATE_RUN
    }
}

static void CutsceneHandler_RunScript(PlayState* play, CutsceneContext* csCtx) {
    if (gCommonData.save.cutsceneIndex >= 0xFFF0) {
        csCtx->curFrame++;
        Cutscene_ProcessCommands(play, csCtx, play->csCtx.script);
    }
}

void CutsceneHandler_StartScript(PlayState* play, CutsceneContext* csCtx) {
    CutsceneHandler_RunScript(play, csCtx);
    Interface_SetHudVisibility(1); // HUD_VISIBILITY_NONE
    ShrinkWindow_Letterbox_SetSizeTarget(0);

    if (Cutscene_StepTimer(play, csCtx, 1.0f)) {
        FUN_001b2574(true);
        csCtx->state++; // CS_STATE_RUN
    }
}

void FUN_0031aa18(PlayState* play, CutsceneContext* csCtx) {
    if (csCtx->state != CS_STATE_RUN_UNSTOPPABLE) {
        csCtx->state = CS_STATE_STOP;
    }

    csCtx->unk_265[0] = 0;

    if (sCutsceneCameraInfo.camera != NULL) {
        FUN_001c10f0(sCutsceneCameraInfo.camera);
    }

    FUN_001b2574(false);
    csCtx->state = CS_STATE_IDLE;
}

void Cutscene_StartManual(PlayState* play, CutsceneContext* csCtx) {
    csCtx->state = CS_STATE_START;
    csCtx->playerCue = NULL;
}

u8 FUN_0023d63c(PlayState* play) {
    CutsceneContext* csCtx = &play->csCtx;

    return csCtx->state;
}
}
