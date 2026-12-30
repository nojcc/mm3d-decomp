/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Js/z_en_js.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's animation
 * indices. func_80969688 and func_809696EC are
 * static: MM3D inlines them into func_8096A1E8, which is NON_MATCHING.
 * func_80969898 changes to the masks screen (EnJs_ChangeToMaskScreen) where mm opens text 0xFF, so cases
 * 0x2210 to 0x2212 fall through into case 0x220E; it tests text 0x2215 with a switch where mm compares it. Its
 * func_809695FC (static: MM3D inlines it) also sets play->unk_C85B, plays ENJS_SFX_ENTER_DUNGEON and fades to
 * white (transitionType 3, unk_C535 0), and pauses the message with FUN_00606b1c(MessageMgr_Get()->window, 1)
 * where mm sets msgLength 0 and respawnFlag -2. func_8096933C and func_80969494 are static: MM3D inlines them.
 * func_8096971C (0x5872B8) updates the skeleton with FUN_004cfab0, MM3D's SkelAnime_Update copy.
 */
#include "game/actors/En_Js/z_en_js.h"
#include "grezzo/class_0063a0dc.h"

// The masks screen (gUiScreens[UI_SCREEN_10]), as far as func_80969898 writes it.
struct UiScreenMasks : Unk63A0DC {
    /* 0x01E */ char unk_01E[0x245];
    /* 0x263 */ u8 unk_263; // set before the Moon's children change to the screen
};

// MM3D's, where mm opens text 0xFF: the masks screen, changed to after its byte 0x263 is set.
static inline void EnJs_ChangeToMaskScreen(void) {
    UiScreenMgr& uiScreenMgr = UiScreenMgr::Get();
    UiScreenMasks* screen = (UiScreenMasks*)gUiScreens[UI_SCREEN_10];

    screen->unk_263 = true;
    uiScreenMgr.ChangeScreen(screen);
}

extern "C" {

s32 func_809692A8(s32 arg0) {
    switch (arg0) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (func_80968E38(arg0) < arg0) {
                return false;
            }
            return true;

        case 5:
        case 6:
        case 7:
        case 8:
            if (func_80968E38(arg0) < (arg0 - 4)) {
                return false;
            }
            return true;

        default:
            return false;
    }
}

#ifdef NON_MATCHING
static void func_80969688(EnJs* self) {
    if (self->csIdIndex != -1) {
        if (CutsceneManager_GetCurrentCsId() == self->csIdList[self->csIdIndex]) {
            CutsceneManager_Stop(self->csIdList[self->csIdIndex]);
        }
        self->csIdIndex = -1;
    }
}

static void func_809696EC(EnJs* self, s16 csIdIndex) {
    func_80969688(self);
    self->csIdIndex = csIdIndex;
}
#endif

void func_8096971C(EnJs* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
}

#ifdef NON_MATCHING
// 2 words off: the game sets r1 to the animation before it loads s0 with 0.0f (0x2AC0D8), where armcc loads s0 first.
// The call is in EnJsSkeleton_MorphToLoop.
void func_8096A1E8(EnJs* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        EnJsSkeleton_MorphToLoop(&self->skelAnime, ENJS_ANIM_STANDING, 0.0f);
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        self->actionFunc = func_8096A38C;
        Message_StartTextbox(play, 0x2208, &self->actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_84_20);
        func_809696EC(self, 0);
    } else {
        Actor_OfferTalkExchange(&self->actor, play, 1000.0f, 1000.0f, PLAYER_IA_MINUS1);
    }
}

// 10 words off: MM3D loads csIdIndex into a register of its own for each csIdList[csIdIndex] read; here it reuses the
// argument register, which moves the address arithmetic.
void EnJs_Update(Actor* thisx, PlayState* play) {
    s32 pad;
    EnJs* self = (EnJs*)thisx;

    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 40.0f, 25.0f, 40.0f, UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);

    self->actionFunc(self, play);

    if ((self->csIdIndex != -1) && (CutsceneManager_GetCurrentCsId() != self->csIdList[self->csIdIndex])) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        } else if (CutsceneManager_IsNext(self->csIdList[self->csIdIndex], 0)) {
            CutsceneManager_Start(self->csIdList[self->csIdIndex], &self->actor);
        } else {
            CutsceneManager_Queue(self->csIdList[self->csIdIndex], 1);
        }
    }
}
#endif

static s32 func_8096933C(s32 arg0) {
    s32 sp1C;

    switch (arg0) {
        case 1:
        case 2:
        case 3:
        case 4:
            sp1C = EnJs_GetRemainingMasks();
            if ((func_80968E38(arg0) + sp1C) < arg0) {
                return false;
            } else {
                return true;
            }

        case 5:
        case 6:
        case 7:
        case 8:
            sp1C = EnJs_GetRemainingMasks();
            if ((func_80968E38(arg0) + sp1C) < (arg0 - 4)) {
                return false;
            } else {
                return true;
            }

        default:
            return false;
    }
}

static void func_80969494(EnJs* self, PlayState* play) {
    func_80968A5C(self);
    Message_CloseTextbox(play);
    self->actor.flags &= ~ACTOR_FLAG_TALK;
    self->actionFunc = func_80969B5C;
}

static s32 func_809695FC(EnJs* self, PlayState* play) {
    if (ENJS_GET_EXIT_INDEX(&self->actor) == 0x3F) {
        return false;
    }
    play->transitionTrigger = TRANS_TRIGGER_START;
    play->nextEntrance = play->setupExitList[ENJS_GET_EXIT_INDEX(&self->actor)];
    play->unk_C85B = true;
    Audio_PlaySfx(ENJS_SFX_ENTER_DUNGEON);
    play->transitionType = TRANS_TYPE_FADE_WHITE;
    play->unk_C535 = 0;
    self->actionFunc = func_8096971C;
    FUN_00606b1c(MessageMgr_Get()->window, 1);
    return true;
}

void func_80969898(EnJs* self, PlayState* play) {
    s32 pad;
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 6, 0x1838, 0x64);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_CHOICE:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x2215:
                        switch (Message_GetChoiceIndex()) {
                            case 0:
                                Audio_PlaySfx_MessageDecide();
                                Message_ContinueTextbox(play, 0x2217);
                                break;

                            case 1:
                                Audio_PlaySfx_MessageCancel();
                                Message_ContinueTextbox(play, 0x2216);
                                break;

                            default:
                                break;
                        }
                        break;
                }
            }
            break;

        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x220C:
                        self->unk_2B8 |= 1;
                        if (!func_8096933C(ENJS_GET_TYPE(&self->actor))) {
                            Message_ContinueTextbox(play, 0x220F);
                        } else {
                            Message_ContinueTextbox(play, 0x220D);
                        }
                        break;

                    case 0x220D:
                    case 0x2213:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    case 0x2210:
                    case 0x2211:
                    case 0x2212:
                        player->exchangeItemAction = PLAYER_IA_NONE;
                        FALLTHROUGH;
                    case 0x220E:
                        EnJs_ChangeToMaskScreen();
                        self->actionFunc = func_80969748;
                        break;

                    case 0x2214:
                    case 0x2217:
                        if (!func_809695FC(self, play)) {
                            func_80969494(self, play);
                        }
                        break;

                    default:
                        func_80969494(self, play);
                        break;
                }
            }
            break;

        default:
            break;
    }
}
}
