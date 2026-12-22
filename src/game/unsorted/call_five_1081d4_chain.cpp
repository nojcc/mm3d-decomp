/* armcc 5.04 b82 matched TU. */
/* FUN_001082e4 (0x1082E4): calls FUN_001081d4, FUN_00108314, FUN_001082d0, FUN_001082bc and FUN_00108300. Written from
 * the game's code. */
#include "global.h"

extern "C" {

void FUN_001081d4(void); // 0x1081D4
void FUN_00108314(void); // 0x108314
void FUN_001082d0(void); // 0x1082D0
void FUN_001082bc(void); // 0x1082BC
void FUN_00108300(void); // 0x108300

void FUN_001082e4(void) {
    FUN_001081d4();
    FUN_00108314();
    FUN_001082d0();
    FUN_001082bc();
    FUN_00108300();
}
}
