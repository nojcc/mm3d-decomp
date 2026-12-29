// The touch screen's screens: title, file select, options, items, gear, map, ocarina (docs/ui.md).
#ifndef MM3D_Z3DUI_H
#define MM3D_Z3DUI_H

#include "types.h"
#include "unk_5a1cf0.h"
#include "z3Dlayout.h"
#include "z3Dmath.h"
#include "z3Dschedule.h"

// CommonData.hudVisibility (docs/ui.md); the names are the N64 game's.
#define HUD_VISIBILITY_IDLE 0
#define HUD_VISIBILITY_NONE 1
#define HUD_VISIBILITY_NONE_ALT 2
#define HUD_VISIBILITY_ALL 50

// The touch screen's screens (docs/ui.md); the values index gUiScreens.
#define UI_SCREEN_BLACK 0
#define UI_SCREEN_MAIN 1
#define UI_SCREEN_SCHEDULE 2 // the Bombers' Notebook
#define UI_SCREEN_GEAR 3
#define UI_SCREEN_ITEMS 4
#define UI_SCREEN_MAP 5
#define UI_SCREEN_MASKS 6
#define UI_SCREEN_OCARINA 7
#define UI_SCREEN_COUNT 8
#define UI_SCREEN_OPTIONS 8 // gOptionsUiScreen, past the screens in play
// gUiScreens[9] (0x6F750C): func_80BEE274 (En_Akindonuts) changes to it where mm opens text 0xFF.
#define UI_SCREEN_9 9
// gUiScreens[10] (0x6F772C): the masks screen, which func_80969898 (En_Js) changes to where mm opens text 0xFF.
#define UI_SCREEN_10 10
// gUiScreens[11] (0x6F7990): func_80B98728 (En_Zot) changes to it where mm opens text 0xFF.
#define UI_SCREEN_11 11
#define UI_SCREEN_FILE_SELECT 12 // gFileSelectUiScreen

struct UiDialogLayout; // include/grezzo/class_0063ca20.h

// File select's list on the touch screen (vtable 0x63C814). Its groups and panes are found by name
// (UiLayout_FindWidget): start_g holds the Start page's btn_start_g, btn_copy_g, btn_delete_g and
// btn_option_g, each with bb_* panes holding its touch rect on screen as last drawn (left, top,
// right, bottom floats at +0x2C), what the game hit-tests; cursor_g holds
// their glows, cursor_start_g, cursor_copy_del_g (Copy's and Erase's) and cursor_option_g.
typedef struct FileSelectList {
    /* 0x000 */ char unk_000[0x6E4];
    /* 0x6E4 */ struct UiWidget* returnButton; // btn_return_l, at (0, 202)
} FileSelectList;                              // size = 0x6E8 (at least)

// The title's screen (docs/ui.md "Title and file select"): its draw (FUN_005a835c) queues pressStart.
// TitleScreen.anims: FUN_005a85a8 plays the idle one once the first has stopped.
#define TITLE_ANIM_IDLE 0   // "idle_start_logo_anim"
#define TITLE_ANIM_SELECT 1 // "select_start_logo_anim"
#define TITLE_ANIM_IN 2     // "in_anim"
typedef struct TitleScreen {
    /* 0x00 */ void* vtable;
    /* 0x04 */ uint16_t archiveId; // Joker.Main.Startup.gar's, found by its slot 2
    /* 0x06 */ char unk_06[0x2];
    /* 0x08 */ struct UiLayout* pressStart; // PRESS START, queue 5
    /* 0x0C */ UiAnim* anims[3];            // TITLE_ANIM_*, found by D_00656AF0's names
    /* 0x18 */ UiAnimPlayer* animPlayer;
    /* 0x1C */ struct UiLayout* touchBackground; // queue 4
} TitleScreen;                                   // size = 0x20 (at least)

