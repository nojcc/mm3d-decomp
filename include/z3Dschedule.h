// The Bombers' Notebook: its screen and data (docs/ui.md).
#ifndef MM3D_Z3DSCHEDULE_H
#define MM3D_Z3DSCHEDULE_H

#include "types.h"

// The Bombers' Notebook (gUiScreens[UI_SCREEN_SCHEDULE], docs/ui.md "Bombers' Notebook").
// ScheduleScreen_Draw queues topBackground on 2, touchBackground on 4, runs drawTop and drawTouch,
// then queues titleBar on 2 and, while prompt is up, promptLayout on 2 over it. drawTop is one of
// ScheduleScreen_DrawList, _DrawTopA and _DrawTopB; drawTouch one of _DrawEntry, _DrawTouchA and
// _DrawTouchB.
typedef struct ScheduleScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ uint8_t view; // SCHEDULE_VIEW_*
    /* 0x00D */ char unk_00D[0x2];
    /* 0x00F */ uint8_t topOverlayShown;   // _DrawTopA and _DrawTopB queue topOverlay
    /* 0x010 */ uint8_t touchOverlayShown; // with topOverlayShown and unk_59C, _DrawTouchA queues touchOverlay
    /* 0x011 */ char unk_011[0x4];
    /* 0x015 */ uint8_t topOverlay2Hidden; // _DrawTopB queues topOverlay2 and topOverlay while clear; the update counts
                                           // overlayTimer down
    /* 0x016 */ char unk_016[0x2];
    /* 0x018 */ float overlayTimer; // down by the update's step to 0 while topOverlay2Hidden
    /* 0x01C */ uint32_t latch;     // the update moves it to latched and clears it
    /* 0x020 */ uint32_t latched;
    /* 0x024 */ uint32_t latchedNew; // latched's bits not set the frame before
    /* 0x028 */ struct UiLayout* titleBar;
    /* 0x02C */ struct UiLayout* topBackground;
    /* 0x030 */ struct UiLayout* touchBackground;
    /* 0x034 */ struct UiLayout* list;      // _DrawList, queue 2
    /* 0x038 */ struct UiLayout* topB;      // _DrawTopB, queue 2
    /* 0x03C */ struct UiLayout* topA;      // _DrawTopA, queue 2
    /* 0x040 */ struct UiLayout* entryPage; // _DrawEntry, queue 5
    /* 0x044 */ struct UiLayout* touchA;    // _DrawTouchA, queue 5
    /* 0x048 */ struct UiLayout* touchB;    // _DrawTouchB, queue 5
    /* 0x04C */ int32_t prompt;             // 0xFF without one
    /* 0x050 */ char unk_050[0x4];
    /* 0x054 */ struct UiLayout* promptLayout;
    /* 0x058 */ uint8_t* promptState; // its byte at +8 set also keeps promptLayout queued
    /* 0x05C */ char unk_05C[0xC];
    /* 0x068 */ uint16_t* listItems; // the list's items, headings included: SCHEDULE_ITEM_*
    /* 0x06C */ char unk_06C[0x7];
    /* 0x073 */ uint8_t listCount; // listItems' count; none hides the list's cursor
    /* 0x074 */ char unk_074[0x160];
    /* 0x1D4 */ struct UiLayout* listCursor; // _DrawList, queue 2 order 1
    /* 0x1D8 */ char unk_1D8[0x7C];
    /* 0x254 */ int8_t listTop;   // the item in the list's first row place, from -2
    /* 0x255 */ int8_t listIndex; // the item under the cursor, from 1
    /* 0x256 */ char unk_256[0x1];
    /* 0x257 */ uint8_t listMove; // the pad's move this frame: 1 up, 2 down, 3 a page up, 4 a page down
    /* 0x258 */ char unk_258[0x3];
    /* 0x25B */ uint8_t cursorsActive; // 1 while the list's and the entry's cursors show
    /* 0x25C */ char unk_25C[0x1C];
    /* 0x278 */ struct UiLayout* entryRows[6]; // _DrawEntry, queue 5 order 1
    /* 0x290 */ char unk_290[0x18];
    /* 0x2A8 */ struct UiLayout* entryIcons[6]; // _DrawEntry, queue 5 order 2
    /* 0x2C0 */ char unk_2C0[0x90];
    /* 0x350 */ struct UiLayout* entryCursor; // _DrawEntry, queue 5 order 3
    /* 0x354 */ char unk_354[0x1B4];
    /* 0x508 */ struct UiLayout* topOverlay; // queue 2
    /* 0x50C */ char unk_50C[0x8];
    /* 0x514 */ struct UiLayout* topOverlay2; // queue 2, while unk_59C
    /* 0x518 */ char unk_518[0x84];
    /* 0x59C */ int32_t unk_59C;
    /* 0x5A0 */ char unk_5A0[0x98];
    /* 0x638 */ uint8_t* dim; // its float at +0xD0 is _DrawTopA's and _DrawTopB's black's alpha
    /* 0x63C */ char unk_63C[0x74];
    /* 0x6B0 */ struct UiLayout* touchOverlay; // queue 5
    /* 0x6B4 */ char unk_6B4[0xDC];
    /* 0x790 */ void* updateTop[2]; // pointers to member functions, as drawTop: the update runs them
    /* 0x798 */ void* updateTouch[2];
    /* 0x7A0 */ void* drawTop[2]; // a pointer to member function: the function, then this's adjustment times 2
    /* 0x7A8 */ void* drawTouch[2];
} ScheduleScreen; // size = 0x7B0 (at least)
// ScheduleScreen_Draw draws only while its context's +4 points at an object whose +0x16C points at
// one with 4 in its byte at +0x13D.
#define SCHEDULE_DRAW_GATE_OWNER 0x4
#define SCHEDULE_DRAW_GATE_OBJECT 0x16C
#define SCHEDULE_DRAW_GATE_MODE 0x13D
#define SCHEDULE_DRAW_GATE_VALUE 4
// The gate's owner's float: the update's step, which it passes to UiLayout_Calc.
#define SCHEDULE_UPDATE_STEP 0x170
// SaveData.time the title bar shows while the clock is stopped: 6:00.
#define SCHEDULE_CLOCK_STOPPED_TIME 0x4000
#define SCHEDULE_SCREEN_VTABLE 0x0063A3DC
#define SCHEDULE_SCREEN_UPDATE_SLOT 8 // ScheduleScreen_Update
#define SCHEDULE_VIEW_EVENTS 0        // Event Notes: the list and the entry
#define SCHEDULE_VIEW_SCHEDULE 1      // Schedule: the days' table and the person's entry
// ScheduleScreen.listItems: an event, with its id in the low byte, or a heading.
#define SCHEDULE_ITEM_EVENT 0x1000
// Item i's row place in list is at y SCHEDULE_LIST_ROW_TOP + (i - listTop) * SCHEDULE_LIST_ROW_PITCH.
#define SCHEDULE_LIST_ROW_TOP -25
#define SCHEDULE_LIST_ROW_PITCH 38
// ScheduleScreen_ListShow's parts: everything, as a page move asks.
#define SCHEDULE_LIST_SHOW_ALL 0xFF
#define SCHEDULE_PROMPT_NONE 0xFF
#define SCHEDULE_PROMPT_CLOSING 0x8
// _DrawTopA's and _DrawTopB's black: func_0017998C (func_00175A88's object, lane, rgba, order).
#define SCHEDULE_DIM_ALPHA 0xD0
#define SCHEDULE_DIM_LANE 4

