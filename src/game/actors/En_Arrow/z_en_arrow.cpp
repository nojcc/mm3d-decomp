/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Arrow/z_en_arrow.c.
 * FUN_0025a198 is mm's func_8088B6B0: 0x318680 compares the action with it where mm does. MM3D's differences: in
 * water it does not call FUN_003184f4, mm's func_8088AA98 (0x25A1C0); out of it, it calls FUN_002b42b4 first, and with
 * unk_262 set it ends instead (0x25A1D8). To end, it sets the action FUN_001efc54 and calls it (0x25A1E4, 0x25A22C)
 * where mm calls Actor_Kill. FUN_001efc54 (0x1EFC54) kills the actor unless the player is busy. Written from the game's
 * code. */
#include "game/actors/En_Arrow/z_en_arrow.h"
#include "z3Dui.h"

extern "C" {

void FUN_001efc54(EnArrow* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & (PLAYER_STATE1_TALKING | PLAYER_STATE1_DEAD | PLAYER_STATE1_200 | PLAYER_STATE1_400 |
                                 PLAYER_STATE1_10000000 | PLAYER_STATE1_20000000))) {
        Actor_Kill(&self->actor);
    }
}

void FUN_0025a198(EnArrow* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Actor_MoveWithGravity(&self->actor);

    if (!(self->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        FUN_002b42b4(self, play);

        if (self->unk_262) {
            self->actionFunc = FUN_001efc54;
            FUN_001efc54(self, play);
        } else {
            FUN_003184f4(self, play);
        }
    }

    if (DECR(self->unk_260) == 0) {
        self->actionFunc = FUN_001efc54;
        FUN_001efc54(self, play);
    }
}

#ifdef NON_MATCHING
// func_8088A594. About 13 words off: the order of the constants 14.0f and 15.0f (0x257FD0) and of the loads for
// Math_SmoothStepToF (0x258000), and a comparison the other way round (0x258240). MM3D's: the bubble grows to 15 by the
// data at 0x670048 (0x257FE8), and a small one deflates in FUN_002aca4c (0x2580D0).
static inline void EnArrow_UpdateBubbleAnim(EnArrow* self) {
    self->unk_314.Update();
    if (self->unk_148 <= D_00670030.unk_00) {
        self->unk_148++;
    }
}

static void func_8088A514(EnArrow* self) {
    f32 temp_f0 = self->unk_144;

    if (self->unk_260 < D_00670030.unk_04) {
        temp_f0 *= 1.0f - FUN_001ee2a0(((f32)(D_00670030.unk_04 - self->unk_260) / D_00670030.unk_04) * 64.0f);
    }
    Actor_SetSpeeds(&self->actor, CLAMP(temp_f0, D_00670030.unk_14, 80.0f));
}

void func_8088A594(EnArrow* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actor.parent != NULL) {
        if (self->actor.params == ARROW_TYPE_DEKU_BUBBLE) {
            if (Math_SmoothStepToF(&self->unk_144, 15.0f, D_00670030.unk_18, 1.8f, 0.0f) > 0.5f) {
                Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_DEKUNUTS_BUBLE_BREATH);
            }

            if (self->unk_144 >= 14.0f) {
                EnArrow_UpdateBubbleAnim(self);
            }
        }
    } else {
        if ((self->actor.params != ARROW_TYPE_DEKU_NUT) && (player->unk_D57 == 0)) {
            if (self->actor.params == ARROW_TYPE_DEKU_BUBBLE) {
                Magic_Reset(play);
            }
            self->actionFunc = FUN_001efc54;
            FUN_001efc54(self, play);
            return;
        }

        if ((self->actor.params == ARROW_TYPE_DEKU_BUBBLE) && (self->unk_144 < 14.0f)) {
            Magic_Reset(play);
            self->actionFunc = FUN_002aca4c;
            self->unk_2F8 = self->unk_144 / 6.0f;
            return;
        }

        switch (self->actor.params) {
            case ARROW_TYPE_SLINGSHOT:
                Player_PlaySfx(player, NA_SE_IT_SLING_SHOT);
                break;

            case ARROW_TYPE_NORMAL_LIT:
            case ARROW_TYPE_NORMAL_HORSE:
            case ARROW_TYPE_NORMAL:
                Player_PlaySfx(player, NA_SE_IT_ARROW_SHOT);
                break;

            case ARROW_TYPE_FIRE:
            case ARROW_TYPE_ICE:
            case ARROW_TYPE_LIGHT:
                Player_PlaySfx(player, NA_SE_IT_MAGIC_ARROW_SHOT);
                FALLTHROUGH;
            case ARROW_TYPE_DEKU_BUBBLE:
                Player_PlaySfx(player, NA_SE_PL_DEKUNUTS_FIRE);
                break;

            default:
                break;
        }

        self->actionFunc = FUN_0057efa4;
        Math_Vec3f_Copy(&self->unk_228, &self->actor.world.pos);

        if (self->actor.params == ARROW_TYPE_DEKU_BUBBLE) {
            FUN_001786f4(UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
            FUN_00334a68(play);
            self->unk_144 = 15.0f;
            self->unk_260 = 52;
            func_8088A514(self);
            EnArrow_UpdateBubbleAnim(self);
            Magic_Reset(play);
        } else if (!ARROW_IS_ARROW(self->actor.params)) {
            if ((self->actor.params == ARROW_TYPE_DEKU_NUT) && (self->actor.world.rot.x < 0)) {
                Actor_SetScale(&self->actor, 0.009f);
                self->unk_260 = 60;
            } else {
                Actor_SetSpeeds(&self->actor, 80.0f);
                self->unk_260 = 23;
            }
            self->actor.shape.rot.x = 0;
            self->actor.shape.rot.y = 0;
            self->actor.shape.rot.z = 0;
        } else {
            Actor_SetSpeeds(&self->actor, 150.0f);
            self->unk_260 = 24;
            if (play->sceneNum == SCENE_INISIE_BS) {
                self->unk_260 = 48;
            }
            if (self->actor.params >= ARROW_TYPE_FIRE) {
                FUN_00334a68(play);
            }
        }
    }
}
#endif
}
