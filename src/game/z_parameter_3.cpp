/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_parameter.c.
 * FUN_002d3304 is mm's Interface_SetPerfectLetters. MM3D's: it doesn't store the type, and it starts the animation of
 * the HUD's Perfect layout (0x2D3310 to 0x2D331C) where mm sets the letters' colors, timers, count and positions. The
 * table of layout classes gives Joker.Main.Play.Perfect.Perfect (0x61E920) the constructor of the class at 0x63C38C
 * (0x61E964, 0x601574). */
#include "global.h"
#include "grezzo/class_0063c38c.h"

extern "C" {

void FUN_002d3304(PlayState* play, s16 perfectLettersType) {
    InterfaceContext* interfaceCtx = &play->interfaceCtx;

    interfaceCtx->perfectLettersOn = true;
    FUN_005f5798((Unk63C38C*)play->unk_CCC4->perfectLayout);
}
}
