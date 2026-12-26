/* armcc 5.04 b82 matched TU. */
/* What the message set (include/grezzo/class_0063d224.h) asks about a language: how it writes numbers and which numbers
 * take a plural. No assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063d224.h"

extern "C" {

bool FUN_00196c24(s32 language) {
    switch (language) {
        case 0:
        case 10:
        case 11:
            return true;
        default:
            return false;
    }
}

bool FUN_0060946c(s32 language, s32 number) {
    switch (language) {
        case 0:
        case 10:
        case 11:
            return false;
        case 1:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 12:
            return number != 1 && number != -1;
        case 2:
        case 6:
            return number + 1 > 2u;
    }
    return false;
}

#ifdef NON_MATCHING
// 33 words off, mostly registers: the game keeps the place count in r6 and the separator in r9, and sets the group size
// before it tests for 0.
u32 FUN_00608a44(void* out, u32 size, UnkEncoding* encoding, s32 language, s32 value) {
    u32 digits[32];
    u32* p = &digits[31];
    s32 i;
    bool negative = value < 0;
    u32 separator;

    if (negative) {
        value = -value;
    }
    switch (language) {
        case 1:
        case 4:
        case 12:
            separator = ',';
            break;
        case 3:
        case 7:
            separator = value >= 10000 ? ' ' : 0;
            break;
        case 8:
            separator = value >= 10000 ? '.' : 0;
            break;
        case 9:
            separator = value >= 10000 ? ' ' : 0;
            break;
        case 2:
        case 5:
        case 6:
            separator = ' ';
            break;
        default:
            separator = 0;
            break;
    }

    if (value == 0) {
        *p-- = '0';
    } else {
        s32 group = 3;

        for (i = 0; value > 0; i++) {
            if (i % group == 0 && i != 0 && separator != 0) {
                *p-- = separator;
            }
            s32 digit = value % 10;

            value /= 10;
            *p-- = digit + '0';
        }
        if (negative) {
            *p-- = '-';
        }
    }

    UnkEncodedString text;

    text.encoding = &D_0065673C;
    text.data = p + 1;
    text.size = (u32)((char*)&digits[32] - (char*)text.data);
    if (FUN_00196c24(language)) {
        return FUN_00608d88(out, size, encoding, &text);
    }
    return FUN_006138a0(&text, out, size, encoding);
}
#endif
}
