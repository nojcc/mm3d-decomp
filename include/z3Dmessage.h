// Messages: the printer, the window and the manager (docs/message.md).
#ifndef MM3D_Z3DMESSAGE_H
#define MM3D_Z3DMESSAGE_H

#include "types.h"

// The play state's message context (PlayState +0x8020); the N64 game's MessageContext, as far as
// func_80152CAC reads it.
// What the message box is doing (Message_GetState); from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64message.h.
typedef enum TextState {
    /*  0 */ TEXT_STATE_NONE,
    /*  1 */ TEXT_STATE_NEXT,
    /*  2 */ TEXT_STATE_CLOSING,
    /*  3 */ TEXT_STATE_FADING,
    /*  4 */ TEXT_STATE_CHOICE,
    /*  5 */ TEXT_STATE_EVENT,
    /*  6 */ TEXT_STATE_DONE,
    /*  7 */ TEXT_STATE_SONG_DEMO_DONE,
    /*  8 */ TEXT_STATE_8,
    /*  9 */ TEXT_STATE_9,
    /* 10 */ TEXT_STATE_AWAITING_NEXT,
    /* 11 */ TEXT_STATE_11,
    /* 12 */ TEXT_STATE_12,
    /* 13 */ TEXT_STATE_13,
    /* 14 */ TEXT_STATE_INPUT_RUPEES,
    /* 15 */ TEXT_STATE_INPUT_BOMBER_CODE,
    /* 16 */ TEXT_STATE_PAUSE_MENU,
    /* 17 */ TEXT_STATE_INPUT_LOTTERY_CODE,
    /* 18 */ TEXT_STATE_18
} TextState;

typedef struct MessageContext {
    /* 0x000 */ char unk_000[0x220];
    /* 0x220 */ u16 textId;
    /* 0x222 */ char unk_222[0xA];
    /* 0x22C */ s32 msgLength; // mm's msgCtx.msgLength (Message_ContinueTextbox clears it)
    /* 0x230 */ char unk_230[0xE];
    /* 0x23E */ u8 msgMode; // read where mm reads msgCtx.msgMode (EnBomBowlMan's func_809C5738); MSGMODE_NONE
    /* 0x23F */ char unk_23F[0xFD];
    /* 0x33C */ u8 unk_33C;
    /* 0x33D */ char unk_33D[0x2];
    /* 0x33F */ u8 stateTimer;      // mm's msgCtx.stateTimer (EnTrt_TryToGiveRedPotion)
    /* 0x340 */ s16 textDelayTimer; // mm's msgCtx.textDelayTimer (Message_StartTextbox)
    /* 0x342 */ char unk_342[0x2];
    /* 0x344 */ u16 unk_344;        // the song FUN_003b7cdc picks an actor by
    /* 0x346 */ u16 ocarinaMode;    // OCARINA_MODE_*
    /* 0x348 */ u16 ocarinaAction;  // OcarinaSongActionId
    /* 0x34A */ u16 lastPlayedSong; // OCARINA_SONG_*
    /* 0x34C */ char unk_34C[0x10];
    /* 0x35C */ struct Actor* talkActor; // mm's msgCtx.talkActor (Message_StartTextbox)
    /* 0x360 */ u16 unk_360;             // a bit of the room behavior command (FUN_0043aa2c)
    /* 0x362 */ s16 blockSunsSong;       // mm's msgCtx.blockSunsSong
    /* 0x364 */ char unk_364[0x24];
    /* 0x388 */ s32 firstChoicePrice; // a shop item's price (EnGirlA's CanBuy functions)
    /* 0x38C */ char unk_38C[0x8];
    /* 0x394 */ s32 rupeesSelected; // mm's msgCtx.rupeesSelected, the word before rupeesTotal in mm too
    /* 0x398 */ s32 rupeesTotal;    // mm's msgCtx.rupeesTotal: the bank's balance (EnGinkoMan_Stamp)
    /* 0x39C */ char unk_39C[0x10];
    /* 0x3AC */ u16 unk_3AC;
    /* 0x3AE */ u16 unk_3AE;
    /* 0x3B0 */ u8 unk_3B0;
    /* 0x3B1 */ char unk_3B1[0x1B];
    /* 0x3CC */ u8 ocarinaSongEffectActive;        // mm's: set with a song's actor, cleared by Oceff_Wipe's Destroy
    /* 0x3CD */ u8 bombersNotebookEventQueueCount; // read where mm reads it (func_809C5738)
    /* 0x3CE */ u16 bombersNotebookEventQueue[10]; // mm's (a u8 array there)
    /* 0x3E2 */ s16 unk_3E2; // MM3D's: Message_BombersNotebookQueueEvent's third argument, unless -1
    /* 0x3E4 */ char unk_3E4[0x1E];
    /* 0x402 */ u8 unk_402; // OcarinaScreen_Update plays its closing sound while it is set
    /* 0x403 */ char unk_403[0x5];
} MessageContext; // size = 0x408: PlayState's interfaceCtx starts right after it

