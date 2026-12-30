// Layouts: widgets, the HUD, the draw queues and quad batches (docs/hud.md, docs/ui.md).
#ifndef MM3D_Z3DLAYOUT_H
#define MM3D_Z3DLAYOUT_H

#include "types.h"
#include "color.h"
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
#define UI_WIDGET_TRANSLATE_Z 0x400
#define UI_WIDGET_SCALE_X 0x800 // flags: scale.x was set; activeFlags: it is the default, 1
#define UI_WIDGET_SCALE_Y 0x1000
#define UI_WIDGET_RED_CHANGED 0x800000
#define UI_WIDGET_GREEN_CHANGED 0x1000000
#define UI_WIDGET_BLUE_CHANGED 0x2000000
#define UI_WIDGET_ALPHA_CHANGED 0x4000000
#define UI_WIDGET_COLOR_CHANGED 0x7800000 // the four of them
#define UI_WIDGET_FLAGS_HIDDEN 0x0FFFFF0E
#define UI_WIDGET_ACTIVE_FLAGS_HIDDEN 0x0FFDFF00

// A widget's place block (+0x3C): what UiWidget_SetVisible (0x1E11AC) takes.
typedef struct UiWidgetPlace {
    /* 0x00 */ Vec3f translate; // from the parent's origin, y down; a root's from the screen's top left
    /* 0x0C */ Vec3f scale;
    /* 0x18 */ char unk_18[0x20];
    /* 0x38 */ Vec3f color; // red, green and blue
    /* 0x44 */ float alpha;
    /* 0x48 */ uint32_t flags; // UI_WIDGET_*
    /* 0x4C */ uint32_t activeFlags;
} UiWidgetPlace; // size = 0x50

#ifdef __cplusplus
// What a pane draws: a text or a picture (docs/ui.md "Elements"), as far as the C reads it.
struct UiElement {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual bool vfunc_10(float* bounds, s32 arg1, f32 x, f32 y); // [4] whether the point is in it

    /* 0x04 */ u16 type; // 3 for a text's, 4 to 7 for a picture's (widget_element_by_type.cpp)
};

// The element of a pane that marks a place in a page ("item_set_pos00"), as far as the C reads it. The name is a
// placeholder.
struct PlaceElement : public UiElement {
    /* 0x06 */ char unk_06[0x6];
    /* 0x0C */ Vec3f pos;
};

// A glyph's quad, as TextElement_AddGlyph writes it.
struct TextGlyph {
    /* 0x00 */ void* record; // the glyph's record in the font
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 width;
    /* 0x10 */ s32 height;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 scale;
    /* 0x20 */ char unk_20[0x18];
    /* 0x38 */ s32 color;
}; // size = 0x3C

// How a text is laid out and coloured, as far as the C and docs/ui.md read it.
struct TextStyle {
    /* 0x00 */ struct Unk199900* texture;
    /* 0x04 */ struct Unk199900* texture2;
    /* 0x08 */ struct Unk196A58* unk_08;
    /* 0x0C */ Vec2f shadow;
    /* 0x14 */ s32 alignment; // TEXT_ALIGN_*
    /* 0x18 */ s32 vertical;
    /* 0x1C */ s32 color; // the colour code it starts with
    /* 0x20 */ s32 spacing;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ Color_RGBAf unk_30;
    /* 0x40 */ Color_RGBAf unk_40;
    /* 0x50 */ Color_RGBAf colors[10]; // by colour code
    /* 0xF0 */ char unk_F0[0x3];
    /* 0xF3 */ u8 unk_F3; // FUN_001c4b40 and FUN_001d7440 set it and the two floats
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 unk_F8;
}; // size = 0xFC

// Where a text's print has got to.
struct TextPrint {
    /* 0x000 */ char unk_000[0x94];
    /* 0x094 */ s32 penX;
    /* 0x098 */ s32 penY;
    /* 0x09C */ char unk_09C[0x110];
    /* 0x1AC */ s32 color;
    /* 0x1B0 */ char unk_1B0[0x28];
}; // size = 0x1D8

// The text element, whose vtable address point is 0x63C864.
struct TextElement : public UiElement {
    /* 0x006 */ char unk_006[0xA];
    /* 0x010 */ Vec3f offset;
    /* 0x01C */ Vec2f box;
    /* 0x024 */ void* heap;
    /* 0x028 */ TextStyle style;
    /* 0x124 */ TextPrint print;
    /* 0x2FC */ TextGlyph* glyphs;
    /* 0x300 */ s32 glyphCount;
    /* 0x304 */ s32 glyphRoom;
    /* 0x308 */ s32 unk_308; // the count of the glyphs once laid out (0x195E78)
}; // size = 0x30C (at least)

