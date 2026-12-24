/* armcc 5.04 b82 matched TU. */
/* FUN_005da91c (0x5DA91C): stops the stream's sound, and tells who asked. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063b5fc.h"

struct Unk5DA91C;
typedef void (*Unk5DA91CFunc)(Unk5DA91C*, s32, void*);
typedef struct Unk5DA91C {
    /* 0x000 */ char unk_000[0x134];
    /* 0x134 */ u8 a;
    /* 0x135 */ u8 b;
    /* 0x136 */ u8 c;
    /* 0x137 */ char unk_137[0x69];
    /* 0x1A0 */ Unk5DA91CFunc cb;
    /* 0x1A4 */ void* arg;
    /* 0x1A8 */ void* voice;
} Unk5DA91C;

extern "C" {

void FUN_005da91c(Unk5DA91C* self) {
    if (self->voice != NULL) {
        FUN_001d0d28(self->voice);
        FUN_001d0cc0(self->voice);
        self->voice = NULL;
        self->a = 0;
        self->b = 0;
        if (self->cb != NULL) {
            self->cb(self, 0, self->arg);
        }
        if (self->c != 0) {
            self->c = 0;
            FUN_001c25fc(FUN_0017d650(), self);
        }
    }
}
}
