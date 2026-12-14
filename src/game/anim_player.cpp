/* armcc 5.04 b82 matched TU. */
/* Material animation players (include/z3Dactor.h). No assert string names the file these come
 * from, so the name is a placeholder: rename it when one turns up. Grezzo's code with no zeldaret
 * counterpart; how the class and its names were found is in docs/grezzo_classes.md. Not here yet:
 * the destructors (vtable slots 0 and 1), which would emit the vtable, and Step, whose inlined
 * empty destructor call is not identified. */
#include "global.h"

void AnimPlayerList::Update() {
    for (int i = 0; i < count; i++) {
        players[i].Update();
    }
}

void AnimPlayer::Update() {
    if (anim != NULL) {
        if (autoStep) {
            Step();
        }
        if (model != NULL) {
            f32 frame = this->frame;

            for (s32 i = 0; i < targetCount; i++) {
                if (targets[i] != NULL) {
                    targets[i]->Apply(model, frame);
                }
            }
        }
    }
}

void AnimPlayer::FUN_005ec400(float speed) {
    this->speed = speed;
}

void AnimPlayer::FUN_005ec408(uint8_t group) {
    this->group = group;
}

void AnimPlayer::FUN_005ec410(void* model) {
    this->model = model;
}

void AnimPlayer::FUN_005ec444() {
    paused = true;
}

void AnimPlayer::FUN_005ec450(uint8_t loop) {
    this->loop = loop;
}

void AnimPlayer::FUN_005ec458() {
    paused = false;
}
