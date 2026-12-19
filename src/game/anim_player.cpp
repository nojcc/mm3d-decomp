/* armcc 5.04 b82 matched TU. */
/* Material animation players (include/z3Dactor.h). No assert string names the file these come
 * from, so the name is a placeholder: rename it when one turns up. Grezzo's code with no zeldaret
 * counterpart; how the class and its names were found is in docs/grezzo_classes.md. The destructor
 * is AnimPlayer's key function, so this file emits the vtable (0x63BF18). Not here yet: Step, whose
 * inlined empty destructor call is not identified. The constructor stores the vtable, so it is AnimPlayer's. */
#include "global.h"

void AnimPlayerList::Update() {
    for (int i = 0; i < count; i++) {
        players[i].Update();
    }
}

AnimPlayer::~AnimPlayer() {
    for (s32 i = 0; i < targetCount; i++) {
        FUN_001ccdb4()->vfunc_18(targets[i]);
        targets[i] = NULL;
    }
    targetCount = 0;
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

void AnimPlayer::SetSpeed(float speed) {
    this->speed = speed;
}

void AnimPlayer::SetGroup(uint8_t group) {
    this->group = group;
}

void AnimPlayer::SetModel(void* model) {
    this->model = model;
}

void AnimPlayer::Pause() {
    paused = true;
}

void AnimPlayer::SetLoop(uint8_t loop) {
    this->loop = loop;
}

void AnimPlayer::Resume() {
    paused = false;
}

AnimPlayer::AnimPlayer() {
    unk_04 = 1;
    model = NULL;
    anim = NULL;
    frame = 0.0f;
    speed = 1.0f;
    loop = false;
    paused = false;
    done = false;
    autoStep = true;
    group = 0;
    for (s32 i = 0; i < 32; i++) {
        targets[i] = NULL;
    }
    targetCount = 0;
}
