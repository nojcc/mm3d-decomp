/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C568. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). Its slot 7 is in
 * play_hud_layouts.cpp. */
#include "grezzo/class_0063c568.h"

Unk63C568::Unk63C568() {
    anims[0] = NULL;
    anims[1] = NULL;
    anims[2] = NULL;
    anims[3] = NULL;
    player = NULL;
}

Unk63C568::~Unk63C568() {
}
