/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Gs/z_en_gs.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. func_80997D38 also skips the talk offer when the player's actor flags have bit 29 set.
 * func_80997D14 is static: MM3D inlines it into func_809989F4. */
#include "game/actors/En_Gs/z_en_gs.h"

extern "C" {

static f32 D_8099A408[] = { 40.0f, 60.0f, 40.0f, 40.0f };

#define ENGS_2 2

void func_80997D38(EnGs* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_NONE) && !(player->actor.flags & (1 << 29))) {
        if (self->actor.xzDistToPlayer <= D_8099A408[self->actor.params]) {
            SubS_OfferTalkExchangeFacing(&self->actor, play, D_8099A408[self->actor.params],
                                         D_8099A408[self->actor.params], PLAYER_IA_NONE, 0x2000, 0x2000);
        }
    }

    if (self->actor.params != ENGS_2) {
        Actor_OfferOcarinaInteraction(&self->actor, play, 100.0f, 100.0f);
    }
}

static void func_80998040(EnGs* self, PlayState* play) {
    Message_DisplayOcarinaStaff(play, OCARINA_ACTION_FREE_PLAY);
    self->actionFunc = func_8099807C;
}

void func_80997FF0(EnGs* self, PlayState* play) {
    if (SubS_StartCutscene(&self->actor, play->playerCsIds[PLAYER_CS_ID_ITEM_OCARINA], CS_ID_NONE,
                           SUBS_CUTSCENE_NORMAL)) {
        func_80998040(self, play);
    }
}

f32 func_80998334(EnGs* self, PlayState* play, f32* arg2, f32* arg3, s16* arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8,
                  s32 arg9) {
    f32 sp2C = Math_SmoothStepToF(arg2, *arg3, arg5, arg6, arg7);
    if (arg9 == 0) {
        sp2C = Math_SmoothStepToF(arg2, *arg3, arg5, arg6, arg7);
        self->unk_270[0].x = (sinf(DEG_TO_RAD((*arg4 % arg8) * (1.0f / arg8) * 360.0f)) * *arg2) + 1.0f;
        self->unk_270[0].y = 1.0f - (sinf(DEG_TO_RAD((*arg4 % arg8) * (1.0f / arg8) * 360.0f)) * *arg2);
        (*arg4)++;
    }
    return sp2C;
}

void func_80999A8C(EnGs* self, PlayState* play) {
    if (self->unk_294-- <= 0) {
        Actor_Kill(&self->actor);
    }
}

static void func_80997D14(EnGs* self, PlayState* play) {
    self->unk_25A &= ~0x200;
    self->actionFunc = func_80997D38;
}

void func_809989F4(EnGs* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        func_80997D14(self, play);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->getItemId, self->actor.xzDistToPlayer,
                           self->actor.playerHeightRel);
    }
}
}