// File select's screen: FileSelectScreen_Draw queues each layout it holds.
typedef struct FileSelectScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_04[0xC];
    /* 0x010 */ uint16_t archiveId; // its archive's
    /* 0x012 */ uint16_t filesId;   // its layouts', found by name in its slot 2
    /* 0x014 */ uint16_t plateId;   // a file's plate, one in each of plates
    /* 0x016 */ uint16_t detailsId;
    /* 0x018 */ uint16_t topBackgroundId;
    /* 0x01A */ uint16_t dialogsId;
    /* 0x1C */ FileSelectList* files; // the touch screen's list, the file's Start, Copy and Erase, Return; queue 5
    /* 0x20 */ struct UiLayout* touchBackground; // queue 4
    /* 0x24 */ struct UiLayout* details;         // the top screen's plate of the file under the cursor; queue 2
    /* 0x28 */ struct UiLayout* topBackground;   // queue 0
    /* 0x2C */ struct UiLayout* titleBar;        // "Select File" and the clock; queue 2
    /* 0x30 */ struct UiDialogLayout* dialogs;   // the touch screen's prompts ("Saving...", yes and no); queue 5
    /* 0x034 */ char unk_034[0x30];
    /* 0x064 */ char unk_064[0x4C]; // a Unk63CD68 (include/grezzo/class_0063a708.h) at its start
    /* 0x0B0 */ struct UiLayout* plates[3];
    /* 0x0BC */ struct UiWidget* spots[3]; // the widgets the plates stand in for
    /* 0x0C8 */ char unk_0C8[0x15C];
    /* 0x224 */ struct UiLayout* spotLayouts[3]; // the spots' own, given back when the screen closes
    /* 0x230 */ char unk_230[0x38C];
    /* 0x5BC */ uint8_t page;     // FILE_SELECT_PAGE_*, set once the slide to it ends
    /* 0x5BD */ uint8_t nextPage; // the page being slid to, or page
    /* 0x5BE */ char unk_5BE[0xA];
    /* 0x5C8 */ int32_t startChoice; // FILE_START_CHOICE_*: the Start page's button under the cursor
    /* 0x5CC */ char unk_5CC[0x4];
    /* 0x5D0 */ uint8_t unk_5D0; // its slot 11 is done at once while it is 4
    /* 0x5D1 */ uint8_t unk_5D1;
    /* 0x5D2 */ char unk_5D2[0xA];
    /* 0x5DC */ void* unk_5DC;
} FileSelectScreen; // size = 0x5E0 (at least)
#define FILE_SELECT_PAGE_FILES 0
#define FILE_SELECT_PAGE_START 1 // the file's Start, Copy, Erase and Options
#define FILE_SELECT_PAGE_COPY 2
#define FILE_START_CHOICE_START 0
#define FILE_START_CHOICE_COPY 1
#define FILE_START_CHOICE_OPTIONS 2
#define FILE_START_CHOICE_ERASE 3
// How far the cursor animation moves cursor_copy_del_g from Copy to Erase: their distance.
#define FILE_START_ERASE_CURSOR_SHIFT 104
// File select's Options screen: OptionsScreen_Draw queues each layout it holds; the function at
// 0x5A1F9C puts the cursor's root at its place for the plate chosen.
#define OPTIONS_CURSOR_PLACES 8
typedef struct OptionsScreen OptionsScreen; // include/grezzo/class_0063a13c.h
// The options' working copies, by plate: L-Targeting, First-Person Camera, Motion Controls,
// Swimming Controls, Adjust Volume, Circle Pad Pro, Free Camera; OptionsScreen_Init reads them from
// gCommonData and OptionsScreen_Commit writes them back.
#define OPTIONS_SCREEN_VALUES 0x13C
#define OPTIONS_SCREEN_VALUE_COUNT 7
// OptionsScreen_Draw's calls of LayoutDrawManager_Draw for the list and the cursor.
#define OPTIONS_SCREEN_DRAW_LIST_CALL 0xA8
#define OPTIONS_SCREEN_DRAW_CURSOR_CALL 0x100
#define OPTIONS_SCREEN_DRAW_TITLE_BAR_CALL 0x140
#define OPTIONS_SCREEN_VTABLE 0x0063A13C
#define OPTIONS_SCREEN_INIT_SLOT 7
#define OPTIONS_SCREEN_UPDATE_SLOT 8 // OptionsScreen_Update
// FileSelectScreen's vtable: its build (FileSelectScreen_Init) and its update.
#define FILE_SELECT_SCREEN_VTABLE 0x0063A570
#define FILE_SELECT_SCREEN_INIT_SLOT 7
// FileSelectScreen_Update's call of FileSelectScreen_UpdateStart, from its start.
#define FILE_SELECT_UPDATE_START_CALL 0x580
// Their draws' calls of LayoutDrawManager_Draw, from each function's start: the title's PRESS START
// (a tail call), file select's details, title bar, files and dialogs (a tail call).
#define TITLE_SCREEN_DRAW_PRESS_START_CALL 0x30
#define FILE_SELECT_DRAW_DETAILS_CALL 0x50
#define FILE_SELECT_DRAW_TITLE_BAR_CALL 0x70
#define FILE_SELECT_DRAW_FILES_CALL 0xF8
#define FILE_SELECT_DRAW_DIALOGS_CALL 0x11C

