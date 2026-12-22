/* armcc 5.04 b82 matched TU. */
/* FUN_0017bf24 (0x17BF24): stores its argument in its first word, calls FUN_0015500c on it when FUN_0017c72c says
 * so, and stores itself at +0xC of it. FUN_005d0fc0 (0x5D0FC0): stores its argument in its first word, calls
 * FUN_005d41d0 on it when FUN_005d41dc says so, and stores itself at +8 of it. Written from the game's code. */
#include "global.h"

typedef struct Unk17BF24Target {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ void* owner;
} Unk17BF24Target;

typedef struct Unk17BF24 {
    /* 0x0 */ Unk17BF24Target* target;
} Unk17BF24;

typedef struct Unk5D0FC0Target {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ void* owner;
} Unk5D0FC0Target;

typedef struct Unk5D0FC0 {
    /* 0x0 */ Unk5D0FC0Target* target;
} Unk5D0FC0;

extern "C" {

u32 FUN_0017c72c(char* self);               // 0x17C72C
void FUN_0015500c(Unk17BF24Target* target); // 0x15500C

void FUN_0017bf24(Unk17BF24* self, Unk17BF24Target* target) {
    self->target = target;
    if (FUN_0017c72c((char*)target)) {
        FUN_0015500c(self->target);
    }
    self->target->owner = self;
}

u32 FUN_005d41dc(char* self);               // 0x5D41DC
void FUN_005d41d0(Unk5D0FC0Target* target); // 0x5D41D0

void FUN_005d0fc0(Unk5D0FC0* self, Unk5D0FC0Target* target) {
    self->target = target;
    if (FUN_005d41dc((char*)target)) {
        FUN_005d41d0(self->target);
    }
    self->target->owner = self;
}
}