// The notebook's data, rom:/layout/schedule/schedule.scd (docs/ui.md "The notebook's data").
typedef struct ScheduleEvent {
    /* 0x00 */ uint8_t stepCount;
    /* 0x01 */ char unk_01[0x1];
    /* 0x02 */ uint8_t flags; // SCHEDULE_EVENT_DONE_LAST: done with its last step, else with every step
    /* 0x03 */ char unk_03[0x1];
    /* 0x04 */ uint16_t steps[8]; // ScheduleStep indices; 0xFF past stepCount
    /* 0x14 */ uint32_t title;    // a message
} ScheduleEvent;                  // size = 0x18
typedef struct ScheduleStep {
    /* 0x00 */ uint8_t person; // SchedulePerson.code
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ uint32_t title;
    /* 0x08 */ char unk_08[0x8];
    /* 0x10 */ uint32_t place;
    /* 0x14 */ char unk_14[0x8];
    /* 0x1C */ uint16_t start[3]; // by day: hour << 8 | minute; 0 when not that day
    /* 0x22 */ uint16_t end[3];
    /* 0x28 */ uint32_t description;
    /* 0x2C */ uint8_t flags; // SCHEDULE_STEP_DATA_*
    /* 0x2D */ char unk_2D[0x5];
    /* 0x32 */ uint8_t rewards[2]; // items; 0xFF none
    /* 0x34 */ char unk_34[0x10];
    /* 0x44 */ uint32_t heardDescription; // shown while only heard of
    /* 0x48 */ char unk_48[0xC];
    /* 0x54 */ uint32_t failedTitle;
    /* 0x58 */ uint32_t failedDescription;
} ScheduleStep; // size = 0x5C
typedef struct SchedulePersonStep {
    /* 0x00 */ uint8_t step; // 0xFF ends the list
    /* 0x01 */ char unk_01[0x3];
    /* 0x04 */ uint8_t part; // 1, then 2 for a step's second bar
    /* 0x05 */ char unk_05[0x3];
} SchedulePersonStep; // size = 0x8
typedef struct SchedulePerson {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ uint8_t code; // SCHEDULE_PERSON_CODE_FIRST + the face's frame
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ uint32_t name;
    /* 0x08 */ uint32_t description;
    /* 0x0C */ SchedulePersonStep steps[8];
} SchedulePerson; // size = 0x4C
typedef struct ScheduleStepLinks {
    /* 0x00 */ uint8_t events[4]; // index + 1; 0 none
    /* 0x04 */ uint8_t people[4];
} ScheduleStepLinks; // size = 0x8
typedef struct ScheduleData {
    /* 0x00 */ void* file;
    /* 0x04 */ uint8_t* header; // "scd", version, then the three counts
    /* 0x08 */ ScheduleEvent* events;
    /* 0x0C */ ScheduleStep* steps;
    /* 0x10 */ SchedulePerson* people;
    /* 0x14 */ ScheduleStepLinks links[122]; // by step, from ScheduleData_Link
} ScheduleData;
extern ScheduleData gScheduleData; // 0x0072F060
#define SCHEDULE_EVENT_COUNT 64
#define SCHEDULE_STEP_COUNT 122
#define SCHEDULE_PERSON_COUNT 28
#define SCHEDULE_STEP_NONE 0xFF
#define SCHEDULE_EVENT_DONE_LAST 0x1
// ScheduleScreen + 0x6C: per list item, the step count, the step shown, then the steps 2 bytes apart.
#define SCHEDULE_SCREEN_ITEM_STEPS 0x6C
#define SCHEDULE_ITEM_STEPS_SIZE 0x12
#define SCHEDULE_STEP_DATA_KEPT 0x1        // stays done across cycles
#define SCHEDULE_STEP_DATA_HEARD_PLACE 0x2 // its place shows while only heard of
// SaveData.scheduleEvents[].flags
#define SCHEDULE_EVENT_STARTED 0x3
#define SCHEDULE_EVENT_DONE 0x10
#define SCHEDULE_EVENT_HEARD 0x80
#define SCHEDULE_EVENT_DONE_BEFORE 0x100
#define SCHEDULE_EVENT_DONE_SHOWN 0x400
// SaveData.scheduleSteps[]
#define SCHEDULE_STEP_KNOWN 0x1
#define SCHEDULE_STEP_HEARD_SHOWN 0x2  // with SCHEDULE_STEP_HEARD the entry shows it as heard of
#define SCHEDULE_STEP_STAMPED 0x4      // with SCHEDULE_STEP_DONE
#define SCHEDULE_STEP_FAILED_SHOWN 0x8 // with SCHEDULE_STEP_FAILED
#define SCHEDULE_STEP_OUTCOME 0x30
#define SCHEDULE_STEP_DONE 0x10
#define SCHEDULE_STEP_FAILED 0x20
#define SCHEDULE_STEP_DONE_BEFORE 0x40
#define SCHEDULE_STEP_HEARD 0x80
#define SCHEDULE_STEP_SHOWN 0x44 // the entry shows its title, place and description
#define SCHEDULE_STEP_FACE 0x4C  // its row shows the person's face
// SaveData.schedulePeople[]: named, and on the days' table with bit 1 or 2 or SCHEDULE_PERSON_LISTED_TOO.
#define SCHEDULE_PERSON_NAMED 0x1
#define SCHEDULE_PERSON_LISTED 0x6
#define SCHEDULE_PERSON_LISTED_TOO 0x8
#define SCHEDULE_PERSON_CODE_FIRST 0x6C
#define SCHEDULE_FACE_NONE 0x46 // the face's frame of a step not known
#define SCHEDULE_ALARM_NONE 0xFF
// ScheduleScreen.listItems' kinds and headings, in the list's order.
#define SCHEDULE_ITEM_ONGOING 0x3000
#define SCHEDULE_ITEM_HEARD 0x5000
#define SCHEDULE_ITEM_DONE 0x9000
#define MESSAGE_SCHEDULE_ONGOING 0x5202
#define MESSAGE_SCHEDULE_HEARD 0x5203
#define MESSAGE_SCHEDULE_DONE 0x5204
#define MESSAGE_SCHEDULE_UNKNOWN 0x5207 // "???"

// The schedule scripts' interpreter (z_schedule.cpp); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64schedule.h, as far as it is used.
typedef struct {
    /* 0x0 */ u8 result;
    /* 0x4 */ s32 time0;
    /* 0x8 */ s32 time1;
    /* 0xC */ s32 hasResult;
} ScheduleOutput; // size = 0x10

typedef struct {
    /* 0x0 */ u8 cmd;
} ScheduleCmdBase; // size = 0x1

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 retH;
    /* 0x2 */ u8 retL;
} ScheduleCmdReturnValueL; // size = 0x3

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 time0Hr;
    /* 0x2 */ u8 time0Min;
    /* 0x3 */ u8 time1Hr;
    /* 0x4 */ u8 time1Min;
    /* 0x5 */ u8 result;
} ScheduleCmdReturnTime; // size = 0x6

#endif
