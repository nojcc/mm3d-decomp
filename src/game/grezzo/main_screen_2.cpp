/* armcc 5.04 b82 matched TU. */
/* MainScreen_DrawMinimap (0x2A3120): draws the minimap at the four halfwords of D_006891EC. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk2A3120Rect {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 width;
    /* 0x6 */ s16 height;
} Unk2A3120Rect;

extern "C" {

extern Unk2A3120Rect D_006891EC;
void Minimap_Draw(void* arg, s32 x, s32 y, s32 width, s32 height); // 0x36DE84

void MainScreen_DrawMinimap(PlayState* play) {
    Minimap_Draw(play, D_006891EC.x, D_006891EC.y, D_006891EC.width, D_006891EC.height);
}
}
