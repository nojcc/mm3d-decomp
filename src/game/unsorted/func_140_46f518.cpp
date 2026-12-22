/* armcc 5.04 b82 matched TU. */
/* FUN_00261274 (0x261274): sets the function at +0x140 of its second argument to FUN_0046f518 and clears the word after
 * it. Written from the game's code. */
#include "global.h"

typedef struct Unk261274 {
    /* 0x000 */ char unk_000[0x140];
    /* 0x140 */ void (*unk_140)(void);
    /* 0x144 */ u32 unk_144;
} Unk261274;

extern "C" {

void FUN_0046f518(void); // 0x46F518, not read yet

void FUN_00261274(void* arg0, Unk261274* arg1) {
    arg1->unk_140 = FUN_0046f518;
    arg1->unk_144 = 0;
}
}
