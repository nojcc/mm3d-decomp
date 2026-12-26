// Two kinds of layout that carry animation players past UiLayout's fields. No assert string names them, so the names
// are placeholders (docs/ui.md). The functions take the UiLayout the screens hold and read it as the larger type.
#ifndef MM3D_UI_LAYOUTS_H
#define MM3D_UI_LAYOUTS_H

#include "global.h"

// A screen's title bar (FileSelectScreen's, ItemScreen's titleBar): FUN_005f8934 says whether `player` is playing.
typedef struct UiTitleBarLayout {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ char unk_170[0x4];
    /* 0x174 */ UiAnimPlayer* dayPlayer; // UiTitleBar_SetDay sets its frame
    /* 0x178 */ char unk_178[0x14];
    /* 0x18C */ UiAnimPlayer* framePlayer; // FUN_00133acc sets its frame
    /* 0x190 */ char unk_190[0x8];
    /* 0x198 */ UiAnimPlayer* player;
    /* 0x19C */ void* inAnim;  // FUN_00133adc plays it
    /* 0x1A0 */ void* outAnim; // FUN_00133b0c plays it
} UiTitleBarLayout;

// One of a UiTimeLayout's three at +0x194.
typedef struct Unk5F4B30Sub {
    /* 0x000 */ char unk_000[0x184];
    /* 0x184 */ u32 unk_184;
} Unk5F4B30Sub;

// A layout showing a day and a time: FUN_005f4424 turns hour and minute into a time of day (0x10000 a day). It is the
// object of the class at 0x63C2F0 (include/grezzo/class_0063c2f0.h): its slots sit among these functions. Its callers
// hold it as a UiLayout, so the functions here are written on that view rather than as Unk63C2F0 members.
typedef struct UiTimeLayout {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ char unk_170[0x1C];
    /* 0x18C */ UiWidget* hand;       // placed along the bar at the time shown (FUN_005f4a9c)
    /* 0x190 */ UiWidget* targetHand; // placed at the target time (FUN_005f4b4c)
    /* 0x194 */ struct Unk5F4B30Sub* unk_194[3];
    /* 0x1A0 */ UiAnimPlayer* players[2];
    /* 0x1A8 */ char unk_1A8[0x8];
    /* 0x1B0 */ UiAnimPlayer* dayPlayer; // FUN_005f4c68 shows the day as its frame
    /* 0x1B4 */ void* inAnim;            // on players[0]
    /* 0x1B8 */ void* outAnim;           // on players[0]
    /* 0x1BC */ void* dayInAnims[3];     // on players[1], by day
    /* 0x1C8 */ void* dayOutAnims[3];    // on players[1], by day
    /* 0x1D4 */ char unk_1D4[0x8];
    /* 0x1DC */ f32 barStartX; // the hands' x at 6:00 on the first day
    /* 0x1E0 */ char unk_1E0[0x4];
    /* 0x1E4 */ f32 barEndX; // 24 hours later
    /* 0x1E8 */ char unk_1E8[0x38];
    /* 0x220 */ s32 day;
    /* 0x224 */ s32 hour;
    /* 0x228 */ s32 minute;
    /* 0x22C */ s32 targetHour; // FUN_005f40d8 steps hour and minute towards these
    /* 0x230 */ s32 targetMinute;
} UiTimeLayout;

extern "C" {
void FUN_00133acc(UiLayout* layout, s32 frame); // 0x133ACC
void FUN_00133adc(UiLayout* layout);            // 0x133ADC
void FUN_00133b0c(UiLayout* layout);            // 0x133B0C
void FUN_005f8940(UiLayout* layout);            // 0x5F8940: stops the title bar's player
void FUN_005f3fb4(UiLayout* layout, u16 time,
                  s32 flag);                      // 0x5F3FB4: shows a time of day; with flag, hours before 6 as 24 on
void FUN_005f4370(UiLayout* layout);              // 0x5F4370
void FUN_005f43d8(UiLayout* layout);              // 0x5F43D8
u16 FUN_005f4424(UiLayout* layout);               // 0x5F4424
void FUN_005f4b30(UiTimeLayout* self, u32 value); // 0x5F4B30: sets unk_184 of its three at +0x194
void FUN_005f4b4c(UiLayout* layout, u16 time, s32 flag);      // 0x5F4B4C: places targetHand at a time
void FUN_005f4c68(UiLayout* layout, s32 day);                 // 0x5F4C68
void UiWidget_SetVisible(UiWidgetPlace* place, bool visible); // 0x1E11AC
void FUN_005f4ca0(UiLayout* layout, s32 hour, s32 minute);    // 0x5F4CA0: sets the time shown
void UiTitleBar_SetDay(UiTitleBarLayout* self, s32 day);      // 0x192974
void UiTitleBar_SetTime(void* self, u16 time);                // 0x125D54
}

#endif