// The screens' owner, the game's system, as far as the screens read it.
typedef struct UiOwner {
#ifdef __cplusplus
    UiOwner(); // 0x5A869C

    /* 0x000 */ Unk5A1CF0 unk_000;
    /* 0x15C */ char unk_15C[0x10];
#else
    /* 0x000 */ char unk_000[0x16C];
#endif
    /* 0x16C */ struct PlayState* gameState; // the running game state: the play state when its unk_13D is 4
    /* 0x170 */ float step;                  // the screens pass it to UiLayout_Calc
    /* 0x174 */ u8 unk_174;                  // MainScreen's buttons do nothing while it is set
} UiOwner;

typedef struct UiScreenContext {
    /* 0x00 */ void* vtable;
    /* 0x04 */ UiOwner* owner;     // the game's system: the running game state at UI_OWNER_GAME_STATE
    /* 0x08 */ void* activeScreen; // the gUiScreens entry that is up
    /* 0x0C */ void* nextScreen;   // the gUiScreens entry to change to, null once changed
    /* 0x10 */ u8 unk_10;          // Game_Loop changes the screen only with both set (docs/ui.md)
    /* 0x11 */ u8 unk_11;
} UiScreenContext; // size = 0x12 (at least)
// Has Game_Loop change to another gUiScreens entry.
static inline void ChangeScreen(UiScreenContext* context, void* screen) {
    if (context->unk_10 && context->unk_11) {
        context->nextScreen = screen;
    }
}
// The owner's running game state: the play state in play, whose input the screens read.
#define UI_OWNER_GAME_STATE 0x16C
// Game_Loop's load of activeScreen before the screen's update (docs/ui.md "The screen step").
#define GAME_LOOP_SCREEN_UPDATE 0x9C8

// The Items and Masks screens (gUiScreens[UI_SCREEN_ITEMS] and [UI_SCREEN_MASKS], docs/items.md).
// ItemScreen_DrawBase queues the parts both share, ItemScreen_Draw and MaskScreen_Draw the page and
// its cells.
// Their vtables as the C reads them: slot 29 gives the save's grid byte under a cell, slot 32 the item in an
// inventory slot, slot 34 the cell.
typedef struct ItemScreenVtable {
    /* 0x00 */ void* unk_00[27];
    /* 0x6C */ void (*setCellPos)(void* self, int32_t column, int32_t row, struct Vec3f* pos); // where a cell goes
    /* 0x70 */ void* unk_70;
    /* 0x74 */ uint8_t (*getGridItem)(void* self, int32_t column, int32_t row);
    /* 0x78 */ void* unk_78[2];
    /* 0x80 */ uint8_t (*getSlotItem)(void* self, int32_t slot); // the item in an inventory slot
    /* 0x84 */ void* unk_84;
    /* 0x88 */ struct ItemIconButton* (*getCell)(void* self, int32_t column, int32_t row);
} ItemScreenVtable;

