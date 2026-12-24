/* armcc 5.04 b82 matched TU. */
/* FUN_00198708 (0x198708): frees everything the title made. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063badc.h"

struct Unk198708Item {
    virtual ~Unk198708Item();
};
typedef struct Unk198708 {
    /* 0x00 */ Unk198708Item* a;
    /* 0x04 */ Unk198708Item* b;
    /* 0x08 */ Unk63BADC* c;
} Unk198708;

typedef struct Unk198708Regs {
    /* 0x000 */ char unk_000[0x186];
    /* 0x186 */ u16 v;
} Unk198708Regs;

extern "C" {

void FUN_00198708(void* arg) {
    Unk198708* self = (Unk198708*)arg;

    delete self->a;
    self->a = NULL;
    delete self->b;
    self->b = NULL;
    delete[] self->c;
    self->c = NULL;
    ((Unk198708Regs*)gRegEditor)->v = 0;
    FUN_00191824((struct Unk191824*)FUN_00161234());
}
}
