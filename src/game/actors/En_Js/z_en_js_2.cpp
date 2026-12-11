/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Js/z_en_js.c: EnJs_Destroy, which
 * calls func_809692A8 (z_en_js.cpp) out of line, where armcc would inline it in one unit. Body as mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - EnJs_Destroy switches on ENJS_GET_TYPE and passes ENJS_GET_TYPE to func_809692A8 where mm keeps it in paramsF,
 *   and after the switch it frees the skeleton with FUN_001fd148 (MM3D only). Its Collider_DestroyCylinder call is
 *   the game's `mov r0, #1` (armlink's --inline).
 * - func_80969400 is static: MM3D inlines it into EnJs_Destroy. It indexes its masksGivenOnMoon pointer where mm
 *   indexes gSaveContext.masksGivenOnMoon again, and clears the child's three bytes in one chained assignment (the
 *   game stores them last to first).
 * - func_80969748 is here for the same reason (it calls func_809692A8 out of line). It reads the item action with
 *   FUN_0046870c(play, 1) and no Message_GetState test first (mm tests TEXT_STATE_PAUSE_MENU), inlines
 *   EnJs_TakeMask (static), unequips item itemAction - 6 (mm 4; MM3D numbers the items differently), and tests the
 *   first mask range with itemAction <= PLAYER_IA_MASK_GIANT where mm has < PLAYER_IA_MASK_TRANSFORMATION_MIN; its
 *   last test is an else of itemAction > PLAYER_IA_NONE, written itemAction < PLAYER_IA_NONE (mm a separate
 *   itemAction <= PLAYER_IA_MINUS1). */
#include "game/actors/En_Js/z_en_js.h"

extern "C" {

static void func_80969400(s32 arg0) {
    u8* masksGivenOnMoon = gCommonData.masksGivenOnMoon;
    u8* temp_v0 = &masksGivenOnMoon[arg0 * 3];

    if ((arg0 >= 0) && (arg0 < 9)) {
        masksGivenOnMoon[0] &= ~temp_v0[0];
        masksGivenOnMoon[1] &= ~temp_v0[1];

        temp_v0[2] &= 0xF;
        masksGivenOnMoon[2] &= ~temp_v0[2];

        temp_v0[0] = temp_v0[1] = temp_v0[2] = 0;
    }
}

void EnJs_Destroy(Actor* thisx, PlayState* play) {
    EnJs* self = (EnJs*)thisx;

    Collider_DestroyCylinder(play, &self->collider);

    switch (ENJS_GET_TYPE(&self->actor)) {
        case 0:
            Play_DisableMotionBlur();
            break;

        case 5:
        case 6:
        case 7:
        case 8:
            if (!func_809692A8(ENJS_GET_TYPE(&self->actor))) {
                func_80969400(ENJS_GET_TYPE(&self->actor));
            }
            break;

        default:
            break;
    }
    FUN_001fd148(&self->skeleton.skelAnime);
}

#ifdef NON_MATCHING
// func_80969748, with EnJs_TakeMask inlined: 23 words off, all of them self and itemAction swapped (the game keeps self
// in r4 and itemAction in r5).
static void EnJs_TakeMask(s32 itemActions, s32 childType) {
    u8* masksGivenOnMoon = gCommonData.masksGivenOnMoon;
    s32 temp = 0;

    if ((childType >= 0) && (childType < 9)) {
        itemActions -= PLAYER_IA_MASK_MIN;
        childType *= 3;
        if (itemActions < 8) {
            masksGivenOnMoon[childType] |= 1 << itemActions;
            masksGivenOnMoon[temp] |= 1 << itemActions;
            return;
        }

        itemActions -= 8;
        childType++;
        temp++;
        if (itemActions < 8) {
            masksGivenOnMoon[childType] |= 1 << itemActions;
            masksGivenOnMoon[temp] |= 1 << itemActions;
            return;
        }

        itemActions -= 8;
        childType++;
        temp++;
        if (itemActions < 6) {
            masksGivenOnMoon[childType] |= 1 << itemActions;
            masksGivenOnMoon[temp] |= 1 << itemActions;
        }
    }
}

void func_80969748(EnJs* self, PlayState* play) {
    s32 itemAction;
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skeleton.skelAnime);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 6, 0x1838, 0x64);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    itemAction = FUN_0046870c(play, 1);

    if (itemAction != PLAYER_IA_NONE) {
        self->actionFunc = func_80969898;
    }
    if (itemAction > PLAYER_IA_NONE) {
        Message_CloseTextbox(play);
        if ((itemAction >= PLAYER_IA_MASK_MIN) && (itemAction <= PLAYER_IA_MASK_GIANT)) {
            EnJs_TakeMask(itemAction, ENJS_GET_TYPE(&self->actor));
            Inventory_UnequipItem(itemAction - 6);
            if (!func_809692A8(ENJS_GET_TYPE(&self->actor))) {
                player->actor.textId = 0x2212;
            } else {
                player->actor.textId = 0x2213;
            }
        } else if ((itemAction >= PLAYER_IA_MASK_TRANSFORMATION_MIN) && (itemAction <= PLAYER_IA_MASK_MAX)) {
            player->actor.textId = 0x2211;
        } else {
            player->actor.textId = 0x2210;
        }
    } else if (itemAction < PLAYER_IA_NONE) {
        Message_ContinueTextbox(play, 0x2216);
    }
}
#endif
}
