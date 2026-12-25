/* armcc 5.04 b82 matched TU. */
/* FUN_001669f0 (0x1669F0): calls FUN_00156158 on itself, FUN_00164f98 on its first word with 3, and FUN_00166a14 on
 * itself. Written from the game's code. */
#include "global.h"
#include "sdk/frame_list.h"

extern "C" {

void FUN_00164f98(void* a, s32 b); // 0x164F98

void FUN_001669f0(Unk1669F0* self) {
    FUN_00156158(self);
    FUN_00164f98(self->unk_0, 3);
    FUN_00166a14(self);
}
}