#define MSGMODE_NONE 0              // MessageContext.msgMode: no message
#define MSGMODE_TEXT_START 1        // mm's: a message is starting (Message_StartTextbox)
#define MSGMODE_TEXT_CONTINUING 5   // mm's: the next message in the same box (Message_ContinueTextbox)
#define MSGMODE_OCARINA_PLAYING 0xD // mm's: the ocarina in free play (MessageWindow.msgMode, docs/ocarina.md)
#define MSGMODE_SONG_DEMONSTRATION_DONE 0x1B
#define MSGMODE_OCARINA_AWAIT_INPUT 0x20
#define MSGMODE_21 0x21
#define MSGMODE_37 0x37
#define MSGMODE_3A 0x3A
#define MSGMODE_3D 0x3D
#define MSGMODE_40 0x40

// MessageContext.ocarinaMode; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64ocarina.h, as far as
// it is used.
#define OCARINA_MODE_NONE 0x00
#define OCARINA_MODE_EVENT 0x03
#define OCARINA_MODE_END 0x04
#define OCARINA_MODE_PLAYED_SUNS 0x0A
#define OCARINA_MODE_WARP_TO_GREAT_BAY_COAST 0x1C
#define OCARINA_MODE_WARP_TO_ENTRANCE 0x26

// The songs' names alone, in docs/message.md's order (not the list's: the Lullaby's intro is tenth).
#define MESSAGE_SONG_NAMES 0x4E39
// A message's text is compiled into elements; the printer shows them over time (docs/message.md).
// An element calls the method of its control code on the printer.
// The unk_ methods are the ones the elements at vtables 0x63CF98 to 0x63D7E0 call (include/grezzo/message_elements.h);
// the printer's own are at vtable 0x63D1A0 (src/game/grezzo/class_0063d1a0.cpp).
struct MessagePrinter;
typedef struct MessagePrinterVtbl {
    /* 0x00 */ void (*character)(struct MessagePrinter* printer, const void* text); // an UnkEncodedString
    /* 0x04 */ void (*unk_04)(struct MessagePrinter* printer);
    /* 0x08 */ void (*unk_08)(struct MessagePrinter* printer);
    /* 0x0C */ void (*unk_0C)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x10 */ void (*unk_10)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x14 */ void (*instantOn)(struct MessagePrinter* printer);                         // code 0x27
    /* 0x18 */ void (*instantOff)(struct MessagePrinter* printer);                        // code 0x28
    /* 0x1C */ void (*delay)(struct MessagePrinter* printer, int32_t frames, int8_t arg); // code 0x29
    /* 0x20 */ void (*unk_20)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x24 */ void (*unk_24)(struct MessagePrinter* printer, int32_t arg);
    /* 0x28 */ void (*unk_28)(struct MessagePrinter* printer);
    /* 0x2C */ void (*unk_2C)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x30 */ void (*unk_30)(struct MessagePrinter* printer);
    /* 0x34 */ void (*unk_34)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x38 */ void (*unk_38)(struct MessagePrinter* printer);
    /* 0x3C */ void (*unk_3C)(struct MessagePrinter* printer, int8_t arg);
    /* 0x40 */ void (*unk_40)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x44 */ void (*unk_44)(struct MessagePrinter* printer);
    /* 0x48 */ void (*unk_48)(struct MessagePrinter* printer);
    /* 0x4C */ void (*unk_4C)(struct MessagePrinter* printer);
    /* 0x50 */ void (*unk_50)(struct MessagePrinter* printer);
    /* 0x54 */ void (*unk_54)(struct MessagePrinter* printer);
    /* 0x58 */ void (*unk_58)(struct MessagePrinter* printer);
    /* 0x5C */ void (*unk_5C)(struct MessagePrinter* printer);
    /* 0x60 */ void (*unk_60)(struct MessagePrinter* printer, uint32_t arg);
    /* 0x64 */ void (*unk_64)(struct MessagePrinter* printer, const void* arg);
    /* 0x68 */ void (*unk_68)(struct MessagePrinter* printer);
    /* 0x6C */ void (*unk_6C)(struct MessagePrinter* printer);
    /* 0x70 */ void (*unk_70)(struct MessagePrinter* printer);
    /* 0x74 */ void* dtor;
} MessagePrinterVtbl; // size = 0x78

