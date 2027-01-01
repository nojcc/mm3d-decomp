// The Bombers' Notebook: its screen and data (docs/ui.md).
#ifndef MM3D_Z3DSCHEDULE_H
#define MM3D_Z3DSCHEDULE_H

#include "types.h"

// The Bombers' Notebook (gUiScreens[UI_SCREEN_SCHEDULE], docs/ui.md "Bombers' Notebook").
// ScheduleScreen_Draw queues topBackground on 2, touchBackground on 4, runs drawTop and drawTouch,
// then queues titleBar on 2 and, while prompt is up, promptLayout on 2 over it. drawTop is one of
// ScheduleScreen_DrawList, _DrawTopA and _DrawTopB; drawTouch one of _DrawEntry, _DrawTouchA and
// _DrawTouchB.
// One of ScheduleScreen.unk_07C: only the two bytes FUN_005aa0a0 and FUN_005aa648 use are known.
typedef struct ScheduleScreenUnk07C {
    /* 0x000 */ char unk_000[0x178];
    /* 0x178 */ uint8_t unk_178;
    /* 0x179 */ uint8_t unk_179; // FUN_005aa648 clears it with unk_178 = 0xFF
} ScheduleScreenUnk07C;

struct ScheduleScreen;
struct UiScreenContext;
struct UiAnimPlayer;
typedef void (ScheduleScreen::*ScheduleScreenDrawFunc)(UiScreenContext* context);

typedef struct ScheduleScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x4];
    /* 0x008 */ struct Unk639D78* unk_008; // a file request; FUN_00135f20 tests it
    /* 0x00C */ uint8_t view;              // SCHEDULE_VIEW_*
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
    /* 0x050 */ struct Unk63BADC* unk_050;  // the texture of the prompt's map (FUN_005af5cc makes it)
    /* 0x054 */ struct UiLayout* promptLayout;
    /* 0x058 */ struct UiAnimPlayer* promptState; // promptLayout stays queued while it plays
    /* 0x05C */ struct UiAnim* unk_05C[3];        // promptLayout's animations (FUN_005af5cc)
    /* 0x068 */ uint16_t* listItems;              // the list's items, headings included: SCHEDULE_ITEM_*
    /* 0x06C */ char unk_06C[0x7];
    /* 0x073 */ uint8_t listCount; // listItems' count; none hides the list's cursor
    /* 0x074 */ char unk_074[0x4];
    /* 0x078 */ struct Unk63C4D8* unk_078;        // ScheduleScreen_ListShow gives it listTop + 2
    /* 0x07C */ ScheduleScreenUnk07C* unk_07C[9]; // FUN_005aa0a0 finds the one whose unk_178 is an id
    /* 0x0A0 */ struct UiAnimPlayer* unk_0A0[36]; // four by unk_07C entry
    /* 0x130 */ UiAnim* unk_130;                  // ScheduleScreen_CompleteEvent plays it on unk_0A0[i][2]
    /* 0x134 */ char unk_134[0xA0];
    /* 0x1D4 */ struct UiLayout* listCursor; // _DrawList, queue 2 order 1
    /* 0x1D8 */ char unk_1D8[0x70];
    /* 0x248 */ struct UiAnimPlayer* unk_248; // ScheduleScreen_ListShow plays list's animations on it
    /* 0x24C */ char unk_24C[0x8];
    /* 0x254 */ int8_t listTop;   // the item in the list's first row place, from -2
    /* 0x255 */ int8_t listIndex; // the item under the cursor, from 1
    /* 0x256 */ char unk_256[0x1];
    /* 0x257 */ uint8_t listMove; // the pad's move this frame: 1 up, 2 down, 3 a page up, 4 a page down
    /* 0x258 */ uint8_t unk_258;  // ScheduleScreen_ListMove: 1 when the move scrolls the list, 2 when it does not
    /* 0x259 */ char unk_259[0x2];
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
    /* 0x5A0 */ char unk_5A0[0x80];
    /* 0x620 */ struct UiWidget* unk_620[3]; // FUN_005ae8e0 shows one
    /* 0x62C */ char unk_62C[0xC];
    /* 0x638 */ struct UiWidget* dim; // its unk_08C.alpha is _DrawTopA's and _DrawTopB's black's alpha
    /* 0x63C */ char unk_63C[0x70];
    /* 0x6AC */ struct Unk5F5A84* unk_6AC;     // FUN_005b3c90 stops its animation while topOverlayShown, else plays it
    /* 0x6B0 */ struct UiLayout* touchOverlay; // queue 5
    /* 0x6B4 */ char unk_6B4[0xC8];
    /* 0x77C */ struct UiAnimPlayer* unk_77C; // FUN_005b3c90 plays unk_788 on it while topOverlayShown
    /* 0x780 */ char unk_780[0x8];
    /* 0x788 */ struct UiAnim* unk_788;
    /* 0x78C */ char unk_78C[0x4];
    /* 0x790 */ ScheduleScreenDrawFunc updateTop; // the update runs them
    /* 0x798 */ ScheduleScreenDrawFunc updateTouch;
    /* 0x7A0 */ ScheduleScreenDrawFunc drawTop;
    /* 0x7A8 */ ScheduleScreenDrawFunc drawTouch;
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
    /* 0x2D */ char unk_2D[0x3];
    /* 0x30 */ uint8_t unk_30[2];  // steps heard of once this one is done; 0xFF for none
    /* 0x32 */ uint8_t rewards[2]; // items; 0xFF none
    /* 0x34 */ char unk_34[0x10];
    /* 0x44 */ uint32_t heardDescription; // shown while only heard of
    /* 0x48 */ uint16_t unk_48[3];        // FUN_001bb1bc lists the steps that hold an id in one of them
    /* 0x4E */ char unk_4E[0x6];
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
    /* 0x02 */ uint16_t id;  // FUN_001bb184 finds a person by it
    /* 0x04 */ uint32_t name;
    /* 0x08 */ uint32_t description;
    /* 0x0C */ SchedulePersonStep steps[8];
} SchedulePerson; // size = 0x4C
typedef struct ScheduleStepLinks {
    /* 0x00 */ uint8_t events[4]; // index + 1; 0 none
    /* 0x04 */ uint8_t people[4];
} ScheduleStepLinks; // size = 0x8
typedef struct ScheduleData {
    /* 0x00 */ struct Unk639D78* file; // the request that loads the data; NULL once it has
    /* 0x04 */ uint8_t* header;        // "scd", version, then the three counts
    /* 0x08 */ ScheduleEvent* events;
    /* 0x0C */ ScheduleStep* steps;
    /* 0x10 */ SchedulePerson* people;
    /* 0x14 */ ScheduleStepLinks links[122]; // by step, from ScheduleData_Link
} ScheduleData;
extern ScheduleData gScheduleData; // 0x0072F060

