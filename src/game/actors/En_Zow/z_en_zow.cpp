/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zow/z_en_zow.c.
 * func_80BDD79C. `this` is `self`. The counter test is `> 5`, mm's `>= 6`, and the water line is
 * pos.y + depth + -180. func_80BDD634 (NON_MATCHING) is mm's, with func_80BDD154 and func_80BDD1E0 inlined. */
#include "game/actors/En_Zow/z_en_zow.h"

extern "C" {

void func_80BDD79C(EnZow* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 400.0f) {
        self->actor.velocity.y = 4.0f;
        self->actionFunc = func_80BDD6BC;
    }

    if (self->unk_2CE > 5) {
        self->unk_2CE -= 5;
    } else {
        self->unk_2CE = 0;
    }

    if (self->actor.depthInWater > 180.0f) {
        self->actor.world.pos.y = self->actor.world.pos.y + self->actor.depthInWater + -180.0f;
    }
}

#ifdef NON_MATCHING
// 15 words off: the game keeps `this` in r4 and play in r5; ours swaps them. func_80BDD154 and func_80BDD1E0 are
// static: MM3D inlines them.
static s32 func_80BDD154(EnZow* self, PlayState* play) {
    if (Player_IsFacingActor(&self->actor, 0x3000, play) && Actor_IsFacingPlayer(&self->actor, 0x3000) &&
        (self->actor.xzDistToPlayer < 170.0f) && (fabsf(self->actor.playerHeightRel) < 100.0f)) {
        return true;
    }
    return false;
}

static void func_80BDD1E0(EnZow* self, PlayState* play) {
    u16 phi_a1;

    if (ENZOW_GET_F(&self->actor) == ENZOW_F_1) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
            if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
                if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_04)) {
                    phi_a1 = 0x12FD;
                } else {
                    phi_a1 = 0x12FA;
                    SET_WEEKEVENTREG(WEEKEVENTREG_78_04);
                }
            } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_10)) {
                phi_a1 = 0x1301;
            } else {
                SET_WEEKEVENTREG(WEEKEVENTREG_78_10);
                phi_a1 = 0x12FF;
            }
        } else if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_08)) {
                phi_a1 = 0x12F8;
            } else {
                phi_a1 = 0x12F3;
                SET_WEEKEVENTREG(WEEKEVENTREG_78_08);
            }
        } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_10)) {
            phi_a1 = 0x1301;
        } else {
            SET_WEEKEVENTREG(WEEKEVENTREG_78_10);
            phi_a1 = 0x12FF;
        }
    } else if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
        if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
            phi_a1 = 0x12EC;
        } else {
            phi_a1 = 0x12F1;
        }
    } else if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_78_02)) {
            phi_a1 = 0x12EB;
        } else {
            phi_a1 = 0x12E8;
            SET_WEEKEVENTREG(WEEKEVENTREG_78_02);
        }
    } else {
        phi_a1 = 0x12EF;
    }
    Message_StartTextbox(play, phi_a1, &self->actor);
}

void func_80BDD634(EnZow* self, PlayState* play) {
    func_80BDD490(self, play);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BDD570;
        func_80BDD1E0(self, play);
    } else if (func_80BDD154(self, play)) {
        Actor_OfferTalk(&self->actor, play, 180.0f);
    }
}
#endif
}
