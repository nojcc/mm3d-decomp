/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_parameter.c.
 * MM3D differences:
 * - Inventory_DeleteItem clears the slot through FUN_002105d4, and it and Inventory_UnequipItem clear the Y, X, I and
 *   II buttons (mm's C buttons), with an s16 counter;
 * - Inventory_HasEmptyBottle and Inventory_HasItemInBottle read the slots through Inventory_GetSlotItem and check
 *   seven bottle slots;
 * - Inventory_ChangeAmmo handles the magic beans and the powder keg first, then picks the upgrade for the other five
 *   items in a switch (with no default) and caps them in one inlined helper; the ammo is read and written through
 *   Inventory_GetAmmo and Inventory_SetAmmo, and read once for both compares;
 * - Pictograph_IsOn is MM3D's: it tests sPictoState;
 * - Magic_Reset hands the main touch screen (gUiScreens[UI_SCREEN_MAIN], reached through UiScreenMgr::Get()) to
 *   FUN_001786f4 where mm resets the magic meter outline's colour;
 * - Magic_Add returns nothing and hands that screen to FUN_00223118 where mm plays NA_SE_SY_GAUGE_UP;
 * - func_001F3D5C is mm's INV_CONTENT macro as a function of its own;
 * - Interface_UpdateButtonAlphas stores each alpha back whether or not it is dimmed (0x1AE394 to 0x1AE39C), and has
 *   three more alphas (0x1AE400 to 0x1AE444);
 * - Interface_UpdateButtonAlphasByStatus dims to 128 (mm's 70), does A first (0x1AE460), tests B's status the other
 *   way round (its disabled arm is last, at 0x1AE4F8), counts B's alpha from unk_140F4 while unk_140F6 is set (0x1AE4A4
 *   to 0x1AE4E4) with the lines of mm's Interface_Update for HUD_VISIBILITY_ALL, and has the same three more alphas
 *   (0x1AE54C on);
 * - Interface_SetTatlCall also takes state 0x34, with a sound of its own (0x21F5C4) and a byte of Unk7CE458
 *   (0x21F618); 0x2A plays nothing, the state itself is kept, and mm's sCUpInvisible and sCUpTimer are not here.
 * func_001707CC (0x170670) stands where mm has Interface_Draw. It keeps mm's `player` (mm z_parameter.c:6353,
 * 0x170688), which nothing here uses: the code that did (mm 6594, 6715) is gone. MM3D's: PlayHud draws the display, if
 * there is one (0x17068C); of the rest only the target's arrow (0x1706A4) and the pictograph's block are left; the
 * photo is not compressed there and sPictoState is not cleared (0x1706F4 to 0x170718); and where mm shows the text and
 * the photo, layout 9 is drawn (0x170750 to 0x17076C). */
#include "global.h"
#include "z3Dlayout.h"
#include "grezzo/class_0063a0dc.h"
#include "unk_68d300.h"
#include "unk_7ce458.h"

#define PICTO_BOX_STATE_OFF 0
// mm's (include/regs.h, include/z64pause_menu.h)
#define R_PAUSE_BG_PRERENDER_STATE SREG(94)
#define PAUSE_BG_PRERENDER_PROCESS 2
#define PAUSE_BG_PRERENDER_READY 3