extern "C" {
void FUN_0016929c(TextElement* self, const TextElement* other);  // 0x16929C: copies a text
void FUN_00195e78(TextElement* self, struct Unk63D224* message); // 0x195E78: lays a message out
void FUN_001c4b40(TextElement* self, s8 on);                     // 0x1C4B40
void FUN_001d7440(TextElement* self, bool on);                   // 0x1D7440
bool FUN_001d8730(TextElement* self);                            // 0x1D8730
}
#endif

// The class whose vtable address point is 0x63AB10 (header at 0x63AB08); its constructor is 0x5C5770.
typedef struct UiWidget {
#ifdef __cplusplus
    UiWidget();                                                      // 0x5C5770
    virtual ~UiWidget();                                             // [0] 0x5C57EC, [1] 0
    virtual void vfunc_08(UiWidget* parent, const char* name);       // [2] 0x5C5018: sets it up as a parent's child
    virtual void vfunc_0C(struct UiLayout* owner, const char* name); // [3] 0x5C5264: sets it up as a layout's root
    virtual void vfunc_10();                                         // [4] 0x5C5428: takes it out of its parent
    virtual void vfunc_14(void* arg0, void* arg1, void* arg2, float arg3, s32 arg4); // [5] 0x179F00
#else
    /* 0x000 */ void* vtable;
#endif
    /* 0x004 */ struct UiLayout* owner;
    /* 0x008 */ struct UiWidget** siblings; // the parent's children, NULL for a root
    /* 0x00C */ int32_t index;              // in siblings, -1 for a root
    /* 0x010 */ const char* name;
    /* 0x014 */ struct UiWidget** children;
    /* 0x018 */ uint32_t childCount;     // the slots in children
    /* 0x01C */ int32_t unk_01C;         // the children set: 0x5C55E8 counts it up and down
    /* 0x020 */ struct UiLayout* layout; // the layout a widget stands for, or NULL
    /* 0x024 */ uint16_t unk_024;        // 0xFFFF to start with
    /* 0x026 */ char unk_026[0x2];
    /* 0x028 */ struct UiElement* element;
    /* 0x02C */ float bounds[4]; // left, top, right, bottom on the screen, as last drawn
    /* 0x03C */ UiWidgetPlace place;
    /* 0x08C */ UiWidgetPlace unk_08C; // a second place block, set to the same start (0x5C4DA4)
    /* 0x0DC */ uint8_t unk_0DC;       // 1 once set up; slot 4 does nothing without it
    /* 0x0DD */ uint8_t unk_0DD;
    /* 0x0DE */ char unk_0DE[0x1];
    /* 0x0DF */ uint8_t unk_0DF;     // 7 to start with
    /* 0x0E0 */ float world[3][4];   // the widget's screen transform as last drawn; x moves at [0][3]
    /* 0x110 */ float unk_110[2][3]; // the identity to start with
    /* 0x128 */ int32_t unk_128[4];
    /* 0x138 */ uint32_t unk_138;
} UiWidget; // size = 0x13C

// Inlined by Grezzo's layouts: each changes nothing when bit 0 already matches.
static inline void UiWidget_Show(UiWidgetPlace* place) {
    if (!(place->flags & UI_WIDGET_VISIBLE)) {
        place->flags |= UI_WIDGET_VISIBLE | UI_WIDGET_VISIBLE_CHANGED;
        place->activeFlags |= UI_WIDGET_VISIBLE_CHANGED;
    }
}

static inline void UiWidget_Hide(UiWidgetPlace* place) {
    if (place->flags & UI_WIDGET_VISIBLE) {
        place->flags = (place->flags & ~UI_WIDGET_VISIBLE) | UI_WIDGET_VISIBLE_CHANGED;
        place->activeFlags &= ~UI_WIDGET_VISIBLE_CHANGED;
    }
}

// UiWidget_SetVisible's body (0x1E11AC), which Grezzo's layouts also inline.
static inline void UiWidgetPlace_SetVisible(UiWidgetPlace* place, bool visible) {
    u32 bit = visible ? UI_WIDGET_VISIBLE : 0;

    if ((place->flags & UI_WIDGET_VISIBLE) != bit) {
        place->flags &= ~UI_WIDGET_VISIBLE;
        place->flags |= bit;
        place->flags |= UI_WIDGET_VISIBLE_CHANGED;
        place->activeFlags &= ~UI_WIDGET_VISIBLE_CHANGED;
        if (visible) {
            place->activeFlags |= UI_WIDGET_VISIBLE_CHANGED;
        }
    }
}

// Moves a widget, unless it is there: each axis' dirty bit, and in activeFlags whether it is the default, 0.
// FUN_00191df4's body, which the layouts also inline.
static inline void UiWidgetPlace_SetAlpha(UiWidgetPlace* place, float alpha) {
    if (place->alpha != alpha) {
        place->alpha = alpha;
        place->flags |= UI_WIDGET_ALPHA_CHANGED;
        place->activeFlags &= ~UI_WIDGET_ALPHA_CHANGED;
        if (alpha == 1.0f) {
            place->activeFlags |= UI_WIDGET_ALPHA_CHANGED;
        }
    }
}

