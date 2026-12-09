// Layouts: widgets, the HUD, the draw queues and quad batches (docs/hud.md, docs/ui.md).
#ifndef MM3D_Z3DLAYOUT_H
#define MM3D_Z3DLAYOUT_H

#include "types.h"
#include "z3Dmath.h"

// PlayState.aButtonDoAction: a word cell of the action sheet, or none (docs/hud.md).
#define DO_ACTION_NONE 10
#define DO_ACTION_WORDS 38
#define DO_ACTION_DECIDE 6 // mm's DO_ACTION_DECIDE, Interface_SetAButtonDoAction's word
#define BUTTON_ENABLED 0
#define BUTTON_DISABLED 0xFF

// A node of a layout's tree (docs/hud.md).
#define UI_WIDGET_VISIBLE 0x1             // flags
#define UI_WIDGET_VISIBLE_CHANGED 0x20000 // flags: set by a change; activeFlags: set while visible
#define UI_WIDGET_TRANSLATE_X 0x100       // flags: translate.x was set; activeFlags: it is the default, 0
#define UI_WIDGET_TRANSLATE_Y 0x200
#define UI_WIDGET_SCALE_X 0x800 // flags: scale.x was set; activeFlags: it is the default, 1
#define UI_WIDGET_SCALE_Y 0x1000
#define UI_WIDGET_FLAGS_HIDDEN 0x0FFFFF0E
#define UI_WIDGET_ACTIVE_FLAGS_HIDDEN 0x0FFDFF00

typedef struct UiWidget {
    /* 0x000 */ void* vtable;
    /* 0x004 */ struct UiLayout* owner;
    /* 0x008 */ struct UiWidget** siblings; // the parent's children, NULL for a root
    /* 0x00C */ int32_t index;              // in siblings, -1 for a root
    /* 0x010 */ const char* name;
    /* 0x014 */ struct UiWidget** children;
    /* 0x018 */ uint32_t childCount;
    /* 0x01C */ char unk_01C[0x4];
    /* 0x020 */ struct UiLayout* layout; // the layout a widget stands for, or NULL
    /* 0x024 */ char unk_024[0x4];
    /* 0x028 */ void* element;   // what the pane draws: a text or a picture (docs/ui.md "Elements")
    /* 0x02C */ float bounds[4]; // left, top, right, bottom on the screen, as last drawn
    /* 0x03C */ Vec3f translate; // from the parent's origin, y down; a root's from the screen's top left
    /* 0x048 */ Vec3f scale;
    /* 0x054 */ char unk_054[0x2C];
    /* 0x080 */ float alpha;
    /* 0x084 */ uint32_t flags; // UI_WIDGET_*
    /* 0x088 */ uint32_t activeFlags;
    /* 0x08C */ char unk_08C[0x54];
    /* 0x0E0 */ float world[3][4]; // the widget's screen transform as last drawn; x moves at [0][3]
    /* 0x110 */ char unk_110[0x2C];
} UiWidget; // size = 0x13C

typedef struct UiLayout {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void* layoutClass;
    /* 0x008 */ UiWidget root;
    /* 0x144 */ char unk_144[0x2C];
} UiLayout; // size = 0x170

// Joker.Main.Play.AActionIcon and BActionIcon.
typedef struct PlayActionIcon {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ char unk_170[0x20];
    /* 0x190 */ uint16_t textNum;    // the label shown: PlayState.aButtonDoAction once the change has played
    /* 0x192 */ uint8_t changeState; // 0 settled, 1 the old word leaving, 2 the new one arriving
} PlayActionIcon;                    // size = 0x194 (at least)