// The printer's listener (MessagePrinter +0x08), told of some codes.
struct MessageListener;
typedef struct MessageListenerVtbl {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void (*unk_04)(struct MessageListener* listener, uint32_t arg);
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ void (*unk_0C)(struct MessageListener* listener, uint32_t arg);
    /* 0x10 */ void (*unk_10)(struct MessageListener* listener, uint32_t arg);
} MessageListenerVtbl;

typedef struct MessageListener {
    /* 0x00 */ MessageListenerVtbl* vtable;
} MessageListener;

// The message window's printer (MessageWindow + 0x368).
typedef struct MessagePrinter {
    /* 0x00 */ MessagePrinterVtbl* vtable;
    /* 0x04 */ void* input; // asks the pad; null stops the update
    /* 0x08 */ MessageListener* listener;
    /* 0x0C */ void* elements;     // the MessageSet being printed
    /* 0x10 */ float speed;        // by language: 1 Japanese, 3 the others
    /* 0x14 */ int32_t speedIndex; // code 0x2D; 3 at the start
    /* 0x18 */ float printed;      // characters due, in thirtieths
    /* 0x1C */ int32_t element;    // the next element
    /* 0x20 */ int32_t character;  // the next character in it
    /* 0x24 */ int32_t shown;      // characters printed
    /* 0x28 */ int32_t unk_28;
    /* 0x2C */ int32_t lines; // counted by unk_0C
    /* 0x30 */ int32_t unk_30;
    /* 0x34 */ int32_t unk_34; // set by unk_64
    /* 0x38 */ int32_t unk_38; // set by unk_64
    /* 0x3C */ uint32_t unk_3C;
    /* 0x40 */ int32_t unk_40;
    /* 0x44 */ int32_t unk_44;
    /* 0x48 */ uint8_t unk_48;
    /* 0x49 */ char unk_49[0x3];
    /* 0x4C */ float delay;   // seconds left of a code 0x29
    /* 0x50 */ uint8_t state; // MESSAGE_PRINTER_*
    /* 0x51 */ uint8_t unk_51;
    /* 0x52 */ uint8_t instant; // the rest of the box prints in this update
    /* 0x53 */ uint8_t choice;  // code 0x2F
    /* 0x54 */ uint8_t unk_54;
    /* 0x55 */ uint8_t unk_55;
    /* 0x56 */ uint8_t unk_56;
    /* 0x57 */ uint8_t unk_57;
    /* 0x58 */ uint8_t unk_58;
    /* 0x59 */ char unk_59[0x3];
} MessagePrinter; // size = 0x5C

#define MESSAGE_PRINTER_IDLE 0
#define MESSAGE_PRINTER_PRINTING 1
#define MESSAGE_PRINTER_WAIT_KEY 2 // code 0x31: A for the next box
#define MESSAGE_PRINTER_DELAY 3
#define MESSAGE_PRINTER_END_WAIT 4 // code 0x2B: the message's last box
#define MESSAGE_PRINTER_CHOICE 5
#define MESSAGE_PRINTER_DONE 12

// The message window (gMessageObject): its printer.
#define MESSAGE_WINDOW_PRINTER 0x368
// MessageMgr_Get's manager (docs/message.md): its language, its window (gMessageObject), the
// window's message set, which UiWidget_SetMessage parses every message into, and its message id.
#define MESSAGE_MGR_LANGUAGE 0x28
#define MESSAGE_MGR_WINDOW 0x2C
#define MESSAGE_MGR_SET 0x38
#define MESSAGE_MGR_TEXT_ID 0x70
// The window's message, which MessageWindow_SetText takes.
#define MESSAGE_WINDOW_TEXT_ID 0x3F4

// MessageMgr_DrawWindow's call of LayoutDrawManager_Draw queueing the window, a layout whose root
// is the box's middle (200, 195 in play), on queue 3.
#define MESSAGE_MGR_DRAW_WINDOW_CALL 0x60

