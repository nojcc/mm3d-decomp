/* armcc 5.04 b82 matched TU. */
/* FUN_005b3d84 (0x5B3D84): plays the animation at +0x5D0 or +0x5C8 on the player at +0x5C4. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5B3D84 {
    /* 0x000 */ char unk_000[0x5C4];
    /* 0x5C4 */ UiAnimPlayer* player;
    /* 0x5C8 */ UiAnim* anims[3];
} Unk5B3D84;

extern "C" {

void FUN_005b3d84(Unk5B3D84* self, s32 unused, bool selected) {
    UiAnimPlayer_Play(self->player, self->anims[selected ? 2 : 0], 0, 0.0f);
}
}