// The events waiting for the notebook: ScheduleData_Event appends one and 0x1B3BCC sorts them.
typedef struct ScheduleQueuedEvent {
    /* 0x0 */ uint8_t kind; // to unk_4: ScheduleData_Event's arguments after the queue
    /* 0x1 */ uint8_t operation;
    /* 0x2 */ uint16_t step;
    /* 0x4 */ int unk_4; // 0x1D26DC loads a halfword for it
} ScheduleQueuedEvent;   // size = 0x8
typedef struct ScheduleEventQueue {
    /* 0x00 */ ScheduleQueuedEvent events[8];
    /* 0x40 */ int16_t last; // events' last one in use; -1 while empty
#ifdef __cplusplus
    ScheduleEventQueue() {
        last = -1;
    }
#endif
} ScheduleEventQueue; // size = 0x44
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
// include/z64schedule.h.
typedef enum ScheduleCommandId {
    /* 0x00 */ SCHEDULE_CMD_ID_CHECK_WEEK_EVENT_REG_S, // Checks if a weekEventReg flag is set and branches if so, short
                                                       // range branch
    /* 0x01 */ SCHEDULE_CMD_ID_CHECK_WEEK_EVENT_REG_L, // Checks if a weekEventReg flag is set and branches if so, long
                                                       // range branch
    /* 0x02 */ SCHEDULE_CMD_ID_CHECK_TIME_RANGE_S, // Checks if the current time is within the range of the two provided
                                                   // times and branches if so, short range branch
    /* 0x03 */ SCHEDULE_CMD_ID_CHECK_TIME_RANGE_L, // Checks if the current time is within the range of the two provided
                                                   // times and branches if so, long range branch
    /* 0x04 */ SCHEDULE_CMD_ID_RET_VAL_L, // Ends script and returns 2-byte value (Note: bugged as the return value size
                                          // is only 1 byte in the struct)
    /* 0x05 */ SCHEDULE_CMD_ID_RET_NONE,  // Ends script without returning anything
    /* 0x06 */ SCHEDULE_CMD_ID_RET_EMPTY, // Ends script and indicates return without changing existing value
    /* 0x07 */ SCHEDULE_CMD_ID_NOP,       // No-Op
    /* 0x08 */ SCHEDULE_CMD_ID_CHECK_MISC_S, // Special check based on items or masks and branches if check passes,
                                             // short range branch
    /* 0x09 */ SCHEDULE_CMD_ID_RET_VAL_S,    // Ends script and returns byte value
    /* 0x0A */ SCHEDULE_CMD_ID_CHECK_NOT_IN_SCENE_S, // Checks if the current scene is not SceneId and branches if so,
                                                     // short range branch
    /* 0x0B */ SCHEDULE_CMD_ID_CHECK_NOT_IN_SCENE_L, // Checks if the current scene is not SceneId and branches if so,
                                                     // long range branch
    /* 0x0C */ SCHEDULE_CMD_ID_CHECK_NOT_IN_DAY_S,   // Checks if the current day is not Day and branches if so, short
                                                     // range branch
    /* 0x0D */ SCHEDULE_CMD_ID_CHECK_NOT_IN_DAY_L,   // Checks if the current day is not Day and branches if so, long
                                                     // range branch
    /* 0x0E */ SCHEDULE_CMD_ID_RET_TIME,             // Returns 2 time values
    /* 0x0F */ SCHEDULE_CMD_ID_CHECK_BEFORE_TIME_S, // Branches if the current time is less than the command time, short
                                                    // range branch
    /* 0x10 */ SCHEDULE_CMD_ID_CHECK_BEFORE_TIME_L, // Branches if the current time is less than the command time, long
                                                    // range branch
    /* 0x11 */ SCHEDULE_CMD_ID_BRANCH_S,            // Always branch, short range branch
    /* 0x12 */ SCHEDULE_CMD_ID_BRANCH_L             // Always branch, long range branch
} ScheduleCommandId;

