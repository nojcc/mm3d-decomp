/* armcc 5.04 b82 matched TU. */
/* FUN_001669f0 (0x1669F0): calls FUN_00156158 on itself, FUN_00164f98 on its first word with 3, and FUN_00166a14 on
 * itself. Written from the game's code. */
#include "global.h"

extern "C" {

typedef struct Unk1669F0 {
    /* 0x0 */ void* unk_0;
} Unk1669F0;
void FUN_00156158(Unk1669F0* self); // 0x156158
void FUN_00164f98(void* a, s32 b);  // 0x164F98
void FUN_00166a14(Unk1669F0* self); // 0x166A14

void FUN_001669f0(Unk1669F0* self) {
    FUN_00156158(self);
    FUN_00164f98(self->unk_0, 3);
    FUN_00166a14(self);
}
}
