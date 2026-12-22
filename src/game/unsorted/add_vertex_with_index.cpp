/* armcc 5.04 b82 matched TU. */
/* FUN_005eb490 (0x5EB490): adds a vertex: its position, its pair of coordinates and its index. Written from the game's
 * code. */
#include "global.h"

typedef struct Unk5EB490Position {
    /* 0x0 */ s32 values[3];
} Unk5EB490Position;

typedef struct Unk5EB490Coords {
    /* 0x0 */ s32 values[2];
} Unk5EB490Coords;

typedef struct Unk5EB490 {
    /* 0x000 */ char unk_000[0x5F8];
    /* 0x5F8 */ s32 count;
    /* 0x5FC */ Unk5EB490Position* positions;
    /* 0x600 */ char unk_600[0x8];
    /* 0x608 */ Unk5EB490Coords* coords;
    /* 0x60C */ s32 indexCount;
    /* 0x610 */ u16* indices;
} Unk5EB490;

static inline void Set(Unk5EB490Position* dst, Unk5EB490Position* src) {
    dst->values[0] = src->values[0];
    dst->values[1] = src->values[1];
    dst->values[2] = src->values[2];
}

static inline void Set(Unk5EB490Coords* dst, Unk5EB490Coords* src) {
    dst->values[0] = src->values[0];
    dst->values[1] = src->values[1];
}

extern "C" {

void FUN_005eb490(Unk5EB490* self, Unk5EB490Position* position, Unk5EB490Coords* coords) {
    Set(&self->positions[self->count], position);
    Set(&self->coords[self->count], coords);
    self->indices[self->indexCount++] = self->count;
    self->count++;
}
}
