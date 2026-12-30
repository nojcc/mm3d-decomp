/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C5F4, the layout Joker.Main.Play.HintMovie.MenuHintMovieHint. No assert string names the
 * file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The constructor clears the
 * pointers and counts in the order the game stores them (0x5F9B08 to 0x5F9B60). Its cell's
 * constructor (0x5F9A94) clears the cell's ten fields. Neither destructor is defined here, so this file does not
 * emit the vtables. */
#include "grezzo/class_0063c5f4.h"

Unk63C5E4::Unk63C5E4()
    : screen(NULL), layout(NULL), unk_0C(NULL), unk_10(NULL), unk_14(NULL), unk_18(NULL), unk_1C(NULL), unk_20(NULL),
      unk_24(NULL), unk_28(NULL) {
}

Unk63C5F4::Unk63C5F4() : unk_178(0), unk_179(0) {
    s32 i;

    unk_38C = NULL;
    unk_390 = NULL;
    unk_394 = NULL;
    unk_398 = NULL;
    unk_39C = NULL;
    unk_3CC = NULL;
    unk_3D0 = NULL;
    unk_4D4 = 0;
    owner = NULL;
    unk_4DC = 0;
    unk_4E0 = 0;
    unk_4E4 = 0;
    player = NULL;
    for (i = 0; i < 6; i++) {
        anims[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        unk_3BC[i] = NULL;
    }
}
