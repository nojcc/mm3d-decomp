/* armcc 5.04 b82 matched TU. */
/* FUN_001464bc (0x1464BC): the language's folder name, from the table at 0x6566F0. Written from the game's code. */
#include "global.h"
#include "z3Dmessage.h"

extern "C" {

const char* FUN_001464bc(MessageMgr* msgMgr) {
    return D_006566F0[msgMgr->language];
}
}
