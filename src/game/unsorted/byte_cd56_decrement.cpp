/* armcc 5.04 b82 matched TU. */
/* FUN_003d7898 (0x3D7898): decrements the byte at +0xCD56 of its second argument. Written from the game's code. */
#include "global.h"

typedef struct Unk3D7898 {
    /* 0x0000 */ char unk_0000[0xCD56];
    /* 0xCD56 */ u8 unk_CD56;
} Unk3D7898;

extern "C" {

void FUN_003d7898(void* arg0, Unk3D7898* arg1) {
    arg1->unk_CD56--;
}
}
