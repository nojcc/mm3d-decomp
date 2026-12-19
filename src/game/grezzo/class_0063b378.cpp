/* armcc 5.04 b82 matched TU. */
/* The classes at vtables 0x63B378 and 0x63B70C and their base (include/grezzo/class_0063b378.h): the base's slot 7
 * and each class's slot 2 (both among the leaf functions armlink moved to the end of .text). No assert string names
 * the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b378.h"

void Unk63B378Base::FUN_005d40dc() {
    unk_6C.Step();
    unk_8C.Step();
    unk_BC.Step();
}

bool Unk63B378::FUN_0060bb90() {
    return unk_11D || (unk_98 && unk_288 >= 3);
}

bool Unk63B70C::FUN_0060eda8() {
    return unk_11D || (unk_98 && unk_1C0 >= 3);
}

#ifdef NON_MATCHING
// 2 words off, order only: the game computes list2's head (r1) before the link (r2); armcc computes the link first,
// whether written through the inline PushBack or as Insert(&head, link) (4 off).
void Unk63B378::FUN_005d53c0() {
    if (unk_11C) {
        unk_11C = 0;
        unk_11D = 0;
        FUN_005d41ec();
        Unk63B378Owner* owner = this->owner;

        owner->list1.Remove(&link);
        vfunc_10();
        owner->list2.PushBack(&link);
    }
}
#endif

#ifdef NON_MATCHING
// 2 words off, as Unk63B378's slot 1.
void Unk63B70C::FUN_005db0dc() {
    if (unk_11C) {
        unk_11C = 0;
        unk_11D = 0;
        FUN_005d41ec();
        Unk63B378Owner* owner = this->owner;

        owner->list1.Remove(&link);
        vfunc_10();
        owner->list2.PushBack(&link);
    }
}
#endif

#ifdef NON_MATCHING
// 21 words off: the game keeps this in r0 through the loop, recomputes the list's end each pass and holds 127 and 0 in
// registers for the nodes' clamp; the clamp of this object's own priority (usat) and the operand order match.
void Unk63B378::FUN_005d5170() {
    s32 priority = CLAMP(unk_99 + unk_50, 0, 127);
    Unk63B378Owner* owner = this->owner;
    LinkNode* node;

    owner->list1.Remove(&link);
    for (node = owner->list1.head.next; node != &owner->list1.head; node = node->next) {
        if (FromLink(node)->GetPriority() > priority) {
            break;
        }
    }
    owner->list1.Insert(node, &link);
}
#endif

#ifdef NON_MATCHING
// 21 words off, as Unk63B378's slot 6 (byte-identical).
void Unk63B70C::FUN_005dafcc() {
    s32 priority = CLAMP(unk_99 + unk_50, 0, 127);
    Unk63B378Owner* owner = this->owner;
    LinkNode* node;

    owner->list1.Remove(&link);
    for (node = owner->list1.head.next; node != &owner->list1.head; node = node->next) {
        if (FromLink(node)->GetPriority() > priority) {
            break;
        }
    }
    owner->list1.Insert(node, &link);
}
#endif
