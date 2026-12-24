/* armcc 5.04 b82 matched TU. */
/* FUN_00616ad0 (0x616AD0): when D_006A3A48.unk_04 is set, calls FUN_0017a82c and FUN_00192bdc on its parts at +0xE0
 * and +0xD4. Written from the game's code. */
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_00616ad0(void) {
    Unk1D6F7C* obj = FUN_001d6f7c();

    if (obj == NULL) {
        return;
    }
    OsCriticalSection* lock = &obj->unk_D4;
    FUN_0017a82c(&obj->unk_E0);
    FUN_00192bdc(lock);
}
}
