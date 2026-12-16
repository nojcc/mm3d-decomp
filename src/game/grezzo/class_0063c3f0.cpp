/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C3F0. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c3f0.h"

Unk63C3F0::~Unk63C3F0() {
}

// vfunc_1C (0x5F6C18) is not here. Its code matches when, after the base call and FindPlayer "main", it
// declares a local array of "in_picture_anim", "out_picture_anim", "in_picture_checking_anim",
// "out_picture_checking_anim" and "idle_picture_anim" and calls FindAnim for each into anims (u32 index). But
// the game's string data has "idle_picture_anim" first, and C that names them in that order puts
// "in_picture_anim" first. Even as NON_MATCHING context the function's data is placed and checked, so it would
// stop the build. The same happens with 0x63C38C's vfunc_1C.