static inline void UiWidgetPlace_SetTranslate(UiWidgetPlace* place, const Vec3f* translate) {
    if ((place->translate.x != translate->x) || (place->translate.y != translate->y) ||
        (place->translate.z != translate->z)) {
        place->translate = *translate;
        place->flags |= UI_WIDGET_TRANSLATE_X | UI_WIDGET_TRANSLATE_Y | UI_WIDGET_TRANSLATE_Z;
        place->activeFlags &= ~(UI_WIDGET_TRANSLATE_X | UI_WIDGET_TRANSLATE_Y | UI_WIDGET_TRANSLATE_Z);
        if (translate->x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
        if (translate->y == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Y;
        }
        if (translate->z == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Z;
        }
    }
}

static inline void UiWidget_SetTranslate(UiWidget* widget, const Vec3f& translate) {
    UiWidgetPlace_SetTranslate(&widget->place, &translate);
}

// The class at 0x63AB30, the base of Grezzo's layout classes (include/grezzo/class_0063ab30.h).
typedef struct UiLayout {
#ifdef __cplusplus
    UiLayout();                                                               // 0x5C5910
    virtual ~UiLayout();                                                      // [0] 0x5C595C, [1] 0 (--vfe)
    virtual void vfunc_08(Vec3f v);                                           // [2] 0x5C5810
    virtual void vfunc_0C();                                                  // [3] 0x5C53EC
    virtual void vfunc_10(void* a, void* b, void* c, float speed, s32 extra); // [4] 0x161AB4
#else
    /* 0x000 */ void* vtable;
#endif
    /* 0x004 */ void* layoutClass;
    /* 0x008 */ UiWidget root;
    /* 0x144 */ struct Unk63AC50** unk_144; // the panes (include/grezzo/class_0063aa60.h)
    /* 0x148 */ s32 unk_148;                // how many
    /* 0x14C */ struct UiAnimPlayer** players;
    /* 0x150 */ s32 playerCount;
    /* 0x154 */ UiWidget** entries;
    /* 0x158 */ s32 entryCount;
    /* 0x15C */ void* unk_15C;
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ uint8_t unk_164;
    /* 0x165 */ char unk_165[0x3];
    /* 0x168 */ void* unk_168;
} UiLayout; // size = 0x16C (0x60AD30 returns it)

// A layout animation (UiAnimPlayer's anim), as far as UiAnimPlayer_SetFrame reads it.
typedef struct UiAnim {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s32 frameCount;           // the frame UiAnimPlayer_SetFrame wraps or clamps at
    /* 0x10 */ struct Unk198838** items; // what it moves, one a widget (FUN_0017ffd4)
    /* 0x14 */ s32 itemCount;
} UiAnim;

// A layout animation player (UiAnimPlayer_Play's first argument), as far as the C reads it.
typedef struct UiAnimPlayer {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ uint8_t playing; // UiAnimPlayer_Play sets it when it is given an animation
    /* 0x09 */ uint8_t mode;    // UiAnimPlayer_Play's third argument
    /* 0x0A */ uint8_t unk_0A;  // UiAnimPlayer_Play sets it
    /* 0x0B */ char unk_0B[0x1];
    /* 0x0C */ UiAnim* anim; // UiAnimPlayer_Play's second argument
    /* 0x10 */ float frame;  // UiAnimPlayer_SetFrame's
    /* 0x14 */ float speed;  // 1 from FUN_00179e40
} UiAnimPlayer;

// Joker.Main.Play.AActionIcon and BActionIcon.
typedef struct PlayActionIcon {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ char unk_170[0x20];
    /* 0x190 */ uint16_t textNum;    // the label shown: PlayState.aButtonDoAction once the change has played
    /* 0x192 */ uint8_t changeState; // 0 settled, 1 the old word leaving, 2 the new one arriving
} PlayActionIcon;                    // size = 0x194 (at least)

// Joker.Main.ItemIcon (docs/ui.md "Item icons"), as far as the C reads it.
typedef struct ItemIcon {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ char unk_170[0x4];
    /* 0x174 */ s32 frame;       // ItemIcon_SetFrame's: a frame of the item sheet, or ITEM_ICON_NONE
    /* 0x178 */ s32 number;      // ItemIcon_SetCount's
    /* 0x17C */ UiWidget* count; // the count's two digits
    /* 0x180 */ UiWidget* tens;  // the first of them, hidden below 10
    /* 0x184 */ UiAnimPlayer* framePlayer;
    /* 0x188 */ UiAnimPlayer* tensPlayer; // each digit is its player's frame
    /* 0x18C */ UiAnimPlayer* onesPlayer;
    /* 0x190 */ UiAnimPlayer* colorPlayer; // its frame is ITEM_ICON_COUNT_* (FUN_006122e0)
} ItemIcon;                                // size = 0x194 (at least)

extern "C" {
bool FUN_0060ad44(UiWidget* self, s32 arg1, f32 x, f32 y); // 0x60AD44: whether a point is in a widget's tree
void ItemIcon_SetFrame(ItemIcon* self, s32 frame);         // 0x601B78
void FUN_00601bf0(ItemIcon* self, bool show);              // 0x601BF0: shows or hides its count
bool FUN_00601c34(ItemIcon* self, s32 index);              // 0x601C34: plays one of its animations
void ItemIcon_SetCount(ItemIcon* self, s32 count);         // 0x601FF4
s32 ItemIcon_GetCount(ItemIcon* self);                     // no copy in the game (symbols/removed.csv)
u32 FUN_006122f8(ItemIcon* self);                          // 0x6122F8: whether its count shows
u8 FUN_006122e0(ItemIcon* self);                           // 0x6122E0: its count's color, ITEM_ICON_COUNT_*
void ItemIcon_SetCountColor(ItemIcon* self, u8 color);     // 0x601B54: ITEM_ICON_COUNT_*
void ItemScreen_CountColor(ItemIcon* self, u8 item);       // 0x5A1738
#define ITEM_ICON_COUNT_NORMAL 0
#define ITEM_ICON_COUNT_FULL 1
#define ITEM_ICON_COUNT_EMPTY 2
}

// Joker.Main.Play.ItemIconButton: an Items or Masks screen's cell.
typedef struct ItemIconButton {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ char unk_170[0x14];
    /* 0x184 */ struct UiButtonListener* listener; // the screen's second base
    /* 0x188 */ char unk_188[0x38];
    /* 0x1C0 */ ItemIcon* icon; // ITEM_ICON_BUTTON_ICON
} ItemIconButton;               // size = 0x1C4 (at least)

// Joker.Main.Play.Hud: the top screen's clock and action buttons.
typedef struct PlayHud {
    /* 0x000 */ UiLayout layout;
    /* 0x16C */ u32 unk_16C;
    /* 0x170 */ UiWidget* chatAlert;
    /* 0x174 */ UiWidget* eventTimer;
    /* 0x178 */ UiWidget* gyroGroup;
    /* 0x17C */ UiWidget* shootingFrame;
    /* 0x180 */ UiWidget* aActionButton;
    /* 0x184 */ UiWidget* bActionButton;
    /* 0x188 */ UiAnim* chatAnims[3]; // these two are named as in Unk63C198, a second view of this object
    /* 0x194 */ UiAnimPlayer* chatPlayer;
    /* 0x198 */ char unk_198[0x4];
    /* 0x19C */ u8 unk_19C;
    /* 0x19D */ char unk_19D[0x7];
    /* 0x1A4 */ UiLayout* eventTimerLayout;
    /* 0x1A8 */ PlayActionIcon* aActionIcon;
    /* 0x1AC */ PlayActionIcon* bActionIcon;
    /* 0x1B0 */ UiLayout* countdownLayout; // Joker.Main.Play.Countdown.countdown
    /* 0x1B4 */ u16 countdownArchiveId;    // 0xFFFF when not loaded
    /* 0x1B6 */ char unk_1B6[0x2];
    /* 0x1B8 */ UiLayout* perfectLayout; // Joker.Main.Play.Perfect.Perfect
    /* 0x1BC */ u16 perfectArchiveId;    // likewise
    /* 0x1BE */ char unk_1BE[0x6];
    /* 0x1C4 */ UiAnimPlayer* players[17];
    /* 0x208 */ UiWidget* lastTimerGroup; // last_timer_g: the final hours' countdown
    /* 0x20C */ UiWidget* gameTimerGroup; // game_timer_g: the clock, its day bar and frame
    /* 0x210 */ char unk_210[0x18];
    /* 0x228 */ UiWidget* minigameGroup;
    /* 0x22C */ u8 unk_22C;
    /* 0x22D */ char unk_22D[0x3];
    /* 0x230 */ float opacity; // set every frame; PlayHud_Draw draws nothing at 0
} PlayHud;                     // size = 0x234 (at least)

extern "C" {
void PlayHud_Draw(PlayHud* self, struct PlayState* play);    // 0x19531C
void FUN_001b6c40(UiLayout* layout, struct PlayState* play); // 0x1B6C40
}

// The main touch screen (gUiScreens[UI_SCREEN_MAIN], docs/hud.md "The view icon").
typedef struct MainScreen {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ UiWidget* unk_0C; // shown in a temple or a spider house (FUN_00160ecc)
    /* 0x10 */ char unk_10[0x10];
    /* 0x20 */ UiWidget* camChange;  // cam_change: the eye, "View"
    /* 0x24 */ UiWidget* camPicture; // cam_picture: the pictograph box
    /* 0x28 */ UiWidget* camReturn;  // cam_return: the camera, "Return"
    /* 0x2C */ UiWidget* unk_2C;     // hidden while FUN_00175ae0 or FUN_00177940 says so
    /* 0x30 */ char unk_30[0x8];
    /* 0x38 */ struct UiLayout* unk_38; // queue 5
    /* 0x3C */ struct UiLayout* unk_3C; // queue 4
    /* 0x40 */ struct UiLayout* unk_40; // queue 4, with the minimap, on the way to the Map screen
    /* 0x44 */ struct UiStateLayout* buttons[10];
    /* 0x6C */ char unk_6C[0x10];
    /* 0x7C */ ItemIcon* unk_7C;
    /* 0x80 */ char unk_80[0xC];
    /* 0x8C */ struct UiLayout* unk_8C; // shown with unk_0C
    /* 0x90 */ struct UiLayout* unk_90; // shown with unk_0C once unk_1E6 is 10 or more
    /* 0x94 */ UiAnimPlayer* unk_94;    // unk_38's; FUN_0059b644 plays "in_menu_top_anim" on it
    /* 0x98 */ char unk_98[0x18];
    /* 0xB0 */ UiAnimPlayer* unk_B0; // frame 0 in a temple, 1 in a spider house
    /* 0xB4 */ char unk_B4[0x4];
    /* 0xB8 */ UiAnimPlayer* unk_B8;
    /* 0xBC */ char unk_BC[0x124];
    /* 0x1E0 */ s16 unk_1E0; // FUN_0059b644 sets this and the next three to -1
    /* 0x1E2 */ s16 unk_1E2;
    /* 0x1E4 */ s16 unk_1E4;
    /* 0x1E6 */ s8 unk_1E6;
    /* 0x1E7 */ char unk_1E7[0x7];
    /* 0x1EE */ u8 unk_1EE;
    /* 0x1EF */ s8 unk_1EF;
} MainScreen; // size = 0x1F0 (at least)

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

// The frame's 2D draw queues (docs/hud.md "Minimap"), which the object at 0x71B000 holds
// (include/grezzo/class_0063a44c.h): a drawable and its priority per entry, the queue drawn in ascending priority.
#define LAYOUT_DRAW_QUEUE_COUNT 8
#define LAYOUT_DRAW_QUEUE_CAPACITY 0x180
#define LAYOUT_DRAW_QUEUE_TOP 4   // the top screen's 2D, over the 3D
#define LAYOUT_DRAW_QUEUE_TOUCH 6 // the touch screen's map
// The queues of what LayoutDrawManager_Get returns, another object:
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
    LayoutDrawList();          // 0x109DD8
    virtual ~LayoutDrawList(); // [0] FUN_00106128 calls it through the vtable (0x63CD48)

    /* 0x004 */ void* layouts[LAYOUT_DRAW_ORDERS][LAYOUT_DRAW_ORDER_CAPACITY];
    /* 0x804 */ uint32_t counts[LAYOUT_DRAW_ORDERS];
    /* 0x844 */ uint32_t total;
} LayoutDrawList;