// Joker.Main.Play.Hud: the top screen's clock and action buttons.
typedef struct PlayHud {
    /* 0x000 */ UiLayout layout;
    /* 0x170 */ UiWidget* chatAlert;
    /* 0x174 */ UiWidget* eventTimer;
    /* 0x178 */ UiWidget* gyroGroup;
    /* 0x17C */ UiWidget* shootingFrame;
    /* 0x180 */ UiWidget* aActionButton;
    /* 0x184 */ UiWidget* bActionButton;
    /* 0x188 */ char unk_188[0x20];
    /* 0x1A8 */ PlayActionIcon* aActionIcon;
    /* 0x1AC */ PlayActionIcon* bActionIcon;
    /* 0x1B0 */ char unk_1B0[0x54];
    /* 0x204 */ UiWidget* lastTimerGroup; // last_timer_g: the final hours' countdown
    /* 0x208 */ UiWidget* gameTimerGroup; // game_timer_g: the clock, its day bar and frame
    /* 0x20C */ char unk_20C[0x24];
    /* 0x230 */ float opacity; // set every frame; PlayHud_Draw draws nothing at 0
} PlayHud;                     // size = 0x234 (at least)

// The main touch screen (gUiScreens[UI_SCREEN_MAIN], docs/hud.md "The view icon").
typedef struct MainScreen {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ UiWidget* camChange;  // cam_change: the eye, "View"
    /* 0x24 */ UiWidget* camPicture; // cam_picture: the pictograph box
    /* 0x28 */ UiWidget* camReturn;  // cam_return: the camera, "Return"
} MainScreen;                        // size = 0x2C (at least)

// gUiCommonLayouts.
#define UI_LAYOUT_TOUCH_PANEL 0 // Joker.Main.Play.TouchPanel: the main touch screen's HUD
#define UI_LAYOUT_BACKGROUND 1
#define UI_LAYOUT_HUD 2 // PlayHud
#define UI_LAYOUT_COUNT 49

// LayoutManager_FindId's answer for a name the project lacks.
#define LAYOUT_ID_NONE 0xFFFF
// LayoutManager_Create's third argument, as every caller passes it.
#define LAYOUT_CREATE_FLAGS 0x30000
// Joker.Main.Play.ItemIconButton: its Joker.Main.ItemIcon.
#define ITEM_ICON_BUTTON_ICON 0x1C0
// Texture_InitFromCtxb's object: a vtable, the ctxb header and the GPU texture (docs/ui.md "Elements").
#define TEXTURE_SIZE 0x58
// A picture element (vtable 0x63CEB8): its texture object, offset, size and texture rect (u, v,
// width, height).
#define PICTURE_TEXTURE 0x10
#define PICTURE_OFFSET 0x14
#define PICTURE_SIZE 0x20
#define PICTURE_UV 0x28
// A pane's element.
#define UI_PANE_ELEMENT 0x28
// A text element (vtable 0x63C864): its box's offset from the pane and size, its shadow's offset
// (none at 0, 0), its lines' alignment (TEXT_ALIGN_*) and vertical place in the box (0 and 3
// centred, 2 and 5 at the bottom, else the top), the gap after each glyph, its colours by colour
// code, RGBA floats, and its glyphs' quads, TEXT_GLYPH_SIZE bytes each, the first's top at TEXT_GLYPH_Y.
#define TEXT_OFFSET 0x10
#define TEXT_BOX 0x1C
#define TEXT_SHADOW 0x34
#define TEXT_ALIGNMENT 0x3C
#define TEXT_VERTICAL 0x40
#define TEXT_SPACING 0x48
#define TEXT_COLOURS 0x78
#define TEXT_COLOUR_SIZE 0x10
#define TEXT_COLOUR_COUNT 10
#define TEXT_GLYPHS 0x2FC
#define TEXT_GLYPH_COUNT 0x300
#define TEXT_GLYPH_ROOM 0x304
#define TEXT_GLYPH_SIZE 0x3C
#define TEXT_GLYPH_WIDTH 0x0C
#define TEXT_GLYPH_X 0x14
#define TEXT_GLYPH_Y 0x18
#define TEXT_GLYPH_SCALE 0x1C
#define TEXT_ALIGN_CENTRE 0
#define TEXT_ALIGN_LEFT 1
#define TEXT_ALIGN_RIGHT 2

