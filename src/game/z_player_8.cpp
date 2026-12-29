/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00219148, mm's Player_Action_24, and FUN_001fb9f8, mm's Player_Action_60, with their helpers inlined. `this` is
 * `self`. MM3D's: FUN_00219148 burns 17 parts of the body (0x2191DC), has other footsteps with the giant's mask
 * (0x2192E8) and plays a second sound without it when FUN_0020ba34 allows (0x2192B4 to 0x2192E4). FUN_001fb9f8 tests R
 * once more (0x1FBA3C), updates the animation before the other tests (0x1FBA60), tests the frame through FUN_0022dd30
 * (0x1FBA90), returns early when FUN_00220c90 or FUN_0022bdb8 does something (0x1FBC18 to 0x1FBC4C), and lets a Zora
 * sink from it (0x1FBB9C to 0x1FBC14). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// About 17 words off: the game tests the floor type's two limits one after the other (0x219198 to 0x2191A4). It matches
// with mm's test split into two ifs, whose only reason is the generated code, so it is ruled out.
static s32 Player_DecelerateToZero(Player* self) {
    return Math_StepToF(&self->speedXZ, 0.0f, R_DECELERATE_RATE / 100.0f);
}

static s32 func_808340AC(s32 floorType) {
    s32 temp_v0 = floorType - FLOOR_TYPE_2;

    if ((temp_v0 >= 0) && (temp_v0 <= 1)) {
        return temp_v0;
    }
    return -1;
}

static s32 func_808344C0(PlayState* play, Player* self) {
    s32 i = 0;

    while (i < ARRAY_COUNT(self->bodyFlameTimers)) {
        self->bodyFlameTimers[i] = FUN_001f7488(0, 200);
        i++;
    }

    self->bodyIsBurning = true;
    return FUN_0020dc5c(play, self);
}

static void Player_AnimSfx_PlayFloor(Player* self, u32 sfxId) {
    Player_PlaySfx(self, sfxId + self->unk_11EDC);
}

void FUN_00219148(Player* self, PlayState* play) {
    if ((self->transformation != PLAYER_FORM_GORON) && (self->actor.depthInWater <= 0.0f)) {
        if ((play->roomEnvironmentType == 3) || (D_0068D59C.floorType == FLOOR_TYPE_9) ||
            ((func_808340AC(D_0068D59C.floorType) >= 0) &&
             !SurfaceType_IsWallDamage(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId))) {
            func_808344C0(play, self);
        }
    }

    Player_DecelerateToZero(self);

    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        if (self == GET_PLAYER(play)) {
            FUN_0021f044(play, self);
        }
    } else if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)115) {
        if (self->currentMask == PLAYER_MASK_GIANT) {
            FUN_002316ec(self, D_00690B9C);
        } else {
            FUN_002316ec(self, D_00690B7C);
        }
    } else if ((self->skelAnime.unk_3C.animation == (struct AnimationHeader*)246) &&
               FUN_0022dc64(&self->skelAnime, 88.0f, 1.0f)) {
        Player_AnimSfx_PlayFloor(self, 0x1000051);
        if ((self->currentMask != PLAYER_MASK_GIANT) && FUN_0020ba34(self)) {
            Player_PlaySfx(self, 0x10001CE);
        }
    }
}
#endif

#ifdef NON_MATCHING
// About 16 words off: the game tests the held buttons with BICS (0x1FBA34), where CHECK_BTN_ALL gives MVN, ORR and CMN.
static void func_8082F164(Player* self, u16 button) {
    if ((self->transformation == PLAYER_FORM_ZORA) && CHECK_BTN_ALL(self->pad->buttonsHeld, button) &&
        CHECK_BTN_ANY(self->pad->buttonsHeld, PAD_R)) {
        self->stateFlags1 |= 0x10;
    }
}

static void func_8082DC64(PlayState* play, Player* self) {
    if ((self->subCamId != CAM_ID_NONE) && (play->cameraPtrs[self->subCamId] != NULL)) {
        self->subCamId = CAM_ID_NONE;
    }

    self->stateFlags2 &= ~(PLAYER_STATE2_400 | PLAYER_STATE2_800);
}

static void func_8082ECE0(Player* self) {
    GetItemEntry* giEntry = &D_0068F220[self->getItemId - 1];

    self->unk_11E92 = ABS_ALT(giEntry->gid);
}

void FUN_001fb9f8(Player* self, PlayState* play) {
    self->stateFlags2 |= PLAYER_STATE2_20;

    func_8082F164(self, PAD_R);
    if (PlayerAnimation_Update(play, &self->skelAnime) &&
        ((self->stateFlags1 & PLAYER_STATE1_400) || (FUN_0022dd30(&self->skelAnime, 1.0f) <= 0.0f) ||
         !FUN_00220c90(play, self, 1))) {
        if (!(self->stateFlags1 & PLAYER_STATE1_400) || FUN_00230e44(play, self)) {
            FUN_0022f6d4(play, self);
            FUN_00200ab4(play, self);
            func_8082DC64(play, self);
        }
    } else {
        if ((self->stateFlags1 & PLAYER_STATE1_400) && FUN_0022dc64(&self->skelAnime, 10.0f, 1.0f)) {
            func_8082ECE0(self);
            func_8082DC64(play, self);
        } else if (!(self->stateFlags1 & PLAYER_STATE1_400) && (self->transformation == PLAYER_FORM_ZORA) &&
                   ((self->currentBoots == PLAYER_BOOTS_ZORA_UNDERWATER) ||
                    CHECK_BTN_ANY(self->pad->buttonsPressed, PAD_B))) {
            self->currentBoots = PLAYER_BOOTS_ZORA_UNDERWATER;
            FUN_00200ab4(play, self);
            func_8082DC64(play, self);
            Player_PlaySfx(self, 0x1000065);
        } else {
            if (FUN_00220c90(play, self, 1)) {
                return;
            }
            if (FUN_0022bdb8(play, self, 0)) {
                return;
            }
            if (FUN_0022dc64(&self->skelAnime, 5.0f, 1.0f)) {
                Player_AnimSfx_PlayVoice(self, 0x1000803);
            }
        }
    }

    FUN_002112a0(self);
    func_8084748C(self, &self->speedXZ, self->actor.shape.rot.y, 0.0f);
}
#endif
}
