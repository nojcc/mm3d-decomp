/* armcc 5.04 b82 matched TU. */
/* A placeholder file (src/README.md): an actor function whose source file is not known yet.
 * Its code is zeldaret/mm's EnDinofos_EndBreatheFire (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c,
 * but MM3D's Dinolfos is elsewhere (its ChooseAction is at 0x46B040), so this one is FUN_00444140:
 * an actor with a skeleton at 0x1F8 whose update calls FUN_00376e60 when the animation ends. */
#include "global.h"

struct ActorUnk00444140;

typedef struct ActorUnk00444140 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
} ActorUnk00444140;

extern "C" {

void FUN_00376e60(ActorUnk00444140* self, PlayState* play);

void FUN_00444140(ActorUnk00444140* self, PlayState* play) {
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_00376e60(self, play);
    }
}
}
