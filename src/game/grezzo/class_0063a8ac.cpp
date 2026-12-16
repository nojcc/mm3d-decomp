/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A8AC (include/grezzo/class_0063a8ac.h), a screen. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a8ac.h"

void Unk63A8AC::vfunc_08() {
    Unk63A0DC::vfunc_08();
}

int Unk63A8AC::vfunc_18(UiScreenContext* context) {
    return Unk63A0DC::vfunc_18(context);
}

void Unk63A8AC::Update(UiScreenContext* context) {
    Unk63A0DC::Update(context);
}

void Unk63A8AC::vfunc_10() {
    Unk63A0DC::vfunc_10();
}

void Unk63A8AC::DrawCursor() {
    Unk63A0DC::DrawCursor();
}

void Unk63A8AC::vfunc_30(UiScreenContext* context) {
    PlayState* play;

    Unk63A0DC::vfunc_30(context);
    play = context->owner->gameState;
    if (play != NULL && play->unk_13D == 4) {
        play->unk_0100->unk_186 = false;
    }
}

#ifdef NON_MATCHING
// 6 words off: the game holds the 0xAAC literal in r2 and the zero in r3, armcc the other way round. A shared inline
// helper for the play state check gave the same.
void Unk63A8AC::Init(UiScreenContext* context) {
    PlayState* play;

    Unk63A0DC::Init(context);
    play = context->owner->gameState;
    if (play != NULL && play->unk_13D == 4) {
        play->unk_0AAC = 1;
        play->unk_CCAC = false;
        play->unk_0100->unk_186 = true;
    }
}
#endif

#ifdef NON_MATCHING
// 3 words off: the game puts play + 0xC000 in r1 and the zero in r0, armcc the other way round.
void Unk63A8AC::vfunc_28(UiScreenContext* context) {
    PlayState* play;

    Unk63A0DC::vfunc_28(context);
    play = context->owner->gameState;
    if (play != NULL && play->unk_13D == 4) {
        play->unk_CCB9 = false;
    }
}
#endif
