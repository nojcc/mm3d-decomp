/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_002d4d3c is mm's Player_ActionHandler_0, with func_80831814 inlined, and FUN_001e5c90 its
 * Player_Action_PlantMagicBean. `this` is `self`. MM3D's: FUN_002d4d3c calls FUN_001e74a0 first (0x2D4D48); looking
 * around is asked for by flag 4 of unk_129D0[1], for the player only (0x2D4DA8 to 0x2D4DC4), and refused with
 * PLAYER_STATE3_40 when the camera can't aim, except in view mode 3 (0x2D4DC8 to 0x2D4E04); with the pictograph box
 * the view mode is 2, by a second copy of func_80831814 (0x2D4E0C, 0x2D4EBC), which also calls FUN_001f59d0 and
 * FUN_002229bc (0x2D4EA0).
 * FUN_001e5c90's animations are numbers (0x1E5CA8), as are its groups 31 to 33 (0x1E5CC0, 0x1E5D54, 0x1E5D78).
 * mm's tests of tatlTextId and of Player_CheckHostileLockOn are not in FUN_002d4d3c.
 * FUN_00541cf0 is mm's Player_Action_41, with func_808313A8, func_8082DE50 (its two calls are written in it) and
 * func_80831814 inlined. MM3D's: a bomb (0x541DB0) also gets the player's rise of the last frame less 4 as its
 * velocity (0x541DB8 to 0x541DC8). FUN_0022dc64 with a speed of 1.0f is where mm has
 * PlayerAnimation_OnFrame (0x541D70). */
#include "z3Dplayer.h"
#include "global.h"
#include "grezzo/unk_00729000.h"

extern "C" {

static s32 func_80831814(Player* self, PlayState* play, s32 arg2) {
    if (!(self->stateFlags1 &
          (PLAYER_STATE1_4 | PLAYER_STATE1_CARRYING_ACTOR | PLAYER_STATE1_2000 | PLAYER_STATE1_4000))) {
        if (Camera_CheckValidMode(Play_GetCamera(play, CAM_ID_MAIN), CAM_MODE_FIRSTPERSON) != 0) {
            if ((self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
                (func_801242B4(self) && (self->actor.depthInWater < self->ageProperties->unk_2C))) {
                self->viewMode = arg2;
                FUN_001f59d0(&D_00729000);
                FUN_002229bc(play, 1);
                return true;
            }
        }
    }
    return false;
}

s32 FUN_002d4d3c(Player* self, PlayState* play) {
    FUN_001e74a0(self, play);

    if (self->viewMode != PLAYER_VIEW_NONE) {
        FUN_001e2e88(self, play);
        return true;
    } else if ((self->focusActor != NULL) &&
               (CHECK_FLAG_ALL(self->focusActor->flags, ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_TALK_WITH_C_UP) ||
                (self->focusActor->hintId != 0xFF))) {
        self->stateFlags2 |= PLAYER_STATE2_200000;
    } else if ((self->actor.category == ACTORCAT_PLAYER) && (self->unk_129D0[1] & 4)) {
        if ((self->stateFlags3 & PLAYER_STATE3_40) &&
            !Camera_CheckValidMode(Play_GetCamera(play, CAM_ID_MAIN), CAM_MODE_BOWARROW) &&
            (self->viewMode != PLAYER_VIEW_3)) {
            Audio_PlaySfx(0x1000772);
        } else if (Inventory_GetSlotItem(SLOT_PICTOGRAPH_BOX) == ITEM_NONE) {
            if (!func_80831814(self, play, PLAYER_VIEW_FIRST_PERSON)) {
                Audio_PlaySfx(0x1000772);
            }
        } else if (!func_80831814(self, play, 2)) {
            Audio_PlaySfx(0x1000772);
        }
    }
    return false;
}

// mm's Player_Anim_PlayLoopOnceFinished.
static inline s32 Player_Anim_PlayLoopOnceFinished(PlayState* play, Player* self, s32 anim) {
    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_00231990(play, self, anim);
        return true;
    } else {
        return false;
    }
}

void FUN_001e5c90(Player* self, PlayState* play) {
    if (self->skelAnime.unk_3C.animation == 213) {
        if (PlayerAnimation_Update(play, &self->skelAnime)) {
            FUN_0022ad20(self);
            FUN_00226e64(play, self, D_0068E024[31][self->modelAnimType], -6.0f);
        }
    } else {
        Player_Anim_PlayLoopOnceFinished(play, self, D_0068E024[32][self->modelAnimType]);
    }

    if (DECR(self->av2.actionVar2) == 0) {
        if (!FUN_001e2e88(self, play)) {
            FUN_0022c1cc(self, D_0068E024[33][self->modelAnimType], play);
        }

        self->actor.flags &= ~ACTOR_FLAG_TALK;
        Camera_SetFinishedFlag(Play_GetCamera(play, CAM_ID_MAIN));
    }
}

static s32 func_808313A8(PlayState* play, Player* self, Actor* actor) {
    if (actor == NULL) {
        FUN_0020bea8(play, self);
        FUN_00211734(play, self);
        FUN_002265d0(self, play);
        return true;
    }
    return false;
}

void FUN_00541cf0(Player* self, PlayState* play) {
    Player_DecelerateToZero(self);

    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_002265d0(self, play);
    } else if (FUN_0022dc64(&self->skelAnime, 4.0f, 1.0f)) {
        Actor* heldActor = self->heldActor;

        if (!func_808313A8(play, self, heldActor)) {
            heldActor->velocity.y = 0.0f;
            heldActor->speed = 0.0f;
            FUN_001f1664(play, self);

            if (heldActor->id == ACTOR_EN_BOM_CHU) {
                func_80831814(self, play, PLAYER_VIEW_NONE);
            } else if (heldActor->id == ACTOR_EN_BOM) {
                heldActor->velocity.y = self->actor.world.pos.y - self->actor.prevPos.y - 4.0f;
            }
        }
    }
}
}
