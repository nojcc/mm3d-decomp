/* armcc 5.04 b82 matched TU. */
/* FUN_005d6260 (0x5D6260): sets the output mode of every voice in the list. Written from the game's code. */
#include "global.h"

struct Unk5D6260 {
    void* voices[2];
    s32 count;
};

extern "C" {

void FUN_005d6260(Unk5D6260* self, s32 mode) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (self->voices[i] != NULL) {
            s32 value = 0;

            switch (mode) {
                case 0:
                    break;
                case 1:
                    value = 1;
                    break;
                case 2:
                    value = 2;
                    break;
            }
            FUN_005c7760(self->voices[i], value);
        }
    }
}
}
