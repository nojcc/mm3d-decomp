/* armcc 5.04 b82 matched TU. */
/* Calls a function and passes any failure but 0xC8A0CFFC on to FUN_001622ec. No assert string names the file. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/result.h"
#include "sdk/applet.h"

extern "C" {

void FUN_005d0df8(void) {
    Result result(FUN_005d07fc(0x408).value);

    if (result.IsFailure() && result.value != (s32)0xC8A0CFFC) {
        FUN_001622ec();
    }
}

void FUN_005d0e34(void) {
    Result result(FUN_001300d8(false, NULL).value);

    if (result.IsFailure() && result.value != (s32)0xC8A0CFFC) {
        FUN_001622ec();
    }
}
}