typedef struct ItemScreen {
    /* 0x00 */ const ItemScreenVtable* vtable;
    /* 0x04 */ struct UiLayout* touchBackground; // queue 4
    /* 0x08 */ struct UiLayout* cursors[2];      // the frames on the cell under the cursor, queue 5
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ int8_t cursorColumn; // buttonColumn on the item buttons' column
    /* 0x19 */ int8_t cursorRow;
    /* 0x1A */ int8_t unk_1A; // a second cell's column and row (Unk63A0DC's unk_1A)
    /* 0x1B */ int8_t unk_1B;
    /* 0x1C */ uint8_t cursorsShown; // bit n draws cursors[n]
    /* 0x1D */ char unk_1D[0x3];
    /* 0x20 */ void* unk_20;                    // the second base's vtable (UiButtonListener)
    /* 0x24 */ struct UiLayout* titleBar;       // the top screen's title and clock, queue 3
    /* 0x28 */ struct UiLayout* topDim;         // over play on the top screen, queue 0
    /* 0x2C */ struct UiLayout* buttonIcons[4]; // in the item buttons' column, queue 5
    /* 0x3C */ struct UiWidget* buttonSpots[4]; // where they go in the page
    /* 0x4C */ struct UiLayout* buttonSlots[4]; // what those hold in the page's own layout
    /* 0x5C */ UiAnim* inAnim;                  // the base's slot 16 plays it on player
    /* 0x60 */ UiAnim* outAnim;                 // the base's slot 15 sets it on player, stopped
    /* 0x64 */ UiAnimPlayer* player;            // the base's slot 18 says whether it is playing
    /* 0x68 */ struct UiLayout* unk_68;         // Joker.Main.Play.SubMenu.DropSpot, queue 5
    /* 0x6C */ struct UiLayout* unk_6C;         // an ItemIcon, as unk_70 is
    /* 0x70 */ struct UiLayout* unk_70;         // queue 5 while unk_9E is set
    /* 0x74 */ struct UiWidget* buttonFrames[4];
    /* 0x84 */ char unk_84[0x19];
    /* 0x9D */ int8_t unk_9D; // the Items and Masks builds open the page with it, else show it open
    /* 0x9E */ uint8_t unk_9E;
    /* 0x9F */ uint8_t state; // 2 while browsing
    /* 0xA0 */ char unk_A0[0x3];
    /* 0xA3 */ uint8_t buttonColumn; // 5 on Items, 6 on Masks
    /* 0xA4 */ char unk_A4[0x4];
    /* 0xA8 */ struct UiLayout* tabs[3]; // Return, Items and Masks
    /* 0xB4 */ struct UiLayout* held[2]; // cells or icons being moved, drawn over the rest
    /* 0xBC */ uint16_t unk_BC;          // each screen's slot 26 sets it to 1 as state 10 ends
    /* 0xBE */ char unk_BE[0x2];
    /* 0xC0 */ struct UiLayout* page;     // grid, tabs, item buttons' column and Return, queue 5
    /* 0xC4 */ UiAnim* unk_C4;            // the one the builds play on it
    /* 0xC8 */ UiAnim* unk_C8;            // the animation the Items screen's slot 10 plays on unk_CC
    /* 0xCC */ UiAnimPlayer* unk_CC;      // the Items and Masks screens' slot 11 waits for it to stop
    /* 0xD0 */ struct UiLayout* cells[1]; // 20 on Items, 24 on Masks, queue 5 (the array runs on)
} ItemScreen;                             // size = 0xD0 (at least)
// The calls of LayoutDrawManager_Draw, from each function's start: ItemScreen_DrawCursor's of the
// cursors, ItemScreen_DrawBase's of unk_68, unk_70, the column's icons and the held ones, and each
// screen draw's of its page and its cells.
#define ITEM_SCREEN_DRAW_CURSOR_CALL 0x48
#define ITEM_SCREEN_DRAW_BASE_68_CALL 0x48
#define ITEM_SCREEN_DRAW_BASE_70_CALL 0x68
#define ITEM_SCREEN_DRAW_BASE_ICON_CALL 0x120
#define ITEM_SCREEN_DRAW_BASE_HELD_CALL 0x15C
#define ITEM_SCREEN_DRAW_PAGE_CALL 0x20
#define ITEM_SCREEN_DRAW_CELL_CALL 0xD8
#define MASK_SCREEN_DRAW_PAGE_CALL 0x1C
#define MASK_SCREEN_DRAW_CELL_CALL 0xDC
// ItemScreen_Update's calls of ItemScreen_StepColumn for Left and Right, from its start.
#define ITEM_SCREEN_UPDATE_LEFT_CALL 0x170
#define ITEM_SCREEN_UPDATE_RIGHT_CALL 0x1A8

// The Gear screen (gUiScreens[UI_SCREEN_GEAR], docs/ui.md "Gear"). GearScreen_Draw queues
// titleBar and picture on 2, touchBackground on 4, page on 5 and, while cursorShown, cursor on 5.
typedef struct GearScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x4];
    /* 0x008 */ uint16_t archiveId; // its archive's, found by its slot 2
    /* 0x00A */ char unk_00A[0x2];
    /* 0x00C */ struct UiLayout* titleBar; // "Gear" and the clock
    /* 0x010 */ struct UiLayout* picture;  // the top screen's pictograph
    /* 0x014 */ struct UiLayout* page;     // the gear, the event items, Options and Return
    /* 0x018 */ struct UiLayout* touchBackground;
    /* 0x01C */ char unk_01C[0xC];
    /* 0x028 */ UiAnimPlayer* player; // its slot 11 waits for it to stop
    /* 0x02C */ char unk_02C[0x4];
    /* 0x030 */ UiAnim* outAnim; // player plays it when the screen closes
    /* 0x034 */ char unk_034[0xFC];
    /* 0x130 */ struct UiLayout* cursor; // its root carries its place
    /* 0x134 */ char unk_134[0x61];
    /* 0x195 */ uint8_t unk_195; // the button under the cursor; its slot 2 sets it to 4, the pictograph
    /* 0x196 */ uint8_t cursorShown;
    /* 0x197 */ uint8_t unk_197;
    /* 0x198 */ uint32_t held;     // whether the Options button is held, gathered since the last update
    /* 0x19C */ uint32_t heldPrev; // at the last update
    /* 0x1A0 */ uint32_t pressed;
    /* 0x1A4 */ uint8_t unk_1A4; // set when it leaves for the Options screen
} GearScreen;                    // size = 0x1A5 (at least)
// GearScreen_Draw's calls of LayoutDrawManager_Draw for page and cursor, from its start.
#define GEAR_SCREEN_DRAW_PAGE_CALL 0xB4
#define GEAR_SCREEN_DRAW_CURSOR_CALL 0xD4

