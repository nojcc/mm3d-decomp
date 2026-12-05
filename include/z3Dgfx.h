// The GPU: nngx's command list and the PICA registers the game writes (docs/frame.md).
#ifndef MM3D_Z3DGFX_H
#define MM3D_Z3DGFX_H

#include "types.h"

// nn::gx's command list (docs/frame.md), OoT3D's layout: a buffer of PICA commands and the
// requests the frame end hands the GSP in order.
typedef struct {
    /* 0x00 */ uint32_t type;    // the GSP GX command it becomes (docs/frame.md "Requests"), in the low byte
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
    /* 0x20 */ uint32_t requestCount;
    /* 0x24 */ char unk_24[0x20];
} GxCmdlist; // size = 0x44

typedef struct {
    /* 0x00 */ char unk_00[0x9C];
    /* 0x9C */ GxCmdlist* boundCmdlist; // the list nngxBindCmdlist (0x1369F4) bound, which draws append to
} NngxState;
extern NngxState gNngxState; // 0x007B2700

// nn::os::CriticalSection (docs/frame.md "The GSP interrupt lock"): enter 0x192BE0, leave 0x192C40.
typedef struct {
    /* 0x00 */ int32_t event;     // a light event: 1 free, -1 held, one lower for each thread waiting
    /* 0x04 */ uint32_t ownerTls; // the holding thread's TLS address
    /* 0x08 */ uint32_t count;    // the holder's nested entries
} OsCriticalSection;              // size = 0xC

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
