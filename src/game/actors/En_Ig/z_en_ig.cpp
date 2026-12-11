/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ig/z_en_ig.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's frame count:
 * func_80BF2BD4 waits 30 frames (mm's 20). func_80BF16C8 and func_80BF1744 are static (MM3D inlines them into
 * func_80BF17BC), and MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1). */
#include "game/actors/En_Ig/z_en_ig.h"

extern "C" {

static s32 func_80BF16C8(EnIg* self, s16 csId) {
    s32 ret = false;

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(csId, 1);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        ret = true;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
    return ret;
}

static s16 func_80BF1744(EnIg* self, s32 numCutscenes) {
    s16 csId = CS_ID_NONE;
    s32 i;

    if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
        csId = self->actor.child->csId;
        for (i = 0; i < numCutscenes; i++) {
            csId = CutsceneManager_GetAdditionalCsId(csId);
        }
    }
    return csId;
}

s32 func_80BF17BC(Actor* thisx, PlayState* play) {
    EnIg* self = (EnIg*)thisx;
    s16 csId;
    s32 ret;

    csId = func_80BF1744(self, 0);
    ret = false;

    switch (self->unk_3F6) {
        case 0:
            if (!func_80BF16C8(self, csId)) {
                break;
            }
            FALLTHROUGH;
        case 2:
        case 4:
            if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)),
                                      self->actor.child);
            }
            self->unk_3F6++;
            ret = true;
            break;

        case 1:
        case 3:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_ROOM_KEY) && (self->unk_3F6 == 3)) {
                CutsceneManager_Stop(csId);
                self->unk_3F6 = 5;
            } else {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), &self->actor);
            }
            self->unk_3F6++;
            ret = true;
            break;

        case 5:
            CutsceneManager_Stop(csId);
            self->unk_3F6++;
            ret = true;
            break;

        default:
            break;
    }
    return ret;
}

void func_80BF2BD4(EnIg* self, PlayState* play) {
    s16 yaw;
    Vec3f sp38;
    Vec3f sp2C;

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_3D0, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->unk_3D0 &= ~0x20;
        self->unk_3D0 |= 0x200;
        self->unk_3EE = 30;
        self->msgScriptPos = 0;
        self->actionFunc = func_80BF2AF8;
    } else if (((self->scheduleResult != 2) && (self->scheduleResult != 4)) &&
               ((self->unk_2A8 != NULL) && (self->unk_2A8->update != NULL))) {
        Math_Vec3f_Copy(&sp38, &self->unk_2A8->world.pos);
        Math_Vec3f_Copy(&sp2C, &self->actor.world.pos);
        yaw = Math_Vec3f_Yaw(&sp2C, &sp38);
        Math_ApproachS(&self->actor.shape.rot.y, yaw, 4, 0x2AA8);
    }
}

#ifdef NON_MATCHING
// 6 words off: in the inlined Actor_GetObjectZARInfo the game holds the slot stride 43 in r2 and loads the objectCtx
// offset into r1 before the multiply; here the stride takes r1 and the load comes after.
void EnIg_Init(Actor* thisx, PlayState* play) {
    EnIg* self = (EnIg*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 28.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)-1, self->jointTable, self->morphTable, OBJECT_DAI_LIMB_MAX);
    SkelAnime_SetFaceAnimations(self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    self->animIndex = ENIG_ANIM_NONE;
    EnIg_ChangeAnim(self, ENIG_ANIM_0);
    Collider_InitAndSetCylinder(play, &self->collider1, &self->actor, &sEnIgCylinderInit);
    Collider_InitAndSetSphere(play, &self->collider2, &self->actor, &sEnIgSphereInit);
    CollisionCheck_SetInfo2(&self->actor.colChkInfo, DamageTable_Get(0x16), &sEnIgColChkInfoInit);
    Actor_SetScale(&self->actor, 0.01f);
    self->scheduleResult = 0;
    self->actor.gravity = 0.0f;
    self->actionFunc = func_80BF2AF8;
    self->actionFunc(self, play);
}
#endif
}
