#ifndef UNK_68D300_H
#define UNK_68D300_H

#include "global.h"

// Some of zeldaret/mm's z_parameter.c file statics, which the game reaches from one address (0x68D300).
typedef struct UnkInterfaceVars {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ s16 pictoState; // mm's sPictoState: nonzero while the pictograph box's view is up
    /* 0x04 */ char unk_04[0x6];
    /* 0x0A */ s16 postmanTimerBunnyHoodState; // mm's sPostmanTimerBunnyHoodState
    /* 0x0C */ s16 envTimerActive;             // mm's sEnvTimerActive
} UnkInterfaceVars;

extern "C" UnkInterfaceVars D_0068D300;

#endif