extern UiLayout* gUiCommonLayouts[UI_LAYOUT_COUNT]; // 0x006B7B94
extern const char* D_006567F0[UI_LAYOUT_COUNT];     // the names gUiCommonLayouts are made from
#ifdef __cplusplus
extern "C" {
s8 FUN_005f8934(UiLayout* layout); // its word at +0x198's byte at +8 (UiAnimPlayer's playing, if that is what it is)
int FUN_005f445c(UiLayout* layout);
void FUN_00126b3c(LayoutDrawList* list);   // 0x126B3C: empties the list
void FUN_0011644c(struct Unk6B35B0* self); // 0x11644C
}

// The holder of gUiCommonLayouts: an empty class reached through an inline getter. Its static is the game's COMDAT
// static at 0x6B0A50 (guard 0x6B0A4C, 39 sites), whose destructor (0x150294) is registered through __aeabi_atexit
// (docs/compiler.md, Function-local statics). Every site reads gUiCommonLayouts right after the getter.
class UiCommonLayouts {
  public:
    static UiCommonLayouts& Get() {
        static UiCommonLayouts sInstance;
        return sInstance;
    }
    UiCommonLayouts() {
    }
    ~UiCommonLayouts(); // 0x150294
    UiLayout* GetLayout(s32 index) {
        return gUiCommonLayouts[index];
    }
    void FUN_0012c7dc(); // 0x12C7DC: makes the last layout (48) and hides it
};

