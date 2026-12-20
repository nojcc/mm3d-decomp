/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Encount3/z_en_encount3.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D keeps mm's file-level D_809AD810 in PlayState, and func_809AD084
 * returns early when the player is out of range: MM3D's test is an ordered greater-than (bgt), which mm's negated
 * less-than inside the condition does not give. EnEncount3_Init (NON_MATCHING) makes MM3D's model. */
#include "game/actors/En_Encount3/z_en_encount3.h"

extern "C" {

#ifdef NON_MATCHING
// 35 words off: unk14A is stored through this + 0x100 where armcc loads 0x1FE from the pool, and the game calls
// FUN_001f269c before it loads the model's material animation for SetAnim (armcc loads it first, as in
// BgFireWall_Init). MM3D's: the model is made with FUN_001f4fec and plays CMAB 0, looped at speed 1, and the timer is
// 45 (mm's 30).
static void func_809AD058(EnEncount3* self) {
    self->childActorId = ACTOR_EN_JSO;
    self->unk150 = 1;
    self->timer = 45;
    self->actionFunc = func_809AD084;
}

void EnEncount3_Init(Actor* thisx, PlayState* play) {
    EnEncount3* self = (EnEncount3*)thisx;
    ZARInfo* zarInfo;

    self->unk14A = ENCOUNT3_GET_SPAWN_INDEX(thisx);
    self->childParams = ENCOUNT3_GET_PARAM_F80(thisx);
    self->switchFlag = ENCOUNT3_GET_SWITCH_FLAG(thisx);
    self->csId = self->actor.csId;
    self->unk16C = ENCOUNT3_GET_ROTZ(thisx) * 10.0f;
    if (self->unk16C < 10.0f) {
        self->unk16C = 10.0f;
    } else if (self->unk16C > 1000.0f) {
        self->unk16C = 1000.0f;
    }
    if (self->switchFlag == ENCOUNT3_SWITCH_FLAG_NONE) {
        self->switchFlag = SWITCH_FLAG_NONE;
    }
    if ((self->switchFlag > SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
    }
    zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 0, NULL);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 0));
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(1.0f);
    self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    func_809AD058(self);
}
#endif

void func_809AD084(EnEncount3* self, PlayState* play) {
    if ((self->switchFlag > SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) {
        Actor_Kill(&self->actor);
        return;
    }
    if (self->actor.xzDistToPlayer > self->unk16C) {
        return;
    }
    if ((Player_GetMask(play) == PLAYER_MASK_GARO) && !play->unk_CE04) {
        if (self->timer > 0) {
            self->timer--;
        } else {
            self->child =
                Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, self->childActorId, self->actor.world.pos.x,
                                   self->actor.world.pos.y, self->actor.world.pos.z, 0, 0, 0, self->childParams);
            if (self->child != NULL) {
                self->unk14E++;
                play->unk_CE04 = true;
                self->actionFunc = func_809AD194;
            }
        }
    }
}

void func_809AD1EC(EnEncount3* self, PlayState* play) {
    if (self->unk174 < 0.002f) {
        play->unk_CE04 = false;
        Actor_Kill(&self->actor);
    }
}
}