#ifdef __cplusplus
extern "C" {
#endif
extern float D_0061FA8C[];                                                 // how fast the printer goes, by speedIndex
void MessagePrinter_Start(struct MessagePrinter* printer);                 // 0x1D862C
void MessagePrinter_Update(struct MessagePrinter* printer, float seconds); // 0x1D8388
void FUN_001d81f8(struct MessagePrinter* printer, int32_t count);          // 0x1D81F8: shows more characters
void FUN_001d81b0(struct MessagePrinter* printer, void* input, void* listener, void* elements, bool flag); // 0x1D81B0
#ifdef __cplusplus
}
#endif

extern void* gMessageObject; // 0x006B372C

// The face reaction tables Text_GetFaceReaction reads; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// include/z64message.h.
typedef enum FaceReactionSet {
    /* 0x11 */ FACE_REACTION_SET_JIM = 0x11,
    /* 0x12 */ FACE_REACTION_SET_BOMBERS,
    /* 0x15 */ FACE_REACTION_SET_BOMBERS_HIDEOUT_GUARD = 0x15,
    /* 0x2D */ FACE_REACTION_SET_TREASURE_CHEST_SHOP_GAL = 0x2D,
    /* 0x2F */ FACE_REACTION_SET_CURIOSITY_SHOP_MAN = 0x2F,
    /* 0x30 */ FACE_REACTION_SET_TOWN_SHOOTING_GALLERY_MAN,
    /* 0x31 */ FACE_REACTION_SET_SWAMP_SHOOTING_GALLERY_MAN,
    /* 0x36 */ FACE_REACTION_SET_PART_TIMER = 0x36
} FaceReactionSet;

// The message window (gMessageObject) and MessageMgr_Get's manager, as far as the C reads them.
typedef struct MessageWindow {
    /* 0x000 */ char unk_000[0x3B8];
    /* 0x3B8 */ u8 unk_3B8; // the kind of the number to enter: 7 and 8 rupees, 9 the bombers' code, 10 the lottery's
    /* 0x3B9 */ char unk_3B9[0x23];
    /* 0x3DC */ s32
        msgLength; // read where mm reads msgCtx.msgLength (func_8096B174): the window's state, 0 when closed
    /* 0x3E0 */ char unk_3E0[0x14];
    /* 0x3F4 */ s32 textId;     // MessageWindow_SetText's id (it stores a word): mm's msgCtx.currentTextId
    /* 0x3F8 */ s32 nextTextId; // the message that follows, or -1 (FUN_001c4e2c), as mm's msgCtx.nextTextId
    /* 0x3FC */ char unk_3FC[0x8];
    /* 0x404 */ s32 unk_404; // the page shown (FUN_001c4e2c)
    /* 0x408 */ s32 unk_408; // the count of pages
    /* 0x40C */ char unk_40C[0x1C];
    /* 0x428 */ s32 unk_428;     // FUN_006069f4 sets it to 255
    /* 0x42C */ s32 msgMode;     // FUN_001ccdc4 stores it unless it is MSGMODE_TEXT_CLOSING
    /* 0x430 */ s32 choiceIndex; // mm's msgCtx.choiceIndex; MessageWindow_SetText stores a word
    /* 0x434 */ char unk_434[0x7];
    /* 0x43B */ u8 unk_43B; // Message_CloseTextbox plays its sound only when it is set
    /* 0x43C */ char unk_43C[0x4];
    /* 0x440 */ s32 stateTimer;         // read where mm reads msgCtx.stateTimer (FUN_001c4e2c)
    /* 0x444 */ struct PlayState* play; // read by the manager's message variables (class_0063d48c.cpp)
} MessageWindow;

// A file FUN_001457ac loads: the request while it is loading, then what it read.
struct Unk1457AC {
    /* 0x0 */ struct Unk63A094* request;
    /* 0x4 */ void* data;
    /* 0x8 */ u32 size;
}; // size = 0xC