// LayoutProject's table of layout names (+0x20), which FindId searches.
typedef struct {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ const char* name;
} LayoutProjectName; // size = 0x8

struct LayoutProjectEntry;

// What LayoutProjectEntry.unk_74 points at: told before and after a loaded entry is freed.
struct LayoutEntryListener {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(struct LayoutProjectEntry* entry);
    virtual void vfunc_10(struct LayoutProjectEntry* entry);
};

// What LayoutProjectEntry.unk_6C points at: slot 2 takes back each of unk_5C.
struct LayoutEntryOwner {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(void* item);
};

// A layout project's entry: one archive (Joker.Main.Startup.gar and the rest).
typedef struct LayoutProjectEntry {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10(); // FUN_0012d118 calls it before it frees the entries

    /* 0x04 */ char unk_04[0x4];
    /* 0x08 */ s16 unk_08; // -1 with nothing loaded
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 state; // 2 once loaded, as FUN_001988e8 reads it
    /* 0x14 */ struct Unk639D78* unk_14;
    /* 0x18 */ struct Unk639D78* unk_18;
    /* 0x1C */ void* unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ void* unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ struct Unk63AB8CEntry* unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ void** unk_5C;
    /* 0x60 */ void* heap;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ LayoutEntryOwner* unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ LayoutEntryListener* unk_74;
    /* 0x78 */ s32 unk_78;
} LayoutProjectEntry; // size = 0x7C

