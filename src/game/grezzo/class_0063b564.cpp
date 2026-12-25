/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B564 (include/grezzo/class_0063b564.h): its slot 4. No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b564.h"

#ifdef NON_MATCHING
// Registers only: the game stores the flag, then loads node over self in r0; armcc loads node into r2 first.
void Unk63B564::FUN_005d8950(bool flag) {
    this->flag = flag;
    if (node != NULL) {
        node->SetFlag(flag);
    }
}
#endif

#ifdef NON_MATCHING
// Registers only: the game loads unk_A2 into r0 and the 1 into r1; armcc swaps them.
void Unk63B564::FUN_005d8910() {
    unk_0F = 1;
    if (unk_A2) {
        FUN_001d0f1c(FUN_001b5c30(), &unk_50);
        unk_A2 = 0;
    }
    if (unk_0D) {
        unk_0D = 0;
    }
}
#endif

#ifdef NON_MATCHING
// 6 words off, registers only: the game builds the 127 for unk_93 in r0 just before its store; armcc builds it in r1
// early, so the stm base moves from r1 to r2.
void Unk63B564::FUN_005d84f4() {
    Unk63B5C4::FUN_005d8d3c();
    unk_5D = 0;
    unk_60 = 1.0f;
    unk_5E = 0x40;
    unk_64 = 0;
    unk_68 = 0;
    unk_6C = -1;
    unk_88 = 1.0f;
    unk_91 = 0x40;
    unk_92 = 0;
    unk_94 = 0;
    unk_95 = 0;
    unk_93 = 127;
    FUN_001c2074(unk_78);
    unk_5C = 0;
    node = NULL;
    unk_5F = -1;
    unk_A0 = 0;
    unk_A2 = 0;
    unk_A1 = 1;
}
#endif
