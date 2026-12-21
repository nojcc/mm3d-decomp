/* armcc 5.04 b82 matched TU. */
/* FUN_005e6aec (0x5E6AEC): stores a fill colour (Color_RGBAf) at +0x58 of the object FUN_00124cc8 returns
 * (EnTest7_WarpCsPart5 sets black). Written from the game's code: no zeldaret counterpart. No assert string names the
 * file, so the name is a placeholder.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

typedef struct Unk5E6AEC {
    /* 0x00 */ char unk_00[0x58];
    /* 0x58 */ Color_RGBAf fillColor;
} Unk5E6AEC;

extern "C" {

void FUN_005e6aec(void* arg0, Color_RGBAf* color) {
    Unk5E6AEC* obj = (Unk5E6AEC*)arg0;

    CopyF32(&obj->fillColor.r, &color->r);
    CopyF32(&obj->fillColor.g, &color->g);
    CopyF32(&obj->fillColor.b, &color->b);
    CopyF32(&obj->fillColor.a, &color->a);
}
}