// Its vtable (0x63D48C) gives the values of the messages' variables (src/game/grezzo/class_0063d48c.cpp).
typedef struct MessageMgr {
    /* 0x000 */ char unk_000[0x4];
    /* 0x004 */ struct Unk1457AC unk_04; // the message file
    /* 0x010 */ struct Unk1457AC unk_10; // two more files, loaded the same way
    /* 0x01C */ struct Unk1457AC unk_1C;
    /* 0x028 */ s32 language; // FUN_0017ea60 picks a message's entry by it
    /* 0x02C */ MessageWindow* window;
    /* 0x030 */ struct UiLayout* layout; // "Joker.Main.Telop"; Play_UiUpdated runs UiLayout_Calc on it
    /* 0x034 */ char unk_034[0x4];
    /* 0x038 */ char
        messageSet[0x4C]; // an Unk63D224 (include/grezzo/class_0063d224.h), which UiWidget_SetMessage fills
    /* 0x084 */ char unk_084[0x2C];
    /* 0x0B0 */ void* heap; // the files' buffers come from it
    /* 0x0B4 */ char unk_0B4[0x4];
    /* 0x0B8 */ uint32_t unk_0B8[16];  // a ring, read by FUN_006130ec
    /* 0x0F8 */ char unk_0F8[4][0x40]; // a ring of buffers, handed out by FUN_00612f94
    /* 0x1F8 */ int32_t unk_1F8;       // FUN_001d86a4 sets it and unk_1FC
    /* 0x1FC */ int32_t unk_1FC;       // unk_0B8's next
    /* 0x200 */ int32_t unk_200;       // FUN_001d8698 sets it and unk_204
    /* 0x204 */ int32_t unk_204;       // unk_0F8's next
    /* 0x208 */ uint32_t unk_208;
} MessageMgr;

#ifdef __cplusplus
extern "C" {
#endif

MessageMgr* MessageMgr_Get(void);    // 0x1C4FC8
void FUN_00116528(MessageMgr* self); // 0x116528: not read yet; FUN_00116258 calls it when a game state ends
void FUN_001d8698(MessageMgr* self, int32_t value); // 0x1D8698: sets unk_200 and unk_204
void FUN_001d86a4(MessageMgr* self, int32_t value); // 0x1D86A4: sets unk_1F8 and unk_1FC
// Sets the window's mode (mm's msgCtx.msgMode); MSGMODE_TEXT_CLOSING (0x43) closes it instead. 5 callers.
void FUN_001ccdc4(MessageWindow* window, struct MessageContext* msgCtx, s32 msgMode); // 0x1CCDC4
#define MSGMODE_TEXT_CLOSING 0x43
// Closes the window; where mm sets msgCtx.msgMode to MSGMODE_TEXT_CLOSING and msgCtx.stateTimer to 4. 110 callers.
void FUN_001d17fc(MessageWindow* window, s32 arg1); // 0x1D17FC
// 0x1457AC: reads the file at path into a buffer of its own; at once unless async.
void FUN_001457ac(MessageMgr* self, struct Unk1457AC* file, const wchar_t* path, bool useAllocator, bool flag,
                  bool async);
bool FUN_00606a58(MessageWindow* window); // 0x606A58: bytes of D_0061F8D4's entry for its mode
bool FUN_00606a7c(MessageWindow* window); // 0x606A7C
s32 FUN_006065d8(MessageWindow* window);  // 0x6065D8
// Message_GetState's body, which Message_GetState calls with MessageMgr_Get()->window: a TEXT_STATE_*.
u8 FUN_001c4e2c(MessageWindow* window, struct MessageContext* msgCtx); // 0x1C4E2C

// mm's play->msgCtx.currentTextId: the window's message id, read as the u16 mm keeps. The game's own
// getter: 245 of the 268 word loads of window->textId after MessageMgr_Get, in 115 functions, narrow it
// to 16 bits (UXTH or LSL #16) before use (tools/probes/message_reads.py).
static inline u16 Message_GetCurrentTextId(void) {
    return MessageMgr_Get()->window->textId;
}

// mm's play->msgCtx.choiceIndex: the window's chosen answer, read as the u8 mm keeps. The game's own
// getter: 132 reads of window->choiceIndex after MessageMgr_Get, in 83 functions, are LDRB, against one
// LDR (tools/probes/message_reads.py).
static inline u8 Message_GetChoiceIndex(void) {
    return MessageMgr_Get()->window->choiceIndex;
}

// mm's Message_OpenText, which MM3D passes the id by address: it may change the id it opens (0x1CEC6C).
void FUN_001cec6c(struct PlayState* play, u16* textId);
void FUN_001ccddc(MessageWindow* window, u16 textId, s32 arg2); // 0x1CCDDC: starts the window on the message
u16 Text_GetFaceReaction(struct PlayState* play, FaceReactionSet reactionSet); // 0x376250

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
extern const char* D_006566F0[];                     // 0x006566F0: the languages' folder names
const char* FUN_001464bc(struct MessageMgr* msgMgr); // 0x1464BC
}
#endif

#endif