extern "C" {
int FUN_0012cebc(LayoutProjectEntry* entry, s32 arg); // 0x12CEBC: LayoutProject::FUN_001512d4's work
s32 FUN_00161b7c(LayoutProjectEntry* entry);          // 0x161B7C: LayoutProject::FUN_00161b6c's work
void FUN_0013bfd0(LayoutProjectEntry* entry);         // 0x13BFD0: empties it
}

// The layout project rom:/layout/Joker.mfpj (LayoutManager's +4), as far as the C uses it: an entry of 0x7C bytes
// per archive (Joker.Main.Startup.gar and the rest) at +0x1C.
class LayoutProject {
  public:
    u16 FUN_0015a724(const char* name); // the archive's id; the screens keep it
    int FUN_001512d4(u16 id, s32 arg);  // the screens call it while FUN_001988e8 says no; 0 for a bad id
    int FUN_001988e8(u16 id);           // whether id's entry's word at +0x10 is 2
    void FUN_00161b6c(u16 id);
    u16 FindId(const char* name); // 0x169EB8: LAYOUT_ID_NONE for a name the project lacks

    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u16 numEntries;
    /* 0x12 */ u16 numNames;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ u8 unk_18;
    /* 0x1C */ LayoutProjectEntry* entries;
    /* 0x20 */ LayoutProjectName* names;
    /* 0x24 */ struct Unk63ABB0Group* groups; // its slot 1 reads them (include/grezzo/class_0063abb0.h)
    /* 0x28 */ void* unk_28;
    /* 0x2C */ void* heap; // what the four arrays come from
    /* 0x30 */ void* unk_30;
    /* 0x34 */ void* unk_34;
}; // size = 0x38

// A file of a layout archive, as LayoutManager's slot 1 gives it.
struct LayoutFile {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ const char* name;
    /* 0x0C */ u8 data[4];
};

// The builder's +0x18, told before and after a build.
struct Unk63AA60Hook {
    virtual void vfunc_00(struct Unk63AA60* builder, u32 id, u32 flags, s32 arg3);
    virtual void vfunc_04(struct Unk63AA60* builder, u32 id, u32 flags, s32 arg3, struct Unk63AA60Layout* layout);
};

// A layout's data as the builder's +0x8 hands it out.
struct Unk63AA60Data {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ const void* data;
    /* 0xC */ u32 size;
};

// The builder's +0x8, which finds a layout's data.
struct Unk63AA60Source {
    virtual struct Unk63AA60Data* vfunc_00(u32 id);
};

// LayoutManager's +0x3C, which makes its layouts and destroys them: the layout builder whose vtable address point is
// 0x63AA60 (include/grezzo/class_0063aa60.h has what it builds).
struct Unk63AA60 {
    void vfunc_04(s32 arg);               // [1] 0x5C4978: stops the build with 2 unless stopped or arg is set
    void vfunc_08(s32 index, void* data); // [2] 0x5C4740: a Unk63AC50
    void vfunc_1C(s32 index, void* data); // [7] 0x5C48F0: a Unk63AAC8, or stops the build with 1
    void FUN_005c46bc(s32 reason);        // 0x5C46BC: stops the build
    void FUN_0012c88c();                  // 0x12C88C: clears every field but unk_1C and the arena's vtable
    UiLayout* FUN_0013bb04(u32 id, u32 flags);
    void FUN_001daaf8(UiLayout* layout);
    void FUN_00150e5c(UiWidget* widget); // 0x150E5C: destroys the layouts a widget and those below it stand for

