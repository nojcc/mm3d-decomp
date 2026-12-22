/* armcc 5.04 b82 matched TU. */
/* FUN_00179910 (0x179910): calls FUN_00179930 with FUN_00175a88's object, 6, the word at +0x828 and 2. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk179910 {
    /* 0x0 */ char unk_0[0x828];
    /* 0x828 */ u32 unk_828;
} Unk179910;

extern "C" {

void FUN_00179930(void* obj, s32 arg1, u32 arg2, s32 arg3); // 0x179930

void FUN_00179910(Unk179910* self) {
    FUN_00179930(FUN_00175a88(), 6, self->unk_828, 2);
}
}
