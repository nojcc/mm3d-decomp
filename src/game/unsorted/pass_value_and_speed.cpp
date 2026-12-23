/* armcc 5.04 b82 matched TU. */
/* FUN_0017d7f0 (0x17D7F0): passes a value and a speed to each of its objects. Written from the game's code. */
#include "global.h"

class Unk17D7F0Item {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void* arg, f32 speed);
};
struct Unk17D7F0 {
    char p[6];
    u16 count;
    u16 unk_08;
    char p2[6];
    Unk17D7F0Item** items;
};

extern "C" {

void FUN_0017d7f0(Unk17D7F0* self, void* arg1, f32 speed) {
    u32 i;

    self->unk_08 = 0;
    for (i = 0; i < self->count; i++) {
        Unk17D7F0Item* item = self->items[i];

        if (item != NULL) {
            item->v2(arg1, speed);
        }
    }
}
}