    void* Alloc(u32 size) {
        void* mem = NULL;

        if (capacity - used >= size) {
            u32 offset = used;
            used = offset + size;
            mem = base + offset;
        }
        return mem;
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ void* heap;
    /* 0x08 */ Unk63AA60Source* unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ Unk63AA60Hook* unk_18;
    /* 0x1C */ struct Unk63AA4C* unk_1C; // the loader, while a build runs
    /* 0x20 */ Unk63AA60Data* unk_20;
    /* 0x24 */ struct Unk63AA60Layout* layout;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x4]; // an arena's vtable (0x63AA2C); base, capacity and used are its fields
    /* 0x30 */ u8* base;
    /* 0x34 */ u32 capacity;
    /* 0x38 */ u32 used;
    /* 0x3C */ void* buf; // the arena's memory
    /* 0x40 */ u32 totalSize;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 counting;
    /* 0x4B */ u8 stopped;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

struct LayoutFactory;

// One of the factory's classes: the layouts it makes, by name.
struct LayoutClass {
    /* 0x00 */ char name[0x40];
    /* 0x40 */ u32 size;
    /* 0x44 */ void* (LayoutFactory::*create)(void* memory, void* arg);
    /* 0x4C */ u32 flags; // bit 0: name is a part of the layout's name, not all of it
}; // size = 0x50

#define LAYOUT_CLASS_COUNT 51

// The factory at LayoutManager's +0xAC, which LayoutFactory_Init sets up (LayoutFactory.cpp). Its vtable address point
// is 0x63CB60 (header at 0x63CB58). An index is a layout's place among the project's names. Its classes' create
// functions are methods: the table at 0x61DD40 holds them as pointers to members, which slot 1 calls (0x60128C to
// 0x6012B8).
struct LayoutFactory {
    LayoutFactory();                                                          // 0x116404
    virtual u32 vfunc_00(s32 index);                                          // [0] 0x6122A8
    virtual void* vfunc_04(void* memory, u32 capacity, s32 index, void* arg); // [1] 0x601220
    virtual void vfunc_08(UiLayout* layout);                                  // [2] 0x6012BC
    virtual ~LayoutFactory();                                                 // [3] 0x126480

    // 40 of the table's 45 create functions, with the layouts that name them (without Joker.Main.).
    void* FUN_006012d4(void* memory, void* arg); // 0x6012D4: EdgeText
    void* FUN_006012fc(void* memory, void* arg); // 0x6012FC: Joker.Throbber
    void* FUN_00601324(void* memory, void* arg); // 0x601324: Play.HintMovie.HintUpdateIcon
    void* FUN_0060134c(void* memory, void* arg); // 0x60134C: Telop
    void* FUN_006013a4(void* memory, void* arg); // 0x6013A4: Button
    void* FUN_006013bc(void* memory, void* arg); // 0x6013BC: Play.SubMenu.MenuMapDungeon
    void* FUN_006013d4(void* memory, void* arg); // 0x6013D4: Play.Hud
    void* FUN_00601404(void* memory, void* arg); // 0x601404: ItemIcon
    // 0x60141C: FileSelect.FileSelect, Play.SubMenu.Menu{Item,Mask,Photo}Presen
    void* FUN_0060141c(void* memory, void* arg);
    void* FUN_00601434(void* memory, void* arg); // 0x601434: FileSelect.FilePlate
    void* FUN_0060144c(void* memory, void* arg); // 0x60144C: Pictogram
    void* FUN_00601480(void* memory, void* arg); // 0x601480: Joker.LocalizedLayout
    void* FUN_00601498(void* memory, void* arg); // 0x601498: Play.HintMovie.CursorHintMenu
    void* FUN_006014b0(void* memory, void* arg); // 0x6014B0: Play.SubMenu.UpWorldMapHud
    void* FUN_006014c8(void* memory, void* arg); // 0x6014C8: Play.NumAll, NumAll
    void* FUN_006014e0(void* memory, void* arg); // 0x6014E0: Play.SubMenu.QuestPlate
    void* FUN_006014f8(void* memory, void* arg); // 0x6014F8: Play.SubMenu.LapTimeSong
    void* FUN_00601510(void* memory, void* arg); // 0x601510: Play.Ocarina.MenuOcarina
    void* FUN_00601528(void* memory, void* arg); // 0x601528: Play.SubMenu.TextNew
    void* FUN_00601540(void* memory, void* arg); // 0x601540: OcarinaNote
    void* FUN_00601574(void* memory, void* arg); // 0x601574: Play.Perfect.Perfect
    void* FUN_0060158c(void* memory, void* arg); // 0x60158C: Play.SubMenu.MenuSchedule
    void* FUN_006015a4(void* memory, void* arg); // 0x6015A4: Play.SubMenu.UpCollect
    void* FUN_006015bc(void* memory, void* arg); // 0x6015BC: Play.SubMenu.ChrIconButton
    void* FUN_006015ec(void* memory, void* arg); // 0x6015EC: Play.Ocarina.MenuMusicList
    void* FUN_00601604(void* memory, void* arg); // 0x601604: Play.SubMenu.MenuQuestlist
    void* FUN_0060161c(void* memory, void* arg); // 0x60161C: Play.SubMenu.ScrollBar
    void* FUN_00601634(void* memory, void* arg); // 0x601634: Play.SubMenu.UpCommonBG
    void* FUN_0060164c(void* memory, void* arg); // 0x60164C: Play.ChatAlert
    void* FUN_00601664(void* memory, void* arg); // 0x601664: Play.Countdown.countdown
    void* FUN_0060167c(void* memory, void* arg); // 0x60167C: SubMenuTitle
    void* FUN_00601694(void* memory, void* arg); // 0x601694: Play.ItemIconButton, Play.SubMenu.EventIconButton
    void* FUN_006016ac(void* memory, void* arg); // 0x6016AC: Play.HintMovie.MenuHintMovieHint
    void* FUN_006016c4(void* memory, void* arg); // 0x6016C4: Play.SubMenu.ScheCharUp.ScheBaseUp
    void* FUN_006016dc(void* memory, void* arg); // 0x6016DC: Play.BackGround
    void* FUN_0060170c(void* memory, void* arg); // 0x60170C: Play.AActionIcon
    void* FUN_00601724(void* memory, void* arg); // 0x601724: Play.BActionIcon
    void* FUN_0060173c(void* memory, void* arg); // 0x60173C: Play.SubMenu.QuestCategoryPlate
    void* FUN_00601754(void* memory, void* arg); // 0x601754: Play.SubMenu.UpWorldMapBillBoardData
    void* FUN_0060176c(void* memory, void* arg); // 0x60176C: Play.SubMenu.ScheChar{Up.ScheChr,Bottom.ScheChrBottom}