typedef enum {
    /* 0 */ SCHEDULE_CHECK_MISC_ROOM_KEY,
    /* 1 */ SCHEDULE_CHECK_MISC_LETTER_TO_KAFEI,
    /* 2 */ SCHEDULE_CHECK_MISC_MASK_ROMANI
} ScheduleCheckMisc;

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
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
    /* 0x3 */ s8 offset;
} ScheduleCmdCheckWeekEventRegS; // size = 0x4

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 flagByte;
    /* 0x2 */ u8 flagMask;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} ScheduleCmdCheckWeekEventRegL; // size = 0x5

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 startHr;
    /* 0x2 */ u8 startMin;
    /* 0x3 */ u8 endHr;
    /* 0x4 */ u8 endMin;
    /* 0x5 */ s8 offset;
} ScheduleCmdCheckTimeRangeS; // size = 0x6

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 startHr;
    /* 0x2 */ u8 startMin;
    /* 0x3 */ u8 endHr;
    /* 0x4 */ u8 endMin;
    /* 0x5 */ u8 offsetH;
    /* 0x6 */ u8 offsetL;
} ScheduleCmdCheckTimeRangeL; // size = 0x7

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 retH;
    /* 0x2 */ u8 retL;
} ScheduleCmdReturnValueL; // size = 0x3

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} ScheduleCmdNop; // size = 0x4

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 which;
    /* 0x2 */ s8 offset;
} ScheduleCmdCheckMiscS; // size = 0x3

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 result;
} ScheduleCmdReturnValueS; // size = 0x2

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 sceneIdH;
    /* 0x2 */ u8 sceneIdL;
    /* 0x3 */ s8 offset;
} ScheduleCmdCheckNotInSceneS; // size = 0x4

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 sceneIdH;
    /* 0x2 */ u8 sceneIdL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} ScheduleCmdCheckNotInSceneL; // size = 0x5

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 dayH;
    /* 0x2 */ u8 dayL;
    /* 0x3 */ s8 offset;
} ScheduleCmdCheckNotInDayS; // size = 0x4

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 dayH;
    /* 0x2 */ u8 dayL;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} ScheduleCmdCheckNotInDayL; // size = 0x5

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 time0Hr;
    /* 0x2 */ u8 time0Min;
    /* 0x3 */ u8 time1Hr;
    /* 0x4 */ u8 time1Min;
    /* 0x5 */ u8 result;
} ScheduleCmdReturnTime; // size = 0x6

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 timeHr;
    /* 0x2 */ u8 timeMin;
    /* 0x3 */ s8 offset;
} ScheduleCmdCheckBeforeTimeS; // size = 0x4

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 timeHr;
    /* 0x2 */ u8 timeMin;
    /* 0x3 */ u8 offsetH;
    /* 0x4 */ u8 offsetL;
} ScheduleCmdCheckBeforeTimeL; // size = 0x5

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ s8 offset;
} ScheduleCmdBranchS; // size = 0x2

typedef struct {
    /* 0x0 */ ScheduleCmdBase base;
    /* 0x1 */ u8 offsetH;
    /* 0x2 */ u8 offsetL;
} ScheduleCmdBranchL; // size = 0x3

