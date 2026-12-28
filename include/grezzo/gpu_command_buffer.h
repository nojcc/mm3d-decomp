// A GPU command buffer that Grezzo's draw code writes PICA200 register commands into: FUN_00132c2c (0x132C2C) sets it
// up, FUN_00141a34 (0x141A34) appends to it and stores the write pointer back, and the pointer has a getter and a
// setter.
#ifndef MM3D_GREZZO_GPU_COMMAND_BUFFER_H
#define MM3D_GREZZO_GPU_COMMAND_BUFFER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GpuCommandBuffer {
    /* 0x0 */ u32 size;   // 0x10000 from both callers of FUN_00132c2c
    /* 0x4 */ u32* start; // where the first command word went
    /* 0x8 */ u32* cur;   // where the next one goes
} GpuCommandBuffer;

// What the draw code writes its registers through: the object at D_006A3A48+0x8 (FUN_00140640 returns it), as far as
// matched code reads it.
typedef struct Unk140E10 {
    /* 0x00 */ GpuCommandBuffer* cur; // the buffer in use: its own, or the one FUN_00141b24 was given
    /* 0x04 */ u32 unk_04;            // FUN_00156f98 adds the indices' offset to it
    /* 0x08 */ GpuCommandBuffer buf;  // its own
    /* 0x14 */ char unk_14[0x44];
    /* 0x58 */ MtxF mtx; // slots 17 of Unk63BCE4 and 20 of Unk63BBB4 hand copies of it on
    /* 0x88 */ char unk_88[0x44];
    /* 0xCC */ f32 unk_CC; // FUN_005e63a4's
    /* 0xD0 */ s8 unk_D0;  // FUN_005e63a4's
    /* 0xD1 */ char unk_D1[0x5];
    /* 0xD6 */ u16 unk_D6;
    /* 0xD8 */ char unk_D8[0x2];
    /* 0xDA */ u8 depthTest;  // FUN_005ecb30's
    /* 0xDB */ u8 depthWrite; // FUN_005ecb30's
    /* 0xDC */ s32 unk_DC[4]; // the id of the table each unit has (FUN_005e68ec)
    /* 0xEC */ s32 unk_EC;    // FUN_005e6948 keeps the info's unk_66C here
} Unk140E10;

// Writes count float vectors (x, y, z, w each) to the vertex shader's float uniforms from index on, as the
// commands for registers 0x2C0 and 0x2C1 (w first); data is the vectors' words.
void FUN_00141a34(GpuCommandBuffer* buf, u32 index, s32 count, const u32* data); // 0x141A34

void FUN_00132c2c(GpuCommandBuffer* buf, u32* start, u32 size); // 0x132C2C: starts the buffer over at start
u32 FUN_00146354(GpuCommandBuffer* buf);                        // 0x146354: the bytes written since start
u32* GpuCommandBuffer_GetCur(GpuCommandBuffer* buf);            // no copy in the game (symbols/removed.csv)
void FUN_00167498(GpuCommandBuffer* buf, u32* cur);             // 0x167498: sets cur

void FUN_00141b28(Unk140E10* self, GpuCommandBuffer* buf); // 0x141B28: sets the buffer in use
void FUN_00141b24(Unk140E10* self, GpuCommandBuffer* buf); // 0x141B24: calls it
void FUN_00140e54(Unk140E10* self);                        // 0x140E54: goes back to its own buffer
void FUN_00140d84(Unk140E10* self);                        // 0x140D84: writes the end of a list

// Load vectors into the vertex shader's float uniforms, through the buffer in use.
void FUN_001259b8(Unk140E10* self, const u32* data, s32 count); // 0x1259B8: from index 20, 30 vectors at a time
void FUN_001259b4(Unk140E10* self, const u32* data, s32 count); // 0x1259B4: calls it
void FUN_00167914(Unk140E10* self, s32 index, const f32* mtx);  // 0x167914: matrix index's rows (4 for 0, 3 for others)
void FUN_00167910(Unk140E10* self, s32 index, const f32* mtx);  // 0x167910: calls it

void FUN_00167880(Unk140E10* self, s32 index, const Color_RGBAf* color); // 0x167880: a color as four bytes
void FUN_0016787c(Unk140E10* self, s32 index, const Color_RGBAf* color); // 0x16787C: calls it

struct Unk1565DC;
void FUN_0016756c(Unk140E10* self, bool arg1);                           // 0x16756C: one of the next two
void FUN_00167580(Unk140E10* self);                                      // 0x167580: register 0xE0's low byte to 0
void FUN_00167a54(Unk140E10* self);                                      // 0x167A54: to 5
void FUN_001677d0(Unk140E10* self, s32 arg1, s32 arg2, s32 arg3);        // 0x1677D0: calls the next one
void FUN_001677d4(Unk140E10* self, s32 arg1, s32 arg2, s32 arg3);        // 0x1677D4: each texture unit's kind
void FUN_005ecb30(Unk140E10* self, bool test, s32 func, bool write);     // 0x5ECB30: the depth test
void FUN_005ecb6c(Unk140E10* self, s32 func);                            // 0x5ECB6C: with the test off
void FUN_005ecab0(Unk140E10* self, s32 func, s32 write, s32 arg3);       // 0x5ECAB0: with it on
void FUN_005e63a4(Unk140E10* self, f32 arg1, s8 arg2);                   // 0x5E63A4
void FUN_005ece98(Unk140E10* self, const Color_RGBAf* color, s32 zFlip); // 0x5ECE98: the fog mode and color
s32 FUN_0016722c(s32 unit, u16 kind);                                    // 0x16722C
s32 FUN_00167a84(s32 type);                                              // 0x167A84
void FUN_001675b0(Unk140E10* self, s32 unit, void* arg2);                // 0x1675B0: writes texture unit registers
void FUN_001565dc(Unk140E10* self, s32 unit, struct Unk1565DC* arg2);    // 0x1565DC: the same for what arg2 has at +8
void FUN_001565ac(Unk140E10* self, s32 mode, s32 count, s32 type, u32 offset); // 0x1565AC: calls the next one
void FUN_00156f98(Unk140E10* self, s32 mode, s32 count, s32 type, u32 offset); // 0x156F98: draws by indices
s32 FUN_00167aa4(s32 id);                                                      // 0x167AA4: the primitive a mode draws

#ifdef __cplusplus
}

// A table of commands with an id; the models keep arrays of them. GetState is one instruction (bx lr), so armlink's
// --inline put a NOP at each call (symbols/removed.csv).
struct Unk109108 {
    Unk109108(); // 0x109108
    const Unk109108* GetState() const;

    void Clear() {
        for (s32 i = 0; i < 512; i++) {
            values[i] = 0.0f;
        }
    }

    /* 0x000 */ u32 commands[0x102];
    /* 0x408 */ s32 id;
    /* 0x40C */ s32 unk_40C;
    /* 0x410 */ f32 values[512];
}; // size = 0xC10

extern "C" {
u8 FUN_00157ba8(s32 kind);                                             // 0x157BA8: a kind's first unit
void FUN_001572d4(Unk140E10* self, u8 unit, const Unk109108* table);   // 0x1572D4: copies the commands to the buffer
void FUN_001572a0(Unk140E10* self, s32 kind, const Unk109108* table);  // 0x1572A0
void FUN_005e68ec(Unk140E10* self, s32 index, const Unk109108* table); // 0x5E68EC: only if the unit has another table
}
#endif

#endif
