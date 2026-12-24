/* armcc 5.04 b82 matched TU. */
/* Unk63BF7C, the 28-byte animation player that Unk63BFCC constructs (include/grezzo/anim_player_factories.h). No
 * assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The
 * destructor is not defined here, so this file does not emit the vtable. */
#include "grezzo/anim_player_factories.h"

void Unk63BF7C::Step() {
    if (anim != NULL && !paused) {
        frame += speed;
        FUN_005ec4d4();
    }
}

void Unk63BF7C::SetSpeed(f32 speed) {
    this->speed = speed;
}

#ifdef NON_MATCHING
// 3 words off: armcc materialises the zero for `done` at the end; the game loads it into r3 before the first branch.
void Unk63BF7C::SetAnim(CsabResource* anim) {
    this->anim = anim;
    frame = 0.0f;
    if (loop || (anim != NULL && ((CsabAnim*)((char*)anim->file + anim->file->animOffset))->loop)) {
        loop = true;
    }
    done = false;
}
#endif