    /* 0x04 */ const LayoutClass* unk_4;
    /* 0x08 */ u32 unk_8;
    /* 0x0C */ s32* unk_C; // each layout's class, a buffer of unk_14, a heap
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void* unk_14;
}; // size = 0x18

// LayoutManager's +0xA4: FUN_001453FC keeps the heap at +4.
struct Unk1453FC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* heap;
};

extern "C" {
// 0x12D0B8: frees the entries in use, and says whether all of them went
s32 FUN_0012d0b8(LayoutProject* project);
void FUN_0012d118(LayoutProject* project);                                       // 0x12D118: frees the arrays
void FUN_001350c8(LayoutFactory* self);                                          // 0x1350C8: frees what it holds
s32 LayoutFactory_Init(LayoutFactory* self, LayoutProject* project, void* heap); // 0x145200
extern const LayoutClass D_0061DD40[LAYOUT_CLASS_COUNT];
void FUN_00135368(Unk1453FC* self); // 0x135368: clears the heap
}

extern "C" UiLayout* FUN_0013bb0c(Unk63AA60* self, u32 id, u32 flags, s32 arg3); // 0x13BB0C

// LayoutManager.cpp's: the layout project and the layouts made from it. Its static is the game's COMDAT static at
// 0x7CDC9C (guard 0x6B0B00, 77 sites), built by 0x1694E0 and registered for destruction (0x169534) through
// __aeabi_atexit (docs/compiler.md, Function-local statics). Its vtable (0x63CB7C) is not emitted by any C file;
// its slot 0 is 0.
class LayoutManager {
  public:
    static LayoutManager& Get() {
        static LayoutManager sInstance;
        return sInstance;
    }
    LayoutManager();                                     // 0x1694E0
    virtual void vfunc_00();                             // [0] 0: --vfe removed it
    virtual LayoutFile* GetFile(s32 index);              // [1] 0x60AEAC: group 0's index-th file
    virtual ~LayoutManager();                            // [2] 0x169534
    UiLayout* Create(u32 id, u32 flags);                 // 0x1694D0 (LayoutManager_Create)
    void Destroy(UiLayout* layout);                      // 0x1694D8
    void FUN_001264c4();                                 // 0x1264C4: frees the project and everything made from it
    bool FUN_001350fc(void* data, u32 size, void* heap); // 0x1350FC: loads the layout project from data

    // What the screens inline: an archive by its name, a layout's id by its name, and the archive's loading. Each keeps
    // the manager in a register of its own at the call.
    u16 LoadArchive(const char* name) {
        return project.FUN_0015a724(name);
    }
    u16 FindId(const char* name) {
        return project.FindId(name);
    }
    int IsLoaded(u16 id) {
        return project.FUN_001988e8(id);
    }
    int Load(u16 id, s32 arg) {
        return project.FUN_001512d4(id, arg);
    }
    void Free(u16 id) {
        project.FUN_00161b6c(id);
    }
    UiLayout* CreateByName(const char* name) {
        return Create(FindId(name), LAYOUT_CREATE_FLAGS);
    }

    /* 0x04 */ LayoutProject project;
    /* 0x3C */ Unk63AA60 unk_3C;
    /* 0x98 */ void* heap;
    /* 0x9C */ char unk_9C[0x4];
    /* 0xA0 */ char unk_A0[0x4];
    /* 0xA4 */ Unk1453FC unk_A4;
    /* 0xAC */ LayoutFactory factory;
    /* 0xC4 */ struct Unk63D224* text; // the messages' pool
    /* 0xC8 */ void* unk_C8;
};
#endif
// The touch screen's map in play: the room's two layers, and its markers (the player's arrow).
extern QuadBatch* gMinimapQuads[2];    // 0x006890EC
extern QuadBatch* gMinimapMarkerQuads; // 0x00728198

#endif
