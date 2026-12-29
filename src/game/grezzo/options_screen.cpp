/* armcc 5.04 b82 matched TU. */
/* The options screen (OptionsScreen, include/z3Dui.h; vtable 0x63A13C). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a13c.h"
#include "z3Dmessage.h"

static inline bool IsSecondPageChoice(u8 choice) {
    switch (choice) {
        case 0:
        case 1:
        case 2:
        case 3:
            return false;
        case 4:
        case 5:
        case 6:
        case 7:
            return true;
        default:
            return false;
    }
}

bool FUN_005a1d84(OptionsScreen* self, UiScreenContext* context, u8 page) {
    if (self->IsSecondPage() == page) {
        return false;
    }
    if (page == 1) {
        if (IsSecondPageChoice(self->choice)) {
            Audio_PlaySfx(0x100076C);
            UiAnimPlayer_Play(self->pagePlayer, self->pageAnims[3], 0, 0.0f);
            self->unk_08 = 3;
        } else {
            FUN_005a1f9c(self, context, 4, true, false);
        }
    } else {
        if (IsSecondPageChoice(self->choice)) {
            FUN_005a1f9c(self, context, 0, true, false);
        } else {
            Audio_PlaySfx(0x100076C);
            UiAnimPlayer_Play(self->pagePlayer, self->pageAnims[4], 0, 0.0f);
            self->unk_08 = 5;
        }
    }
    return true;
}

void FUN_005a1ef0(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    self->unk_1AC = 0;
    self->unk_1B0 = 0.0f;
    self->unk_1B8 = NULL;
    self->unk_1AD = 0;
    self->unk_1B4 = -1;
    self->archiveId = layoutMgr.LoadArchive("Joker.Main.Play.Option.gar");
}

void FUN_005a31d4(OptionsScreen* self, UiScreenContext* context, u8 value, bool notify) {
    if (self->values[5] == 0) {
        self->rows[2].SetFrame(D_00620DAB[self->values[6]]);
        return;
    }
    self->rows[2].SetFrame(D_00620DAB[value]);
    self->values[6] = value;
    if (self->choice == 2 && notify) {
        FUN_005a2a2c(self, context, 2, value, 0.0f);
    }
}

void FUN_005a3488(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    D_00656010 = NULL;
    if (self->unk_1B8 != NULL) {
        Unk63C114::Get().Remove(self->unk_1B8);
        self->unk_1B8->~Unk63C114Item();
        FUN_001dace8(D_0072F7F0, self->unk_1B8);
        self->unk_1B8 = NULL;
    }
    self->unk_120.FUN_00602ea8();
    if (self->topBackground != NULL) {
        layoutMgr.Destroy(self->topBackground);
        self->topBackground = NULL;
    }
    if (self->cursor != NULL) {
        layoutMgr.Destroy(self->cursor);
        self->cursor = NULL;
    }
    if (self->list != NULL) {
        layoutMgr.Destroy(self->list);
        self->list = NULL;
    }
    layoutMgr.project.FUN_00161b6c(self->archiveId);
}

// Asks for a change of screen while Game_Loop would make one.
// Writes the options back and leaves for the screen it was opened from.
void OptionsScreen_Commit(OptionsScreen* self, UiScreenContext* context) {
    u8* values = self->values;

    gCommonData.targetHold = values[0];
    gCommonData.firstPersonInvert = values[1];
    gCommonData.motionOff = values[2];
    gCommonData.swimInvert = values[3];
    gCommonData.volume = values[4];
    gCommonData.circlePadPro = values[5];
    gCommonData.freeCameraInvert = values[6];
    Audio_SetVolumeSetting(values[4]);
    self->unk_08 = 0;
    if (self->unk_1AC) {
        FileSelectScreen* screen = (FileSelectScreen*)UiScreenMgr::Get().GetScreen(UI_SCREEN_FILE_SELECT);

        ChangeScreen(context, screen);
        screen->unk_5D1 = 1;
        self->unk_1AC = 0;
    } else {
        ChangeScreen(context, UiScreenMgr::Get().GetScreen(UI_SCREEN_GEAR));
    }
}

s32 FUN_005a3e68(OptionsScreen* self, UiScreenContext* context) {
    return LayoutManager::Get().project.FUN_001988e8(self->archiveId);
}

void FUN_005a4464(OptionsScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
}

void FUN_005a43dc(OptionsScreen* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    if (!layoutMgr.IsLoaded(self->archiveId)) {
        layoutMgr.Load(self->archiveId, 1);
    }
}

// Slot 9: dims the top screen in play, or shows the message window there while it is up.
void OptionsScreen_Draw(OptionsScreen* self, UiScreenContext* context) {
    if (context->owner->gameState->unk_13D == 4) {
        Color_RGBAf color;

        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = 0.5f;
        func_00179AE8(FUN_00175a88(), 2, &color, 0);
    } else {
        MessageWindow* window = MessageMgr_Get()->window;

        if (!FUN_001df924(window)) {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), (UiLayout*)window, 3, 0);
        }
    }
    if (self->list != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->list, 5, 3);
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, 4, 0);
    }
    if (self->cursor != NULL && !self->unk_09 && (self->unk_08 == 2 || self->unk_08 == 4)) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->cursor, 5, 4);
    }
    if (self->topBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->topBackground, 0, 1);
    }
    if (self->titleBar != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->titleBar, 2, 0);
    }
    self->unk_120.FUN_00602a80();
}

static inline GameState* GetGameState(UiScreenContext* context) {
    return &context->owner->gameState->state;
}

bool OptionsScreen::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    GameState* gameState = GetGameState(context);

    if (gameState->input[0].buttonsHeld == 0 && gameState->input[0].buttonsReleased == 0) {
        repeatStep = 0;
        repeatAxis = 0;
        if (unk_09 == 0 && (unk_08 == 2 || unk_08 == 4)) {
            void* pressed = D_00656010;

            if (arg3 && pressed == button && gameState != NULL) {
                button->SetState(2);
                return true;
            }
        }
    }
    return false;
}

#ifdef NON_MATCHING
// 2 words off. It matches with the arrows read through two getters that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
bool OptionsScreen::OnButton(UiStateLayout* button, f32 x, f32 y, bool arg3, bool arg4, UiScreenContext* context) {
    GameState* gameState = GetGameState(context);

    if (gameState->input[0].buttonsHeld == 0 && gameState->input[0].buttonsReleased == 0) {
        repeatStep = 0;
        repeatAxis = 0;
        if (unk_09 == 0 && (unk_08 == 2 || unk_08 == 4) && D_00656010 == button) {
            if (!arg3) {
                D_00656010 = NULL;
                if (!arg4) {
                    if (tabs[0] == button || tabs[1] == button || tabs[4] == button) {
                        FUN_005a3274(this);
                    } else if (tabs[3] == button) {
                        FUN_005a1d84(this, context, 0);
                    } else if (tabs[2] == button) {
                        FUN_005a1d84(this, context, 1);
                    } else if (tabs[5] == button) {
                        Audio_PlaySfx(0x1000774);
                        FUN_005a1f9c(this, context, 3, false, false);
                        if (values[5] != 0) {
                            FUN_0013d300();
                            FUN_005d0df8();
                            unk_09 = 3;
                        }
                    } else {
                        for (s32 i = 0; i < OPTIONS_SCREEN_VALUE_COUNT; i++) {
                            if (button == rows[i].left) {
                                FUN_005a22bc(this, context, i, -1);
                                break;
                            }
                            if (button == rows[i].right) {
                                FUN_005a22bc(this, context, i, 1);
                                break;
                            }
                        }
                    }
                }
            }
            button->SetState(0);
            return true;
        }
    }
    return false;
}
#endif