// The Map screen (gUiScreens[UI_SCREEN_MAP], docs/ui.md "Map screen"). MapScreen_Draw queues the
// touch backdrops on 4, page on 5 and info on 2, and draws the maps itself.
typedef struct MapScreen {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x10];
    /* 0x014 */ struct UiLayout* unk_014;
    /* 0x018 */ struct UiLayout* page;    // the loupe or the arrows, A's button, the place name, Return
    /* 0x01C */ struct UiLayout* info;    // the top screen's place name and X's prompt
    /* 0x020 */ struct UiLayout* unk_020; // a title bar's kind (FUN_005f8934)
    /* 0x024 */ char unk_024[0x10];
    /* 0x034 */ struct UiWidget* unk_034; // the four FUN_00595f38 shows while the map goes on past the screen
    /* 0x038 */ struct UiWidget* unk_038;
    /* 0x03C */ struct UiWidget* unk_03C;
    /* 0x040 */ struct UiWidget* unk_040;
    /* 0x044 */ char unk_044[0x28];
    /* 0x06C */ void* model; // slot 2 makes it (Unk1D7194, include/unk_17f1f4.h)
    /* 0x070 */ char unk_070[0x6E0];
    /* 0x750 */ int32_t unk_750; // its slot 11 counts it down to 0
    /* 0x754 */ int32_t unk_754; // the frames its slot 11 has found it done
    /* 0x758 */ char unk_758[0x4];
    /* 0x75C */ float loupeX; // the touch point, x clamped to 244
    /* 0x760 */ float loupeY;
    /* 0x764 */ char unk_764[0x2A];
    /* 0x78E */ uint8_t unk_78E;
    /* 0x78F */ char unk_78F[0x2];
    /* 0x791 */ uint8_t unk_791; // FUN_00593360 sets it
} MapScreen;                     // size = 0x792 (at least)
// MapScreen_Draw's calls of LayoutDrawManager_Draw for page and info, from its start.
#define MAP_SCREEN_DRAW_PAGE_CALL 0x74
#define MAP_SCREEN_DRAW_INFO_CALL 0xE8

// The Ocarina screen (gUiScreens[UI_SCREEN_OCARINA], docs/ocarina.md). OcarinaScreen_Draw queues
// touchBackground on 4, then on 5 playLayout on "Play your instrument" (a tail call), or listLayout
// and, while its animations are done, cursor (a tail call).
typedef struct OcarinaScreen {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ uint16_t archiveId; // its archive's, found by its slot 2
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ struct UiLayout* touchBackground;
    /* 0x10 */ struct UiLayout* playLayout; // the prompt, the notes' buttons, the list's button, Cancel
    /* 0x14 */ struct UiLayout* listLayout; // the staff, the songs, the instrument's button, Cancel
    /* 0x18 */ struct UiLayout* cursor;     // on the song under it, its root carries its place
    /* 0x1C */ struct Unk63CD18* notes[8];  // the notes of the song under the cursor
    /* 0x3C */ void* unk_3C;                // the gUiScreens entry it goes to after a song
    /* 0x40 */ bool playPage;               // on "Play your instrument"; else on the song list
    /* 0x41 */ bool changingPage;           // while one page leaves and the other arrives
    /* 0x42 */ char unk_42[0x2];
    /* 0x44 */ int32_t songCursor; // the song list's entry, five to a row
} OcarinaScreen;                   // size = 0x48 (at least)
// OcarinaScreen_Draw's calls of LayoutDrawManager_Draw for playLayout, listLayout and cursor, from
// its start; the first and last are tail calls.
#define OCARINA_SCREEN_DRAW_PLAY_CALL 0x54
#define OCARINA_SCREEN_DRAW_LIST_CALL 0x74
#define OCARINA_SCREEN_DRAW_CURSOR_CALL 0xC0