typedef u8 ScheduleScript;

// The names of the prompt's animations, which FUN_005af5cc copies whole.
typedef struct SchedulePromptAnims {
    /* 0x0 */ const char* names[3]; // "in_even_map_anim", "out_even_map_anim" and "idle_map_img_anim"
} SchedulePromptAnims;              // size = 0xC
extern const SchedulePromptAnims D_00620FC0;

#ifdef __cplusplus
extern "C" {
#endif

s32 Schedule_RunScript(struct PlayState* play, ScheduleScript* script, ScheduleOutput* output); // 0x3DCB88
ScheduleData* FUN_0018efd0(void);                                                               // 0x18EFD0
ScheduleEvent* FUN_001c0f40(ScheduleData* self, s32 index);                                     // 0x1C0F40
u16* FUN_001c10c8(void* schedule, s32 step);                                                    // 0x1C10C8
struct ScheduleEventState* FUN_005b5144(void* schedule, s32 event);                             // 0x5B5144
s32 FUN_005aa0a0(ScheduleScreen* self, u8 id);                                                  // 0x5AA0A0
bool ScheduleScreen_CompleteEvent(ScheduleScreen* self, u8 event);                              // 0x5B35E0
void ScheduleScreen_ListShow(ScheduleScreen* self, struct UiScreenContext* context, s32 parts,
                             const char* animName);                                                       // 0x5B3860
bool ScheduleScreen_ListJump(ScheduleScreen* self, s32 index);                                            // 0x5B3A04
void FUN_005b2330(ScheduleScreen* self);                                                                  // 0x5B2330
void FUN_005b3724(ScheduleScreen* self);                                                                  // 0x5B3724
void FUN_005aeddc(ScheduleScreen* self);                                                                  // 0x5AEDDC
void FUN_005ab48c(ScheduleScreen* self, s32 arg1, s32 arg2);                                              // 0x5AB48C
void ScheduleScreen_FillEntry(ScheduleScreen* self, struct UiScreenContext* context, s32 arg2, s32 arg3); // 0x5AC2A8
void FUN_0013ba44(ScheduleData* self);                                                                    // 0x13BA44
ScheduleStepLinks* FUN_001c6260(ScheduleData* self, s32 step);                                            // 0x1C6260
s32 FUN_001bb184(ScheduleData* self, u16 id); // 0x1BB184: the index of the person with an id, 0xFF without one
void FUN_005ae8e0(ScheduleScreen* self);      // 0x5AE8E0
void FUN_00139c80(ScheduleScreen* self);      // 0x139C80
void FUN_0013ae34(ScheduleScreen* self);      // 0x13AE34
void FUN_0013a940(ScheduleScreen* self);      // 0x13A940
void FUN_0013a16c(ScheduleScreen* self);      // 0x13A16C
void FUN_005b2d64(ScheduleScreen* self);      // 0x5B2D64: lets go of the prompt's map
// 0x5B3C90: restarts unk_77C's animation and stops unk_6AC's while topOverlayShown, else plays unk_6AC's
void FUN_005b3c90(ScheduleScreen* self, struct UiScreenContext* context, s32 arg2);
void ScheduleData_StepKnown(ScheduleData* self, s32 step);                                       // 0x1CA5C0
void ScheduleData_StepHeard(ScheduleData* self, s32 step);                                       // 0x1C0EA0
void ScheduleData_StepDone(ScheduleData* self, s32 step);                                        // 0x1CA7BC
bool FUN_001c0f50(void* schedule, s32 step);                                                     // 0x1C0F50
bool FUN_001c0f80(void* schedule, s32 step);                                                     // 0x1C0F80
bool FUN_001c1090(void* schedule, s32 event);                                                    // 0x1C1090
void ScheduleData_Event(ScheduleEventQueue* queue, s32 kind, s32 operation, s32 step, s32 arg4); // 0x1C0FB0
ScheduleEventQueue* FUN_001cfcac(void);       // 0x1CFCAC: returns the queue at 0x6B7C58, built on first use
s32 FUN_001bb178(ScheduleEventQueue* queue);  // 0x1BB178: whether it is empty
void FUN_00112998(ScheduleEventQueue* queue); // 0x112998: empties it

// 0x1BB1BC: the steps with an id in unk_48, at most max of them; returns how many.
s32 FUN_001bb1bc(ScheduleData* self, u16 id, s32* steps, s32 max);

static inline u8 ScheduleStepLinks_Person(ScheduleStepLinks* links, s32 i) {
    return links->people[i] != 0 ? links->people[i] - 1 : 0xFF;
}

#ifdef __cplusplus
}
#endif

#endif
