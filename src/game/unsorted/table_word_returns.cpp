/* armcc 5.04 b82 matched TU. */
/* Returns one word from a table; FUN_00333d10's is the path of a save file. No assert string names the file. */
#include "global.h"

extern "C" {

extern uint32_t D_0061F8C4[];
extern uint32_t D_006A4100[];
extern uint32_t D_0061ED78[];
uint32_t FUN_001952e4(uint32_t index) {
    return D_0061F8C4[index];
}

const char* FUN_00333d10(uint32_t index) {
    return D_006A09A4[index];
}

uint32_t FUN_005dd620(uint32_t index) {
    return D_006A4100[index];
}

uint32_t FUN_006020fc(uint32_t index) {
    return D_0061ED78[index];
}
}