// gOcarinaListSongs: an entry's value less this is its row of gOcarinaSongButtons.
#define OCARINA_LIST_SONG_BASE 0x12
#define OCARINA_LIST_SONGS 14
#define OCARINA_SONG_BUTTONS_SIZE 9

extern UiScreenContext gUiScreenContext; // 0x0072F5BC
// The table goes on past UI_SCREEN_COUNT: [8] is gOptionsUiScreen, [12] gFileSelectUiScreen, [13] gTitleUiScreen.
// Each is an Unk63A0DC (include/grezzo/class_0063a0dc.h).
extern struct Unk63A0DC* gUiScreens[]; // 0x00656B00
// The touch screens of the title (PRESS START) and of file select, outside gUiScreens: activeScreen
// points at one of them outside play (docs/ui.md).
extern TitleScreen gTitleUiScreen;           // 0x006F7FBC
extern FileSelectScreen gFileSelectUiScreen; // 0x006F79DC
extern OptionsScreen gOptionsUiScreen;       // 0x006F7350
// gUiScreens[UI_SCREEN_ITEMS] and [UI_SCREEN_MASKS].
extern ItemScreen gItemsUiScreen; // 0x006F42E0
extern ItemScreen gMasksUiScreen; // 0x006F6614
// gUiScreens[UI_SCREEN_GEAR].
extern GearScreen gGearUiScreen; // 0x006F4138
// gUiScreens[UI_SCREEN_MAP].
extern MapScreen gMapUiScreen; // 0x006F45C0
// gUiScreens[UI_SCREEN_OCARINA].
extern OcarinaScreen gOcarinaUiScreen; // 0x006F72FC
// gUiScreens[UI_SCREEN_SCHEDULE].
extern ScheduleScreen gScheduleUiScreen; // 0x006F6B44

extern uint8_t gOcarinaSongButtons[][OCARINA_SONG_BUTTONS_SIZE]; // 0x006A2AF6
extern uint8_t gOcarinaListSongs[OCARINA_LIST_SONGS];            // 0x00620D64
extern const u16 D_00620D48[OCARINA_LIST_SONGS];                 // 0x00620D48: the songs' messages