extern "C" {

#ifdef NON_MATCHING
// The game stores the two s64 times with stm and reloads the current time with ldm for the compare; armcc stores
// them as word pairs from registers and tests the registers.
void Interface_StartTimer(s16 timerId, s16 seconds) {
    gCommonData.timerX[timerId] = 115;
    gCommonData.timerY[timerId] = 80;

    D_0068D300.envTimerActive = false;

    gCommonData.timerCurTimes[timerId] = SECONDS_TO_TIMER(seconds);
    gCommonData.timerTimeLimits[timerId] = gCommonData.timerCurTimes[timerId];

    if (gCommonData.timerCurTimes[timerId] != SECONDS_TO_TIMER(0)) {
        gCommonData.timerDirections[timerId] = TIMER_COUNT_DOWN;
    } else {
        gCommonData.timerDirections[timerId] = TIMER_COUNT_UP;
    }

    gCommonData.timerStates[timerId] = TIMER_STATE_START;
}
#endif

#ifdef NON_MATCHING
// Both: the game keeps the macros' btn == EQUIP_BUTTON_B tests (and their CUR_FORM paths) in the loop, which starts
// at Y; armcc proves btn is never B and drops them.
void Inventory_DeleteItem(s16 item, s16 slot) {
    s16 btn;

    FUN_002105d4(slot, ITEM_NONE);

    for (btn = EQUIP_BUTTON_Y; btn <= EQUIP_BUTTON_II; btn++) {
        if (GET_CUR_FORM_BTN_ITEM(btn) == item) {
            SET_CUR_FORM_BTN_ITEM(btn, ITEM_NONE);
            SET_CUR_FORM_BTN_SLOT(btn, SLOT_NONE);
        }
    }
}

void Inventory_UnequipItem(s16 item) {
    s16 btn;

    for (btn = EQUIP_BUTTON_Y; btn <= EQUIP_BUTTON_II; btn++) {
        if (GET_CUR_FORM_BTN_ITEM(btn) == item) {
            SET_CUR_FORM_BTN_ITEM(btn, ITEM_NONE);
            SET_CUR_FORM_BTN_SLOT(btn, SLOT_NONE);
        }
    }
}
#endif

s32 Inventory_HasEmptyBottle(void) {
    s32 slot;

    for (slot = BOTTLE_SLOTS_FIRST; slot < INVENTORY_SLOTS; slot++) {
        if (Inventory_GetSlotItem(slot) == ITEM_BOTTLE) {
            return true;
        }
    }
    return false;
}

s32 Inventory_HasItemInBottle(u8 item) {
    s32 slot;

    for (slot = BOTTLE_SLOTS_FIRST; slot < INVENTORY_SLOTS; slot++) {
        if (Inventory_GetSlotItem(slot) == item) {
            return true;
        }
    }
    return false;
}

static void Inventory_ChangeAmmoCapped(u16 item, u16 ammoChange, s32 upg) {
    s8 ammo;

    Inventory_SetAmmo(item, (s8)Inventory_GetAmmo(item) + ammoChange);

    ammo = Inventory_GetAmmo(item);
    if (ammo >= CUR_CAPACITY(upg)) {
        Inventory_SetAmmo(item, CUR_CAPACITY(upg));
    } else if (ammo < 0) {
        Inventory_SetAmmo(item, 0);
    }
}

void Inventory_ChangeAmmo(s16 item, s16 ammoChange) {
    s32 upg;

    if (item == ITEM_MAGIC_BEANS) {
        Inventory_SetAmmo(ITEM_MAGIC_BEANS, (s8)Inventory_GetAmmo(ITEM_MAGIC_BEANS) + ammoChange);
    } else if (item == ITEM_POWDER_KEG) {
        s8 ammo;

        Inventory_SetAmmo(ITEM_POWDER_KEG, (s8)Inventory_GetAmmo(ITEM_POWDER_KEG) + ammoChange);
        ammo = Inventory_GetAmmo(ITEM_POWDER_KEG);
        if (ammo >= 1) {
            Inventory_SetAmmo(ITEM_POWDER_KEG, 1);
        } else if (ammo < 0) {
            Inventory_SetAmmo(ITEM_POWDER_KEG, 0);
        }
    } else {
        switch (item) {
            case ITEM_DEKU_STICK:
                upg = UPGRADE_STICKS;
                break;
            case ITEM_DEKU_NUT:
                upg = UPGRADE_NUTS;
                break;
            case ITEM_BOMBCHU:
            case ITEM_BOMB:
                upg = UPGRADE_BOMB_BAG;
                break;
            case ITEM_BOW:
                upg = UPGRADE_QUIVER;
                break;
        }
        Inventory_ChangeAmmoCapped(item, ammoChange, upg);
    }
}

void Rupees_ChangeBy(s16 rupeeChange) {
    gCommonData.save.rupeeAccumulator += rupeeChange;
}

s32 Pictograph_IsOn(void) {
    return D_0068D300.pictoState != PICTO_BOX_STATE_OFF;
}

void Magic_Reset(PlayState* play) {
    if ((gCommonData.magicState != MAGIC_STATE_STEP_CAPACITY) && (gCommonData.magicState != MAGIC_STATE_FILL)) {
        FUN_001786f4(UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
        gCommonData.magicState = MAGIC_STATE_IDLE;
    }
}

void Magic_Add(PlayState* play, s16 magicToAdd) {
    if (((void)0, gCommonData.save.magic) < ((void)0, gCommonData.magicCapacity)) {
        gCommonData.magicToAdd += magicToAdd;
        gCommonData.isMagicRequested = true;
        FUN_00223118(UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
    }
}

u8 func_001F3D5C(u8 item) {
    return INV_CONTENT(item);
}

void Interface_SetHudVisibility(u16 hudVisibility) {
    if (gCommonData.hudVisibility != hudVisibility) {
        gCommonData.hudVisibility = hudVisibility;
        gCommonData.nextHudVisibility = hudVisibility;
        gCommonData.hudVisibilityTimer = 1;
    }
}

void func_001707CC(PlayState* play) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;
    Player* player = GET_PLAYER(play);

    if (play->unk_CCC4 != NULL) {
        PlayHud_Draw(play->unk_CCC4, play);
    }

    if ((R_PAUSE_BG_PRERENDER_STATE != PAUSE_BG_PRERENDER_PROCESS) &&
        (R_PAUSE_BG_PRERENDER_STATE != PAUSE_BG_PRERENDER_READY)) {
        Target_Draw(&play->actorCtx.attention, play);
    }

    if (D_0068D300.pictoState >= PICTO_BOX_STATE_SETUP_PHOTO) {
        if (!(play->actorCtx.flags & ACTORCTX_FLAG_2)) {
            interfaceCtx->bButtonInterfaceDoActionActive = interfaceCtx->bButtonInterfaceDoAction = 0;
            gCommonData.hudVisibility = HUD_VISIBILITY_IDLE;
            Interface_SetHudVisibility(HUD_VISIBILITY_ALL);
        } else {
            LayoutDrawManager_Draw(LayoutDrawManager_Get(), UiCommonLayouts::Get().GetLayout(9), 2, 0);
        }
    }
}

void Interface_UpdateButtonAlphasByStatus(PlayState* play, s16 risingAlpha) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    if (gCommonData.buttonStatus[5] == BUTTON_DISABLED) {
        if (interfaceCtx->aButtonAlpha != 128) {
            interfaceCtx->aButtonAlpha = 128;
        }
    } else {
        if (interfaceCtx->aButtonAlpha != 255) {
            interfaceCtx->aButtonAlpha = risingAlpha;
        }
    }

    if ((gCommonData.buttonStatus[EQUIP_BUTTON_B] != BUTTON_DISABLED) &&
        (gCommonData.save.bButtonStatus != BUTTON_DISABLED)) {
        if (interfaceCtx->bAlpha != 255) {
            if (!gCommonData.unk_140F6) {
                interfaceCtx->bAlpha = risingAlpha;
            } else {
                s16 dimmingAlpha = 255 - (gCommonData.unk_140F4 * 32);
                s16 bRisingAlpha;

                if (dimmingAlpha < 0) {
                    dimmingAlpha = 0;
                }

                bRisingAlpha = 255 - dimmingAlpha;
                if (bRisingAlpha >= 255) {
                    bRisingAlpha = 255;
                }

                interfaceCtx->bAlpha = bRisingAlpha;
            }
        }
    } else {
        if (interfaceCtx->bAlpha != 128) {
            interfaceCtx->bAlpha = 128;
        }
    }

    if (gCommonData.buttonStatus[EQUIP_BUTTON_Y] == BUTTON_DISABLED) {
        if (interfaceCtx->cLeftAlpha != 128) {
            interfaceCtx->cLeftAlpha = 128;
        }
    } else {
        if (interfaceCtx->cLeftAlpha != 255) {
            interfaceCtx->cLeftAlpha = risingAlpha;
        }
    }

    if (gCommonData.buttonStatus[EQUIP_BUTTON_X] == BUTTON_DISABLED) {
        if (interfaceCtx->cDownAlpha != 128) {
            interfaceCtx->cDownAlpha = 128;
        }
    } else {
        if (interfaceCtx->cDownAlpha != 255) {
            interfaceCtx->cDownAlpha = risingAlpha;
        }
    }

    if (gCommonData.buttonStatus[EQUIP_BUTTON_I] == BUTTON_DISABLED) {
        if (interfaceCtx->cRightAlpha != 128) {
            interfaceCtx->cRightAlpha = 128;
        }
    } else {
        if (interfaceCtx->cRightAlpha != 255) {
            interfaceCtx->cRightAlpha = risingAlpha;
        }
    }

    if (gCommonData.buttonStatus[EQUIP_BUTTON_II] == BUTTON_DISABLED) {
        if (interfaceCtx->unk_254 != 128) {
            interfaceCtx->unk_254 = 128;
        }
    } else {
        if (interfaceCtx->unk_254 != 255) {
            interfaceCtx->unk_254 = risingAlpha;
        }
    }

    if (gCommonData.buttonStatus[6] == BUTTON_DISABLED) {
        if (interfaceCtx->unk_256 != 128) {
            interfaceCtx->unk_256 = 128;
        }
    } else {
        if (interfaceCtx->unk_256 != 255) {
            interfaceCtx->unk_256 = risingAlpha;
        }
    }

    if (gCommonData.buttonStatus[7] == BUTTON_DISABLED) {
        if (interfaceCtx->unk_258 != 128) {
            interfaceCtx->unk_258 = 128;
        }
    } else {
        if (interfaceCtx->unk_258 != 255) {
            interfaceCtx->unk_258 = risingAlpha;
        }
    }
}

void Interface_UpdateButtonAlphas(PlayState* play, s16 dimmingAlpha, s16 risingAlpha) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    if (gCommonData.hudVisibilityForceButtonAlphasByStatus) {
        Interface_UpdateButtonAlphasByStatus(play, risingAlpha);
        return;
    }

    if (interfaceCtx->bAlpha != 0) {
        interfaceCtx->bAlpha = CLAMP_MAX(interfaceCtx->bAlpha, dimmingAlpha);
    }

    if (interfaceCtx->aButtonAlpha != 0) {
        interfaceCtx->aButtonAlpha = CLAMP_MAX(interfaceCtx->aButtonAlpha, dimmingAlpha);
    }

    if (interfaceCtx->cLeftAlpha != 0) {
        interfaceCtx->cLeftAlpha = CLAMP_MAX(interfaceCtx->cLeftAlpha, dimmingAlpha);
    }

    if (interfaceCtx->cDownAlpha != 0) {
        interfaceCtx->cDownAlpha = CLAMP_MAX(interfaceCtx->cDownAlpha, dimmingAlpha);
    }

    if (interfaceCtx->cRightAlpha != 0) {
        interfaceCtx->cRightAlpha = CLAMP_MAX(interfaceCtx->cRightAlpha, dimmingAlpha);
    }

    if (interfaceCtx->unk_254 != 0) {
        interfaceCtx->unk_254 = CLAMP_MAX(interfaceCtx->unk_254, dimmingAlpha);
    }

    if (interfaceCtx->unk_256 != 0) {
        interfaceCtx->unk_256 = CLAMP_MAX(interfaceCtx->unk_256, dimmingAlpha);
    }

    if (interfaceCtx->unk_258 != 0) {
        interfaceCtx->unk_258 = CLAMP_MAX(interfaceCtx->unk_258, dimmingAlpha);
    }
}

void Interface_SetTatlCall(PlayState* play, u16 tatlCallState) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    if (((tatlCallState == TATL_STATE_2A) || (tatlCallState == TATL_STATE_2B) || (tatlCallState == 0x34)) &&
        !interfaceCtx->tatlCalling && (play->csCtx.state == CS_STATE_IDLE)) {
        switch (tatlCallState) {
            case TATL_STATE_2B:
                Audio_PlaySfx(0x100083C);
                break;
            case 0x34:
                Audio_PlaySfx_2(0x10007DF);
                Unk7CE458::Get().unk_04[0].unk_29 = 1;
                break;
        }
        interfaceCtx->tatlCalling = tatlCallState;
    } else if (tatlCallState == TATL_STATE_2C) {
        if (interfaceCtx->tatlCalling) {
            interfaceCtx->tatlCalling = false;
        }
    }
}
}
