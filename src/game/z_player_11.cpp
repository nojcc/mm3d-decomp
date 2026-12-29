/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_0022ed3c is mm's Player_Action_45, with func_8083DEE4, func_8083E14C, func_8083E758, func_8083E234 and
 * func_8083E28C inlined (static here, as the game keeps no copy). `this` is `self`. MM3D's: Player_ActionHandler_13
 * (FUN_001e2e88) is tried first and ends the action (0x22ED54 to 0x22EDA0); the button is tested as any of A (0x22EE18,
 * tst, where mm asks for all of it, one bit either way); and the actor at the wall may not be 0xDE with a value other
 * than 0 at +0x214 (0x22EE48). */
#include "z3Dplayer.h"
#include "global.h"

struct Unk0022ED3CActorDE {
    /* 0x000 */ char unk_000[0x214];
    /* 0x214 */ f32 unk_214;
};

extern "C" {

#ifdef NON_MATCHING
// About 1 words off.
static inline void func_8083DEE4(PlayState* play, Player* self) {
    f32 temp_fv0 = self->ageProperties->wallCheckRadius;

    FUN_00234da8(play, self, 268 * 0.1f, temp_fv0 + 5.0f, temp_fv0 + 15.0f, 0.0f);
}

static inline s32 func_8083E14C(PlayState* play, Player* self) {
    if ((self->actor.bgCheckFlags & 0x200) &&
        ((self->stateFlags2 & PLAYER_STATE2_10) || CHECK_BTN_ANY(self->pad->buttonsHeld, PAD_A))) {
        DynaPolyActor* var_v1 = NULL;

        if (self->actor.wallBgId != BGCHECK_SCENE) {
            var_v1 = DynaPoly_GetActor(&play->colCtx, self->actor.wallBgId);
        }

        if (&var_v1->actor == self->rightHandActor &&
            (var_v1->actor.id != 0xDE || ((Unk0022ED3CActorDE*)var_v1)->unk_214 == 0.0f)) {
            if (self->stateFlags2 & PLAYER_STATE2_10) {
                return true;
            }
            return false;
        }
    }

    FUN_0023d728(self, play);
    FUN_0022c284(play, self, 0x130);
    self->stateFlags2 &= ~PLAYER_STATE2_10;
    return true;
}

static inline s32 func_8083E758(Player* self, f32* arg1, s16* arg2) {
    f32 temp_fv0;
    u16 temp_v0;
    s16 var_v1;

    var_v1 = *arg2 - self->actor.shape.rot.y;
    temp_v0 = ABS_ALT(var_v1);
    temp_fv0 = Math_CosS(temp_v0);
    *arg1 *= temp_fv0;

    if (*arg1 != 0) {
        if (temp_fv0 > 0.0f) {
            return 1;
        }
        return -1;
    }
    return 0;
}

static inline void func_8083E234(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_0023a088, 0);
    FUN_0022c284(play, self, 0x12E);
    self->stateFlags2 |= PLAYER_STATE2_10;
}

static inline void func_8083E28C(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_00239c2c, 0);
    FUN_0022c284(play, self, D_0068E024[34][self->modelAnimType]);
    self->stateFlags2 |= PLAYER_STATE2_10;
}

void FUN_0022ed3c(Player* self, PlayState* play) {
    f32 speedTarget;
    s16 yawTarget;
    s32 temp_v0;

    if ((self->lookFlags & 0x100000) && FUN_001e2e88(self, play)) {
        FUN_0023d728(self, play);
        self->stateFlags2 &= ~PLAYER_STATE2_10;
        self->lookFlags &= ~0x100000;
        return;
    }

    self->stateFlags2 |= (PLAYER_STATE2_1 | PLAYER_STATE2_40 | (1 << 8));
    func_8083DEE4(play, self);

    if (PlayerAnimation_Update(play, &self->skelAnime) && !func_8083E14C(play, self)) {
        Player_GetMovementSpeedAndYaw(self, &speedTarget, &yawTarget, 0.0f, play);
        temp_v0 = func_8083E758(self, &speedTarget, &yawTarget);
        if (temp_v0 > 0) {
            func_8083E234(self, play);
        } else if (temp_v0 < 0) {
            func_8083E28C(self, play);
        }
    }
}
#endif
}
