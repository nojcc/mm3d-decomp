/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63BCF0 (include/grezzo/class_0063bcf0.h): slots 19 and 21. No assert string names the file,
 * so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063bcf0.h"

void Unk63BCF0::FUN_005eabb0(Unk63BBB4Shape* shape) {
    flags &= ~0xC;
    flags |= ((shape->data->count > 1 && shape->data->type == 1) || shape->data->type == 2) ? 4 : 0;
    flags |= (shape->data->type == 2) ? 8 : 0;
    FUN_00157328(unk_014, flags);
}

#ifdef NON_MATCHING
// 18 words off, order only: the game loads unk_038 before unk_03C, and uses each count before it reloads res; armcc
// does both the other way round.
u32 Unk63BCF0::FUN_00610878() {
    u32 size = ((unk_03C + 3) & ~3) + unk_038 * 0x300;

    size += FUN_0015a9bc(res) * 0x224;
    size += FUN_0015a9bc(res) * 0x78;
    size += res->unk_1C->unk_00->count * 0xC10;
    size += FUN_0015a9bc(res) * 0x13C;
    size += FUN_0015a9bc(res) * 0x1C;
    return size + unk_044 * 0x18;
}
#endif