#ifdef __cplusplus
extern "C" UiScreenContext* UiScreenContext_Get(void); // 0x1B01B4: &gUiScreenContext
// The screens' slots: 2 finds the archive, 4 loads it, 6 says whether it is loaded, and the title's 12 lets it go.
extern "C" {
void FUN_005c0a7c(ItemScreen* self, UiScreenContext* context);          // 0x5C0A7C: the Items screens' base's slot 14
s32 FUN_005c2620(ItemScreen* self, UiScreenContext* context);           // 0x5C2620: the Items screens' base's slot 11
void FUN_005c2858(ItemScreen* self, UiScreenContext* context);          // 0x5C2858: the Items screens' base's slot 4
void FUN_005c2944(ItemScreen* self, UiScreenContext* context);          // 0x5C2944: the Items screens' base's slot 10
void FUN_005c2248(ItemScreen* self, s32 arg1);                          // 0x5C2248
void FUN_005bfcbc(ItemScreen* self);                                    // 0x5BFCBC: the Items screens' base's slot 2
void FUN_0059fffc(ItemScreen* self, UiScreenContext* context);          // 0x59FFFC: Masks' slot 10
void FUN_005c21a0(ItemScreen* self);                                    // 0x5C21A0
u32 FUN_0060a640(ItemScreen* self);                                     // 0x60A640
void ItemScreen_DrawBase(ItemScreen* self, UiScreenContext* context);   // 0x5C22CC
void ItemScreen_Draw(ItemScreen* self, UiScreenContext* context);       // 0x59E554: Items' slot 9
void MaskScreen_Draw(ItemScreen* self, UiScreenContext* context);       // 0x59F750: Masks' slot 9
void OptionsScreen_Draw(OptionsScreen* self, UiScreenContext* context); // 0x5A332C: Options' slot 9
void ItemScreen_FillSlots(ItemScreen* self);                            // 0x59EE68
void FUN_0059e3a4(ItemScreen* self);                                    // 0x59E3A4
void FUN_0059f49c(ItemScreen* self);                                    // 0x59F49C
void FUN_005a008c(ItemScreen* self);                                    // 0x5A008C
void FUN_005c1ea4(ItemScreen* self, s32 row, bool found, Vec3f* place); // 0x5C1EA4: an item button's icon
// Slot 26, a change of state from last: the base's, Items' and Masks'.
void FUN_005c0620(ItemScreen* self, UiScreenContext* context, u32 state, u32 last, s32 arg4);         // 0x5C0620
void FUN_0059e084(struct ItemsScreen* self, UiScreenContext* context, u32 state, u32 last, s32 arg4); // 0x59E084
void FUN_0059f184(struct MasksScreen* self, UiScreenContext* context, u32 state, u32 last, s32 arg4); // 0x59F184
void FUN_0059e17c(ItemScreen* self, UiScreenContext* context);              // 0x59E17C: Items' slot 14
s32 FUN_0059e704(ItemScreen* self, UiScreenContext* context);               // 0x59E704: Items' slot 11
void FUN_0059ed58(ItemScreen* self, UiScreenContext* context);              // 0x59ED58: Items' slot 4
void FUN_0059edd8(ItemScreen* self, UiScreenContext* context);              // 0x59EDD8: Items' slot 10
void FUN_0059f27c(ItemScreen* self, UiScreenContext* context);              // 0x59F27C: Masks' slot 14
s32 FUN_0059f904(ItemScreen* self, UiScreenContext* context);               // 0x59F904: Masks' slot 11
void FUN_005a1ef0(OptionsScreen* self);                                     // 0x5A1EF0: slot 2
void FUN_005a43dc(OptionsScreen* self);                                     // 0x5A43DC: slot 4
void FUN_005a3488(OptionsScreen* self);                                     // 0x5A3488: slot 12
void FUN_005a6f38(OcarinaScreen* self);                                     // 0x5A6F38: slot 2
void FUN_005a80a0(OcarinaScreen* self, UiScreenContext* context, s32 song); // 0x5A80A0
extern const char* D_00656AF0[3];                                           // TitleScreen.anims' names
void FUN_005a8400(TitleScreen* self);                                       // 0x5A8400: slot 7
void FUN_005a8278(TitleScreen* self);                                       // 0x5A8278: slot 2
void FUN_005a8610(TitleScreen* self);                                       // 0x5A8610: slot 4
void FUN_005b6590(FileSelectScreen* self);                                  // 0x5B6590: slot 2
void FUN_005ba370(FileSelectScreen* self);                                  // 0x5BA370: slot 12
void FUN_005bbd38(FileSelectScreen* self);                                  // 0x5BBD38: slot 4
bool FUN_005bb548(FileSelectScreen* self, UiScreenContext* context);        // 0x5BB548: slot 6
void FUN_005bbdc0(FileSelectScreen* self, UiScreenContext* context);        // 0x5BBDC0: slot 10
bool FUN_005ba500(FileSelectScreen* self, UiScreenContext* context);        // 0x5BA500: slot 11
s32 FUN_005a3e68(OptionsScreen* self, UiScreenContext* context);            // 0x5A3E68
void FUN_005a538c(GearScreen* self);                                        // 0x5A538C: slot 2
s32 FUN_005a6c48(GearScreen* self, UiScreenContext* context);               // 0x5A6C48
bool FUN_005a61f4(GearScreen* self, UiScreenContext* context);              // 0x5A61F4: slot 11
void FUN_005a6134(GearScreen* self, UiScreenContext* context);              // 0x5A6134: slot 12
s32 FUN_005a7c98(OcarinaScreen* self, UiScreenContext* context);            // 0x5A7C98
void FUN_005a7258(OcarinaScreen* self, UiScreenContext* context);           // 0x5A7258: the song list's buttons
void FUN_005a6fc0(OcarinaScreen* self, UiScreenContext* context);           // 0x5A6FC0: the playing page's
void OcarinaScreen_Update(OcarinaScreen* self, UiScreenContext* context);   // 0x5A7D00
void FUN_005a7704(OcarinaScreen* self, UiScreenContext* context);           // 0x5A7704: slot 12
s32 FUN_005a8540(TitleScreen* self, UiScreenContext* context);              // 0x5A8540
void FUN_005a8390(TitleScreen* self, UiScreenContext* context);             // 0x5A8390
void FUN_005a85a8(TitleScreen* self);                                       // 0x5A85A8
void FUN_005a82fc(TitleScreen* self);                                       // 0x5A82FC: plays the select animation
void FUN_005a8314(TitleScreen* self);                                       // 0x5A8314: plays the in animation
// Slot 9, the draw: the touch background on queue 4, PRESS START on queue 5.
void FUN_005a835c(TitleScreen* self);                         // 0x5A835C
void FUN_00593360(MapScreen* self, UiScreenContext* context); // 0x593360: closes what it shows, to the main screen
struct Unk5F1378;
s32 FUN_005f1378(struct Unk5F1378* self); // 0x5F1378: page's opening animation
// Slot 10 of the Map, Options and Gear screens: each clears D_00656010; Map's and Gear's then step the owner (Gear's
// also closes the message window, as Unk63A0DC's slot 10).
void FUN_00599a54(MapScreen* self, UiScreenContext* context);     // 0x599A54
void FUN_00593178(MapScreen* self);                               // 0x593178: the Map screen's slot 2, makes model
void FUN_005a4464(OptionsScreen* self, UiScreenContext* context); // 0x5A4464
void FUN_0059415c(MapScreen* self, UiScreenContext* context);     // 0x59415C
void FUN_00595f38(MapScreen* self);                               // 0x595F38
bool FUN_005975cc(MapScreen* self, UiScreenContext* context);     // 0x5975CC: the Map screen's slot 11
void FUN_005a6f04(GearScreen* self, UiScreenContext* context);    // 0x5A6F04
void FUN_005a5448(GearScreen* self, UiScreenContext* context);    // 0x5A5448: opens the pictograph
void FUN_005a580c(GearScreen* self, UiScreenContext* context);    // 0x5A580C: moves the cursor
void FUN_005a58e8(GearScreen* self, UiScreenContext* context);    // 0x5A58E8: the buttons, while nothing is open
void ScheduleScreen_Update(ScheduleScreen* self, UiScreenContext* context);       // 0x5B48CC: slot 8
void ScheduleScreen_UpdateCommon(ScheduleScreen* self, UiScreenContext* context); // 0x5AB0FC
// The main screen's: slots 7 and 12, and what its slots call.
void FUN_0059b644(MainScreen* self, UiScreenContext* context);             // 0x59B644: slot 7
void FUN_0059b4f8(MainScreen* self, UiScreenContext* context);             // 0x59B4F8: slot 12
void MainScreen_UpdateButtons(MainScreen* self, UiScreenContext* context); // 0x59A9E4
void FUN_0059aca8(MainScreen* self);                                       // 0x59ACA8
void FUN_0059b1b0(MainScreen* self, UiOwner* owner);                       // 0x59B1B0
void FUN_0059b040(MainScreen* self);                                       // 0x59B040
void FUN_0059ae2c(MainScreen* self);                                       // 0x59AE2C
// The owner's step for whatever it keeps at 0x00 and its state byte at 0x159; unread.
void FUN_005a1c88(UiOwner* owner); // 0x5A1C88
}

