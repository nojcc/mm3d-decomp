/* armcc 5.04 b82 matched TU. */
/* FUN_005b40dc (0x5B40DC): sets up the panes of its page. Written from the game's code. */
#include "global.h"

class Unk5B40DCPane {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32 on);
};
struct Unk5B40DCPage {
    u8 count;
    char p[17];
};
struct Unk5B40DC {
    char p[0x6C];
    Unk5B40DCPage* pages;
    char p1[3];
    u8 open;
    char p2[0x255 - 0x74];
    s8 page;
    char p3[5];
    u8 unk_25B;
    char p4[0x278 - 0x25C];
    Unk5B40DCPane* panes[1];
    char p5[0x364 - 0x27C];
    u8 bits;
};

extern "C" {

void FUN_005b40dc(Unk5B40DC* self) {
    u8 i;

    if (self->open) {
        Unk5B40DCPage* page = &self->pages[self->page];

        for (i = 0; i < page->count; i++) {
            self->panes[i]->v10(0);
            FUN_006030a0((Unk61232C*)self->panes[i], (self->bits & (1 << i)) ? 1 : 0);
        }
        self->unk_25B = 1;
    }
}
}
