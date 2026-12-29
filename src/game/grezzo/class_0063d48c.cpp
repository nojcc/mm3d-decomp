/* armcc 5.04 b82 matched TU. */
/* The message manager's message variables (MessageMgr, vtable 0x63D48C; include/z3Dmessage.h, docs/message.md):
 * each slot gives the value of one of the messages' variables. FUN_001455c8 lets go of what the manager holds. The
 * manager is declared as a C struct, so its methods are plain functions. The values are the ones zeldaret/mm (CC0-1.0),
 * commit c632c7afa7c1, src/code/z_message.c's Message_Decode prints, read through mm's macros from include/z64save.h.
 * No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). */
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "grezzo/class_0063d224.h"
#include "z3Dlayout.h"
#include "z3Dmessage.h"
#include <wchar.h>

extern "C" {

u32 FUN_00612db0(MessageMgr* mgr) {
    return mgr->unk_208;
}

s32 FUN_00612fd8(MessageMgr* mgr) {
    return mgr->window->play->msgCtx.rupeesSelected;
}

s32 FUN_00613118(MessageMgr* mgr) {
    return mgr->window->play->msgCtx.rupeesTotal;
}

s32 FUN_00613318(MessageMgr* mgr) {
    return gCommonData.save.strayFairies[gCommonData.dungeonSceneSharedIndex];
}

extern const s16 D_00626DC0[]; // 0x626DC0: an s16 for each item, what the variable prints

s32 FUN_0061306c(MessageMgr* mgr) {
    Player* player = GET_PLAYER(mgr->window->play);
    u8 item;

    if (player->heldItemButton < 0) {
        item = Inventory_GetSlotItem(-player->heldItemButton);
    } else {
        item = GET_CUR_FORM_BTN_ITEM(player->heldItemButton);
    }
    return D_00626DC0[item];
}

#ifdef NON_MATCHING
// 6 words off: the game branches to its "return 10" from both tests and loads unk_86A8 unconditionally after them;
// armcc makes the load conditional. Three forms of the tests gave the same code.
s32 FUN_0061312c(MessageMgr* mgr) {
    PlayState* play = mgr->window->play;

    if (FUN_001cf004(play) || play->sceneNum == 0x4F || play->sceneNum == SCENE_WOODFALL_TEMPLE) {
        return 10;
    }
    return play->unk_86A8;
}

// 5 words off: two of the five digits' loads trade registers (r2 and ip); the unrolled expression is 17 off.
s32 FUN_00612db8(MessageMgr* mgr) {
    s32 code = 0;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(gCommonData.save.bomberCode); i++) {
        code = code * 10 + gCommonData.save.bomberCode[i];
    }
    return code;
}

// 3 words off: the game adds 0x1300 and loads at +0x89 where armcc adds 0x1000 and loads at +0x389.
u32 FUN_00612f7c(MessageMgr* mgr, s32 i) {
    return gCommonData.save.spiderHouseMaskOrder[i];
}

// 10 words off: the game computes the last digit first and allocates the others differently.
s32 FUN_00613174(MessageMgr* mgr) {
    u32 guess = HIGH_SCORE(HS_LOTTERY_GUESS);
    s32 digit0 = (guess & 0xF00) >> 8;
    s32 digit1 = (guess & 0xF0) >> 4;
    s32 digit2 = guess & 0xF;

    return digit0 * 100 + digit1 * 10 + digit2;
}

// 10 words off: as in FUN_00613174, the game loads the last digit into r1 and keeps 100 in r2; a shared inline
// three-digit helper changed nothing.
s32 FUN_006132a4(MessageMgr* mgr, s32 day) {
    if (day <= 0) {
        day = CURRENT_DAY;
    }
    return gCommonData.save.lotteryCodes[day - 1][0] * 100 + gCommonData.save.lotteryCodes[day - 1][1] * 10 +
           gCommonData.save.lotteryCodes[day - 1][2];
}

// 18 words off: the game loads 4320 into r4 on entry and keeps it, saving r6 as well; armcc loads it at the end.
// Folding the day into hours first is 44 off.
s32 FUN_006131c4(MessageMgr* mgr) {
    u32 time = CURRENT_TIME;
    s32 hours = time / 2730 - 6;

    if (hours < 6 && gCommonData.save.isNight) {
        hours += 24;
    }
    return 4320 - ((s32)((time % 2730) * (24.0f * 60.0f / 0x10000)) + ((CURRENT_DAY - 1) * 24 + hours) * 60);
}
#endif