// The touch screen's changes, an empty class reached through an inline getter: its static is the game's COMDAT
// static at 0x6B0A38 (guard 0x6B0A34, 100 sites), whose destructor (0x1DF7D8, `bx lr`) is registered through
// __aeabi_atexit (docs/compiler.md, Function-local statics).
class UiScreenMgr {
  public:
    // The getter: the static is built on first use (its constructor does nothing) and destroyed at exit.
    static UiScreenMgr& Get() {
        static UiScreenMgr sInstance;
        return sInstance;
    }
    UiScreenMgr() {
    }
    ~UiScreenMgr(); // 0x1DF7D8
    // Whether two screens are the same one. Always inlined, so the game has no copy of it. It is a function because the
    // game has the first of the two in a register before the getter's static is checked, as an argument is: 0x59ED58,
    // 0x59EDD8, 0x59FF7C, 0x59FFFC and 0x5C2944 all need it.
    static bool IsSame(void* screen, void* other) {
        return screen == other;
    }
    // The Items screen's slots 4 and 10 read a gUiScreens entry after the getter, with nothing else between.
    void* GetScreen(s32 index) {
        return gUiScreens[index];
    }
    // Asks Game_Loop to change to screen (a gUiScreens entry) at its next screen step.
    void ChangeScreen(void* screen) {
        UiScreenContext* ctx = UiScreenContext_Get();

        if (ctx->unk_10 && ctx->unk_11) {
            ctx->nextScreen = screen;
        }
    }
};
#endif

static inline void UiWidget_SetTranslateX(UiWidgetPlace* place, f32 x) {
    if (place->translate.x != x) {
        place->translate.x = x;
        place->flags |= UI_WIDGET_TRANSLATE_X;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_X;
        if (x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
    }
}

#endif
