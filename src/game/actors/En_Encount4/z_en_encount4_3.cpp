/* armcc 5.04 b82 matched TU. */
/* func_809C4598 (0x56F578): mm's func_809C4598: spawns at once when its switch is set or enough have been beaten,
 * setting the switch; otherwise goes back to func_809C42A8 when none are left. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Encount4/z_en_encount4.h"

extern "C" {

void func_809C4598(EnEncount4* self, PlayState* play) {
    if (self->switchFlag >= 0 && Flags_GetSwitch(play, self->switchFlag)) {
        self->timer = 150;
        self->actionFunc = func_809C464C;
        return;
    }
    if (self->unk_14E >= 2) {
        self->timer = 150;
        if (self->switchFlag >= 0) {
            Flags_SetSwitch(play, self->switchFlag);
        }
        self->actionFunc = func_809C464C;
    } else if (self->unk_14C == 0) {
        self->actionFunc = func_809C42A8;
    }
}
}
