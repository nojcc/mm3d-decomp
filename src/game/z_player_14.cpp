/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * func_80839A84. func_80836D8C, func_80836DC0 and func_808373A4 are static: MM3D inlines them. `this` is
 * `self`.
 * MM3D's:
 * - func_80836DC0 also needs bit 0 of unk_12AED clear (0x1F009C to 0x1F00A8), and stores unk_B48 before shadowDraw
 *   (0x1F0194, 0x1F0198);
 * - func_80836D8C starts by giving the focus the shape's yaw (0x1F0158, 0x1F0164), where mm ends by giving the shape
 *   the focus's, and it leaves yaw alone;
 * - func_808373A4 also clears unk_B10[2] (0x1F00EC);
 * - unk_ADC is 6, mm's 4 (0x1F00C4), and both animations are 0x267 through FUN_00226e64 (0x1F00E8, 0x1F014C);
 * - FUN_001fe9bc (mm's func_80839ED0): for a human in view mode 3 it clears unk_11E3F (0x1FEA70 to 0x1FEA7C);
 *   leaving a view it also calls FUN_00224404 and FUN_002229bc (0x1FEA80 to 0x1FEA94), and it restores unk_11E3F
 *   while PLAYER_STATE1_100000 is set (0x1FEA98 to 0x1FEAF8);
 * - FUN_001d2ec8, FUN_001e9e2c and FUN_001f54f0 are where mm has Player_SetAction, Player_Action_93 and
 *   SurfaceType_IsFloorDekuFlower. */
#include "global.h"
#include "grezzo/unk_00729000.h"

static void func_80836D8C(Player* self) {
    self->actor.focus.rot.y = self->actor.shape.rot.y;
    self->actor.focus.rot.x = 0;
    self->actor.focus.rot.z = 0;
    self->headLimbRot.x = 0;
    self->headLimbRot.y = 0;
    self->headLimbRot.z = 0;
    self->upperLimbRot.x = 0;
    self->upperLimbRot.y = 0;
    self->upperLimbRot.z = 0;
}

// mm's
static bool func_8083213C(Player* self) {
    return (FUN_001efd08 == self->actionFunc) || (FUN_001e5b1c == self->actionFunc);
}

static s32 func_80836DC0(PlayState* play, Player* self) {
    if (((MREG(48) != 0) || FUN_001f54f0(&play->colCtx, self->actor.floorPoly, self->actor.floorBgId)) &&
        !(self->unk_12AED & 1)) {
        FUN_001d2ec8(play, self, (void*)FUN_001e9e2c, 0);
        self->stateFlags1 &= ~(PLAYER_STATE1_PARALLEL | PLAYER_STATE1_LOCK_ON_FORCED_TO_RELEASE);
        FUN_00226e64(play, self, 0x267, -6.0f);
        Player_StopHorizontalMovement(self);
        func_80836D8C(self);
        self->unk_B48 = -2000.0f;
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.shape.shadowScale = 13.0f;
        func_8082E1F0(self, NA_SE_PL_DEKUNUTS_IN_GRD);
        return true;
    }

    return false;
}

static void func_808373A4(PlayState* play, Player* self) {
    FUN_00226e64(play, self, 0x267, -6.0f);
    self->unk_B10[0] = 20000.0f;
    self->unk_B10[1] = 0x30000;
    self->unk_B10[2] = 0.0f;
    Player_PlaySfx(self, NA_SE_PL_DEKUNUTS_ATTACK);
}

extern "C" {

s32 func_80839A84(PlayState* play, Player* self) {
    if (self->transformation == PLAYER_FORM_DEKU) {
        if (func_80836DC0(play, self)) {
            return true;
        }
    } else {
        return false;
    }

    FUN_001d2ec8(play, self, (void*)Player_Action_95, 0);
    self->stateFlags1 &= ~(PLAYER_STATE1_PARALLEL | PLAYER_STATE1_LOCK_ON_FORCED_TO_RELEASE);
    self->unk_ADC = 6;
    func_808373A4(play, self);
    return true;
}

// mm's func_80839ED0.
void FUN_001fe9bc(Player* self, PlayState* play) {
    if (!(self->stateFlags3 & PLAYER_STATE3_80) && (FUN_001d8850 != self->actionFunc) && !func_8083213C(self)) {
        func_80836D8C(self);
        if (!(self->stateFlags1 & PLAYER_STATE1_TALKING)) {
            if (func_801242B4(self)) {
                FUN_00200ab4(play, self);
            } else {
                FUN_002265d0(self, play);
            }
        }
        if (self->viewMode < PLAYER_VIEW_5) {
            if ((self->transformation == PLAYER_FORM_HUMAN) && (self->viewMode == PLAYER_VIEW_3)) {
                self->unk_11E3F = 0;
            }
            self->viewMode = PLAYER_VIEW_NONE;
            FUN_00224404(&D_00729000);
            FUN_002229bc(play, 0);
        }
    }

    if ((self->unk_11E3F != 0) && (self->stateFlags1 & PLAYER_STATE1_100000)) {
        if (self->transformation == PLAYER_FORM_DEKU) {
            if (self->stateFlags1 & PLAYER_STATE1_PARALLEL) {
                self->unk_11E3F = D_0068D59C.unk_003;
            } else if (self->stateFlags1 & PLAYER_STATE1_Z_TARGETING) {
                self->unk_11E3F = D_0068D59C.unk_004;
            }
        } else {
            if (self->stateFlags1 & PLAYER_STATE1_PARALLEL) {
                self->unk_11E3F = D_0068D59C.unk_005;
            } else if (self->stateFlags1 & PLAYER_STATE1_Z_TARGETING) {
                self->unk_11E3F = D_0068D59C.unk_006;
            }
        }
    }

    self->stateFlags1 &= ~(PLAYER_STATE1_4 | PLAYER_STATE1_2000 | PLAYER_STATE1_4000 | PLAYER_STATE1_100000);
}
}
