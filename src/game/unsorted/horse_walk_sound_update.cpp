/* armcc 5.04 b82 matched TU. */
/* FUN_00299d84 (0x299D84): plays the walking sound, follows cue channel +0x1178 and updates the skeleton at +0x218.
 * Written from the game's code. */
#include "game/actors/En_Horse/z_en_horse.h"

typedef struct Unk299D84 {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_1F8[0x20];
    /* 0x0218 */ SkelAnime skelAnime;
    /* 0x02A4 */ char unk_2A4[0xED4];
    /* 0x1178 */ s32 cueChannel;
} Unk299D84;

extern "C" {

s32 FUN_00299d84(Unk299D84* self, PlayState* play) {
    EnHorse_PlayWalkingSound((EnHorse*)self);
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    return SkelAnime_Update(&self->skelAnime);
}
}
