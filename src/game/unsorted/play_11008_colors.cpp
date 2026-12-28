/* armcc 5.04 b82 matched TU. */
/* FUN_003c1da4 (0x3C1DA4), a virtual table's slot: gives each entry of PlayState's array at +0x11008 the colour at
 * +0x86D7 of the play state and the same colour at 0.6 (channels and alpha). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"
#include "unk_60a214.h"

extern "C" {

void FUN_003c1da4(PlayState* play) {
    Color_RGBAf color;
    Color_RGBAf dimColor;
    u8 i;

    SetColor(&color, play->unk_86D7[0] / 255.0f, play->unk_86D7[1] / 255.0f, play->unk_86D7[2] / 255.0f, 1.0f);
    SetColor(&dimColor, color.r * 0.6f, color.g * 0.6f, color.b * 0.6f, 0.6f);
    for (i = 0; i < play->unk_1100C; i++) {
        Unk60A214* entry = FUN_0060a214(play, i);

        FUN_0059dc4c(entry, &color);
        FUN_0059dc8c(entry, &dimColor);
    }
}
}
