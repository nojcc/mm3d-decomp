/* armcc 5.04 b82 matched TU. */
/* Unk63BADC's accessors, one instruction and a return each, so armlink's --inline replaced their calls with it
 * (symbols/removed.csv): the load in FUN_00475800 (0x4758D8), the add in FUN_005960ac (0x59611C). No copy is left in
 * the game. The second is passed a 0 it doesn't read (0x596114). */
#include "grezzo/class_0063badc.h"

void* Unk63BADC::GetUnk4C() {
    return unk_4C;
}

const Unk17D8CCDesc* Unk63BADC::GetUnk28(s32) {
    return (const Unk17D8CCDesc*)&header[9];
}
