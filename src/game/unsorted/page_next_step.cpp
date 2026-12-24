/* armcc 5.04 b82 matched TU. */
/* FUN_00614f9c (0x614F9C): the page's next step, by its state. Written from the game's code. */
#include "global.h"

struct Unk614F9CSelection {
    char x[60];
    s32 cur;
};
struct Unk614F9CBase {
    char x[368];
};
struct Unk614F9CHandler {
    u32 unk_00;
};
struct Unk614F9C : Unk614F9CBase, Unk614F9CHandler {
    char y[500];
    Unk614F9CSelection c;
    char z[16];
    u8 state;
    char w[2];
    u8 on;
};

extern "C" {

static inline s32 Cur(Unk614F9C* s) {
    Unk614F9CSelection* c = &s->c;
    return s->on != 0 ? c->cur : -1;
}

s32 FUN_00614f9c(Unk614F9CHandler& handler) {
    Unk614F9C* self = &static_cast<Unk614F9C&>(handler);

    switch (self->state) {
        case 5:
            return FUN_006042b8(self, Cur(self) - 1);
        case 6:
            return 0;
        case 7:
            return FUN_00607284(self, 1);
        case 8:
            return FUN_00607284(self, 0);
        case 9:
            return FUN_0060476c(self);
        case 10:
            return FUN_0060410c(self);
    }
    return 1;
}
}
