/* armcc 5.04 b82 matched TU. */
/* FUN_001cd398 (0x1CD398): returns bit 0x1000 of what FUN_001c66fc returns for +0x39C. FUN_001cd3ac (0x1CD3AC):
 * returns bit 0x4000 of what FUN_001c66fc returns for +0x39C. FUN_001cd3c0 (0x1CD3C0): returns bit 0x40000000 of
 * what FUN_001c66fc returns for +0x39C. Written from the game's code. */
#include "global.h"

typedef struct Unk1CD398 {
    /* 0x0 */ char unk_0[0x39C];
    /* 0x39C */ u32 unk_39C;
} Unk1CD398;

extern "C" {

u32 FUN_001c66fc(u32* p); // 0x1C66FC

u32 FUN_001cd398(Unk1CD398* self) {
    return FUN_001c66fc(&self->unk_39C) & 0x1000;
}

u32 FUN_001c66fc(u32* p); // 0x1C66FC

u32 FUN_001cd3ac(Unk1CD398* self) {
    return FUN_001c66fc(&self->unk_39C) & 0x4000;
}

u32 FUN_001c66fc(u32* p); // 0x1C66FC

u32 FUN_001cd3c0(Unk1CD398* self) {
    return FUN_001c66fc(&self->unk_39C) & 0x40000000;
}
}
