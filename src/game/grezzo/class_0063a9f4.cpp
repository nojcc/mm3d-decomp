/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A9F4 (include/grezzo/class_0063a9f4.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a9f4.h"

#ifdef NON_MATCHING
// Registers only: the game keeps the table in r6 for the first two calls and the first value in r8; armcc moves the
// table to r8 and keeps the first value in r6.
void Unk63A9F4::vfunc_00(s32 index, s32 show) {
    Unk10FE30* owner = this->owner;
    MessageMgr* msgMgr = MessageMgr_Get();
    struct Unk63C7E4* table = FUN_00169074();

    if (show) {
        s32 a = FUN_00146398(table, index);
        s32 b = FUN_001463ac(table, index);
        s32 c = FUN_0014640c(table, index);

        FUN_00135690(msgMgr, b);
        FUN_00135690(msgMgr, a);
        FUN_00135690(msgMgr, c);
        FUN_0012a1e0(owner, D_00626260[index]);
    } else {
        FUN_0012a1e0(owner, 0x5FCB);
    }
}
#endif

void Unk63A9F4::vfunc_04(s32 event) {
    if (event == 13) {
        Unk10FE30* owner = this->owner;
        UiAnim* anim = UiLayout_FindAnim(owner->message, "close");

        UiAnimPlayer_Play(UiLayout_FindPlayer(owner->message, D_0011DBEC), anim, 0, 0.0f);
    }
}
