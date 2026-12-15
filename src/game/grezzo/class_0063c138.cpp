/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C138. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c138.h"

#ifdef NON_MATCHING
// 8 words off: armcc passes the Vec3f in s0-s2 and tail-calls. The game copies it onto the stack
// first. compiler: Vec3f by value.
void Unk63C138::vfunc_08(Vec3f v) {
    FUN_005c5810(this, v);
}
#endif

void Unk63C138::FUN_005f004c() {
    void* player;
    void* anim;

    FUN_005fd750(this);
    player = UiLayout_FindPlayer(this, D_006B0AF0);
    anim = FUN_00169cfc(unk_04, D_006B0AF5);
    UiAnimPlayer_Play(player, anim, 1, 0.0f);
}

void Unk63C138::vfunc_24(void* arg) {
    s32 i;
    Unk63C138Entry** list = entries;

    for (i = 0; i < entryCount; i++) {
        Unk63C138Entry* entry = list[i];

        if ((entry != NULL) && (entry->child != NULL)) {
            entry->child->vfunc_24(arg);
        }
    }
}

#ifdef NON_MATCHING
// 12 words off. The second float arrives on the stack and is passed on; armcc takes it in s1 and
// tail-calls. compiler: Vec3f by value.
void Unk63C138::vfunc_10(void* a, void* b, void* c, f32 speed, f32 extra) {
    s32 i;

    FUN_001caaf4(unk_08);
    if (unk_164 != 0) {
        unk_164 = 0;
        speed = 0.0f;
    }
    for (i = 0; i < partCount; i++) {
        Unk63C138Part* part = parts[i];

        if (part != NULL) {
            part->unk_0A = 0;
            FUN_00179e7c(part, speed);
            FUN_0017ffd4(part, this);
        }
    }
    FUN_00179f00(unk_08, a, b, c, speed, extra);
}
#endif

void Unk63C138::vfunc_0C() {
    FUN_005c53ec(this);
    unk_16C = 0;
}