// The frame's 2D draw queues (docs/hud.md "Minimap"): a drawable and its priority per entry, the
// queue drawn in ascending priority.
#define LAYOUT_DRAW_QUEUE_COUNT 8
#define LAYOUT_DRAW_QUEUE_CAPACITY 0x180
#define LAYOUT_DRAW_QUEUE_TOP 4   // the top screen's 2D, over the 3D
#define LAYOUT_DRAW_QUEUE_TOUCH 6 // the touch screen's map
// Graph_DrawTopScreen draws queues 0 to 3 on the top screen, 0 under the 3D and 1 to 3 over it;
// Graph_DrawFrame draws 4 and 5, where the title's, file select's and MainScreen's layouts land on
// the touch screen (docs/ui.md "Title and file select").
#define LAYOUT_DRAW_QUEUE_TOP_BACK 0
#define LAYOUT_DRAW_QUEUE_TOP_1 1
#define LAYOUT_DRAW_QUEUE_TOP_2 2
#define LAYOUT_DRAW_QUEUE_TOP_3 3
#define LAYOUT_DRAW_QUEUE_TOUCH_BACK 4
#define LAYOUT_DRAW_QUEUE_TOUCH_5 5
// Graph_DrawTopScreen's draw of queue 1, from its start.
#define GRAPH_DRAW_TOP_QUEUE_1_CALL 0x2CC

typedef struct LayoutDrawManager {
    /* 0x0000 */ char unk_0000[0x14];
    /* 0x0014 */ uint32_t queueCounts[LAYOUT_DRAW_QUEUE_COUNT];
    /* 0x0034 */ char unk_0034[0x544];
    /* 0x0578 */ void* queues[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY];
    /* 0x3578 */ uint32_t priorities[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY];
} LayoutDrawManager; // size = 0x6578 (at least)

// Screen-space quads made each frame: quad i is the corners scaled by sizes[i], turned by
// rotations[i] and moved to positions[i], in its screen's pixels from the top left.
typedef struct QuadBatch {
    /* 0x000 */ char unk_000[0x2B8];
    /* 0x2B8 */ Vec3f* positions;
    /* 0x2BC */ float* rotations; // 12 a quad: three rows of four
    /* 0x2C0 */ Vec3f* sizes;
    /* 0x2C4 */ uint32_t capacity;
    /* 0x2C8 */ uint32_t count;
    /* 0x2CC */ Vec3f corners[4];
    /* 0x2FC */ char unk_2FC[0x9C];
    /* 0x398 */ float* colors; // 16 a quad: four RGBA corners, or none
} QuadBatch;                   // size = 0x39C (at least)

// A draw queue's layouts by order (0x1B87CC, docs/ui.md "Making layouts"); the manager
// LayoutDrawManager_Draw takes holds each queue's list at +8 + queue * 4.
#define LAYOUT_DRAW_MANAGER_LISTS 8
#define LAYOUT_DRAW_ORDERS 16
#define LAYOUT_DRAW_ORDER_CAPACITY 32
typedef struct LayoutDrawList {
    /* 0x000 */ char unk_000[4];
    /* 0x004 */ void* layouts[LAYOUT_DRAW_ORDERS][LAYOUT_DRAW_ORDER_CAPACITY];
    /* 0x804 */ uint32_t counts[LAYOUT_DRAW_ORDERS];
    /* 0x844 */ uint32_t total;
} LayoutDrawList;

extern UiLayout* gUiCommonLayouts[UI_LAYOUT_COUNT]; // 0x006B7B94
extern LayoutDrawManager gLayoutDrawManager;        // 0x0071B000
// LayoutManager.cpp's: the layout project rom:/layout/Joker.mfpj and the layouts made from it.
extern uint8_t gLayoutManager[]; // 0x007CDC9C
// The touch screen's map in play: the room's two layers, and its markers (the player's arrow).
extern QuadBatch* gMinimapQuads[2];    // 0x006890EC
extern QuadBatch* gMinimapMarkerQuads; // 0x00728198

#endif
