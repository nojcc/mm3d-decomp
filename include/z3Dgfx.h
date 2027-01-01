// The GPU: nngx's command list and the PICA registers the game writes (docs/frame.md).
#ifndef MM3D_Z3DGFX_H
#define MM3D_Z3DGFX_H

#include "types.h"

// nngx's command list (docs/frame.md), OoT3D's layout: a buffer of PICA commands and the
// requests the frame end hands the GSP in order.
typedef struct {
    /* 0x00 */ uint8_t type;   // the GSP GX command it becomes (docs/frame.md "Requests")
    /* 0x01 */ uint8_t unk_01; // FUN_0012947c sets it
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ uint32_t args[6]; // nngx's encoding of its parameters, not the GSP command's
} GxRequest;                     // size = 0x1C

typedef struct {
    /* 0x00 */ uint32_t unk_00;
    /* 0x04 */ uint32_t buffer;
    /* 0x08 */ uint32_t bufferSize;
    /* 0x0C */ uint32_t usedBytes;
    /* 0x10 */ char unk_10[0x8];
    /* 0x18 */ GxRequest* requests;
    /* 0x1C */ uint32_t requestCapacity;
    /* 0x20 */ int32_t requestCount;
    /* 0x24 */ char unk_24[0x4];
    /* 0x28 */ int32_t requestsDone; // the next request to run
    /* 0x2C */ uint32_t state;       // nngxRunCmdlist starts the requests when it is 0x300
    /* 0x30 */ char unk_30[0x8];
    /* 0x38 */ uint32_t unk_38; // FUN_001299ec sets it
    /* 0x3C */ uint8_t unk_3C;  // FUN_0012947c sets it
    /* 0x3D */ uint8_t unk_3D;  // FUN_00129a04 sets it
    /* 0x3E */ char unk_3E[0x6];
} GxCmdlist; // size = 0x44

// A screen's buffer, which FUN_00129390 allocates; its format, size and place are OpenGL's and nngx's numbers.
typedef struct NngxDisplayBuffer {
    /* 0x00 */ u32 name;
    /* 0x04 */ void* data;
    /* 0x08 */ u32 format;
    /* 0x0C */ s32 width;
    /* 0x10 */ s32 height;
    /* 0x14 */ u32 location;
    /* 0x18 */ struct NngxDisplayBuffer* next; // in the same bucket, in the order of the names
} NngxDisplayBuffer;                           // size = 0x1C

// nngx's state: the bound command list, and the screens' width, mode and callbacks.
typedef struct {
    /* 0x000 */ char unk_000[0x8];
    /* 0x008 */ s32 width;
    /* 0x00C */ char unk_00C[0x5];
    /* 0x011 */ u8 unk_011; // FUN_00148a14 waits while it is set
    /* 0x012 */ u8 unk_012; // nngxRunCmdlist sets it
    /* 0x013 */ char unk_013[0x89];
    /* 0x09C */ GxCmdlist* boundCmdlist;   // the list nngxBindCmdlist (0x1369F4) bound, which draws append to
    /* 0x0A0 */ GxCmdlist* runningCmdlist; // the list nngxRunCmdlist started
    /* 0x0A4 */ NngxDisplayBuffer* displayBuffers[32]; // by the name's low five bits
    /* 0x124 */ s32 unk_124;                           // the index FUN_0011b02c stores at
    /* 0x128 */ NngxDisplayBuffer* unk_128[3];
    /* 0x134 */ u32 unk_134[3];
    /* 0x140 */ u32 unk_140[3];
    /* 0x14C */ char unk_14C[0x8];
    /* 0x154 */ s32 unk_154; // how many times unk_15C was due
    /* 0x158 */ s32 unk_158; // how many times unk_160 was due
    /* 0x15C */ void (*unk_15C)(u32 name);
    /* 0x160 */ void (*unk_160)(u32 name);
    /* 0x164 */ u32 mode;
    /* 0x168 */ char unk_168[0x8];
    /* 0x170 */ void (*unk_170)(void); // called when the wait takes longer than unk_178
    /* 0x174 */ char unk_174[0x4];
    /* 0x178 */ s64 unk_178; // system ticks; 0 for no limit
} NngxState;
extern NngxState gNngxState; // 0x007B2700

// The functions nngx allocates and frees with, two variables: a file that only uses them loads the address of each
// (0x12925C, 0x129260), and the one that defines them, src/sdk/nngx_state.cpp, reaches both from one (0x129478).
typedef void* (*NngxAllocFunc)(u32 location, u32 kind, u32 name, u32 size);
typedef void (*NngxFreeFunc)(u32 location, u32 kind, u32 name, void* data);
extern NngxAllocFunc D_006A3DB0; // 0x006A3DB0
extern NngxFreeFunc D_006A3DB4;  // 0x006A3DB4

// A lock its holder can take again, as libctru's RecursiveLock (docs/frame.md "The GSP interrupt lock"): enter
// 0x192BE0, leave 0x192C40.
typedef struct {
    /* 0x00 */ int32_t event;     // a light event: 1 free, -1 held, one lower for each thread waiting
    /* 0x04 */ uint32_t ownerTls; // the holding thread's TLS address
    /* 0x08 */ uint32_t count;    // the holder's nested entries
} OsCriticalSection;              // size = 0xC

// A light event, as libctru's LightEvent: threads wait on it without a kernel object.
typedef struct {
    /* 0x0 */ volatile s32 state; // -2 clear and -1 cleared for one waiter, 0 signalled for one, 1 signalled for all
    /* 0x4 */ s32 lock;           // held while a sticky event changes
} OsLightEvent;                   // size = 0x8

// nngx's GSP interrupt dispatcher's lock, which its interrupt thread holds while it runs a callback.
extern OsCriticalSection gGspInterruptLock; // 0x007C0F50

// PICA registers the game writes itself (gPicaCommandNext): a command is the value, then the
// header, the register in its low 16 bits and the bytes to write above.
#define PICA_COMMAND_ALL_BYTES 0x000F0000
#define PICA_REG_SCISSOR_MODE 0x65 // 3 draws only inside
#define PICA_REG_SCISSOR_FROM 0x66 // x | y << 16, the framebuffer's own axes
#define PICA_REG_SCISSOR_TO 0x67
#define PICA_SCISSOR_INSIDE 3
// The target Graph_DrawTopScreen draws into: its framebuffer x runs up the top screen at two
// rows a line, its y leftwards across it; the pass sets its scissor to the whole target.
#define TOP_SCREEN_TARGET_WIDTH 480
#define TOP_SCREEN_TARGET_HEIGHT 400
// The top screen as the game's projections see it (Play_GetScreenPos); the N64 game's are 320x240.
#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 240

// Where the GPU driver writes its next PICA command (a value, then its header) and the end of the
// list it writes into; the game's own register writes (0x146AB8, the GL state flush at 0x10BAD4) go
// there too (docs/ui.md "Clipping a layout").
extern uint32_t* gPicaCommandNext; // 0x006A3A88
extern uint32_t* gPicaCommandEnd;  // 0x006A3A8C

#endif
