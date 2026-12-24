/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C38C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c38c.h"

Unk63C38C::Unk63C38C() {
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    player = NULL;
}

Unk63C38C::~Unk63C38C() {
}

// vfunc_1C (0x5F57C4) is not here. Its code matches when it copies a local array of the names
// "in_anim00", "idle_anim00" and "out_anim00", calls FindAnim for each, then FindPlayer "main",
// UiAnimPlayer_Play(player, anims[0], 0, 0.0f), FUN_0019294c(player), and clears unk_180. But the game's
// string data has "idle_anim00" first, and C that names them in that order puts "in_anim00" first. Even
// as NON_MATCHING context the function's data is placed and checked, so it would stop the build.