s32 FUN_00613368(MessageMgr* mgr) {
    PlayState* play = mgr->window->play;

    return 4 - (Flags_GetSwitch(play, 0xD) != 0) - (Flags_GetSwitch(play, 0xE) != 0) -
           (Flags_GetSwitch(play, 0xF) != 0) - (Flags_GetSwitch(play, 0x10) != 0);
}

s32 FUN_00612fbc(MessageMgr* mgr, s32 dungeon) {
    return 15 - gCommonData.save.strayFairies[dungeon];
}

u32 FUN_00613308(MessageMgr* mgr) {
    return gCommonData.minigameScore;
}

s32 FUN_00613334(MessageMgr* mgr) {
    return HS_GET_TOWN_SHOOTING_GALLERY_HIGH_SCORE();
}

s32 FUN_00613404(MessageMgr* mgr) {
    return HS_GET_SWAMP_SHOOTING_GALLERY_HIGH_SCORE();
}

s32 FUN_006133ec(MessageMgr* mgr) {
    return HS_GET_HORSE_BACK_BALLOON_TIME() * 10;
}

s32 FUN_00613348(MessageMgr* mgr, s32 day) {
    return gCommonData.save.dekuPlaygroundHighScores[day] * 10;
}

s32 FUN_006133d8(MessageMgr* mgr) {
    return HS_GET_BOAT_ARCHERY_HIGH_SCORE();
}

u32 FUN_006130ec(MessageMgr* mgr) {
    u32 value = mgr->unk_0B8[mgr->unk_1FC];

    mgr->unk_1FC = (mgr->unk_1FC + 1) % 16;
    return value;
}

wchar_t* FUN_00612f94(MessageMgr* mgr) {
    wchar_t* buf = mgr->unk_0F8[mgr->unk_204];

    mgr->unk_204 = (mgr->unk_204 + 1) % 4;
    return buf;
}

void FUN_00145588(MessageMgr* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        wcscpy(self->unk_0F8[self->unk_200], L"");
    }
    self->unk_200 = 0;
    self->unk_204 = 0;
}

void FUN_00608be0(MessageMgr* self) {
    s32 i;

    for (i = 0; i < 16; i++) {
        self->unk_0B8[i] = 0x7FFFFFFF;
    }
    self->unk_1F8 = 0;
    self->unk_1FC = 0;
}

// FUN_00608be0 and FUN_00145588 are inlined here (0x145728 and 0x145778); the game keeps a copy of each.
void FUN_001455c8(MessageMgr* self) {
    if (self->layoutManager != NULL) {
        if (self->window != NULL) {
            self->window->vfunc_0C();
            self->layoutManager->Destroy(self->window);
        }
        if (self->layout != NULL) {
            self->layout->vfunc_0C();
            self->layoutManager->Destroy(self->layout);
        }
    }

    FUN_001454b8((Unk63D224*)self->messageSet);
    if (self->unk_0AC != NULL) {
        FUN_001dace8(self->heap, self->unk_0AC);
        self->unk_0AC = NULL;
    }
    if (self->unk_04.data != NULL) {
        FUN_001dace8(self->heap, self->unk_04.data);
        self->unk_04.data = NULL;
        self->unk_04.size = 0;
        if (self->unk_04.request != NULL) {
            FUN_001de154(self->unk_04.request);
            self->unk_04.request = NULL;
        }
    }
    if (self->unk_10.data != NULL) {
        FUN_00125d3c(&self->unk_084);
        FUN_001ccdb4()->Free(self->unk_10.data);
        self->unk_10.data = NULL;
        self->unk_10.size = 0;
        if (self->unk_10.request != NULL) {
            FUN_001de154(self->unk_10.request);
            self->unk_10.request = NULL;
        }
    }
    if (self->unk_1C.data != NULL) {
        FUN_00125d3c(&self->unk_098);
        FUN_001ccdb4()->Free(self->unk_1C.data);
        self->unk_1C.data = NULL;
        self->unk_1C.size = 0;
        if (self->unk_1C.request != NULL) {
            FUN_001de154(self->unk_1C.request);
            self->unk_1C.request = NULL;
        }
    }

    self->language = -1;
    self->heap = NULL;
    self->window = NULL;
    self->layoutManager = NULL;
    self->unk_208 = 0;
    FUN_00608be0(self);
    FUN_00145588(self);
    self->unk_0B4 = 0;
}

} // extern "C"
