/* armcc 5.04 b82 matched TU. */
/* FUN_004deab4 (0x4DEAB4): hands a value to the message manager. For the languages numbered 1, 2, 4 and 12
 * (MessageMgr's language) it first changes it by the sum mm uses to turn a fish's length into its weight
 * (z_message_staff.c). The switch names the other languages too: the game jumps through a table over 0 to 12
 * (0x4DEAC4 to 0x4DEB00). Written from the game's code. */
#include "grezzo/class_0063a9f4.h"

extern "C" {

void FUN_004deab4(u16 value) {
    switch (MessageMgr_Get()->language) {
        case 1:
        case 2:
        case 4:
        case 12:
            value = SQ((f32)value) * 0.0036f + 0.5f;
            break;
        case 0:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            break;
    }
    FUN_00135690(MessageMgr_Get(), value);
}
}
