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

#ifdef NON_MATCHING
// About 3 words off. It matches with the poses read through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63BF7C::Update() {
    FUN_005edb7c(skeleton);

    Unk63C018Pose* poses = skeleton->poses;

    if (anim == NULL) {
        return;
    }
    if (autoStep) {
        Step();
    }
    if (anim->kind == 1) {
        for (s32 i = 0; i < skeleton->file->header->jointCount; i++) {
            MtxF mtx;

            FUN_0022956c(anim, i, &poses[i], &mtx, frame, 7);
            FUN_001fe8a0(&skeleton->unk_18[i], &mtx);
        }
    } else if (anim->kind == 0) {
        FUN_005e2734(anim, poses, frame);
        FUN_0021aa24(skeleton, poses);
    }
}
#endif
