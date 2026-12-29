/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bal/z_en_bal.c.
 * EnBal_ThankYou, with EnBal_UnlockSelectedAreaMap inlined. `this` is `self`. MM3D's: while one of the map texts is
 * shown it gives the map if it is not bought yet (0x3F6004 to 0x3F618C), which mm does elsewhere, with mm's
 * EnBal_CheckIfMapUnlocked without its setting of purchaseMapId; skelAnime.unk_89 is cleared (0x3F61C8); and the text
 * is 0x1D17, with the actor's flag cleared, only from the second time (0x3F61E4 to 0x3F6238). */
#include "game/actors/En_Bal/z_en_bal.h"

extern "C" {

#ifdef NON_MATCHING
// About 46 words off.
static s32 EnBal_CheckIfMapUnlocked(EnBal* self) {
    switch (self->purchaseMapId) {
        case TINGLE_MAP_CLOCK_TOWN:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_CLOCK_TOWN)) {
                return true;
            }
            break;

        case TINGLE_MAP_WOODFALL:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_WOODFALL)) {
                return true;
            }
            break;

        case TINGLE_MAP_SNOWHEAD:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_SNOWHEAD)) {
                return true;
            }
            break;

        case TINGLE_MAP_ROMANI_RANCH:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_ROMANI_RANCH)) {
                return true;
            }
            break;

        case TINGLE_MAP_GREAT_BAY:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_GREAT_BAY)) {
                return true;
            }
            break;

        case TINGLE_MAP_STONE_TOWER:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_STONE_TOWER)) {
                return true;
            }
            break;

        default:
            break;
    }
    return false;
}

static void EnBal_UnlockSelectedAreaMap(EnBal* self) {
    FUN_005483d0(self->purchaseMapId);
    switch (self->purchaseMapId) {
        case TINGLE_MAP_CLOCK_TOWN:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_CLOCK_TOWN);
            break;

        case TINGLE_MAP_WOODFALL:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_WOODFALL);
            break;

        case TINGLE_MAP_SNOWHEAD:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_SNOWHEAD);
            break;

        case TINGLE_MAP_ROMANI_RANCH:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_ROMANI_RANCH);
            break;

        case TINGLE_MAP_GREAT_BAY:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_GREAT_BAY);
            break;

        case TINGLE_MAP_STONE_TOWER:
            SET_WEEKEVENTREG(WEEKEVENTREG_TINGLE_MAP_BOUGHT_STONE_TOWER);
            break;

        default:
            break;
    }
}

void EnBal_ThankYou(EnBal* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((Message_GetCurrentTextId() >= 0xB4) && (Message_GetCurrentTextId() <= 0xB9) &&
        !EnBal_CheckIfMapUnlocked(self)) {
        EnBal_UnlockSelectedAreaMap(self);
        FUN_0059b390((struct Unk59B390*)UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
        if (!self->unk_E17) {
            play->unk_CCB9 = true;
        }
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        player->stateFlags1 &= ~PLAYER_STATE1_20;
        self->skelAnime.unk_89 = 0;
        Actor_ChangeAnimationByInfo2(&self->skelAnime, D_00670A74, TINGLE_ANIM_TWIST);
        self->forceEyesShut = false;
        self->eyeTexIndex = 0;
        if (gCommonData.save.unk_12CB & 8) {
            Message_StartTextbox(play, 0x1D17, &self->actor);
            self->textId = 0x1D17;
            self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        } else {
            Message_StartTextbox(play, 0x1D18, &self->actor);
            self->textId = 0x1D18;
            gCommonData.save.unk_12CB |= 8;
        }
        FUN_003f628c(self);
    } else {
        Actor_OfferTalkExchangeEquiCylinder(&self->actor, play, 200.0f, PLAYER_IA_MINUS1);
    }
}
#endif
}
