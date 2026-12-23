/* armcc 5.04 b82 matched TU. */
/* FUN_002003d4 (0x2003D4): the scale of a joint at a frame, between two keys. Written from the game's code. */
#include "global.h"

struct Unk2003D4Key {
    s16 frame;
    s16 x;
    s16 y;
    s16 z;
};
static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

extern "C" {

void FUN_002003d4(Unk2003D4Key* key, Vec3f* dst, f32 frame) {
    f32 next;
    do {
        key++;
        next = key->frame;
    } while (frame > next);
    Unk2003D4Key* prev = key - 1;
    f32 last = prev->frame;
    f32 t = (frame - last) / (next - last);
    dst->x = Lerp(prev->x, key->x, t) * 0.01f;
    dst->y = Lerp(prev->y, key->y, t) * 0.01f;
    dst->z = Lerp(prev->z, key->z, t) * 0.01f;
}
}
