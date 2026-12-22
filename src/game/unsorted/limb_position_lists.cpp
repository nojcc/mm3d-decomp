/* armcc 5.04 b82 matched TU. */
/* FUN_002bd528 (0x2BD528): stores the position of a limb's matrix in the next slot of the list at +0x2E0, for limbs
 * 2 to 16, while the halfword at +0xAAC is set. CopyF32 copies a float where the game copies it through a core
 * register. FUN_002f36ac (0x2F36AC): stores the position of a limb's matrix in the next slot of the list at +0x2E4,
 * for limbs 2 to 16, while the halfword at +0xA9E is set. CopyF32 copies a float where the game copies it through a
 * core register. Written from the game's code. */
#include "global.h"

typedef struct Unk2BD528 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xE8];
    /* 0x2E0 */ Vec3f positions[15];
    /* 0x394 */ s32 count;
    /* 0x398 */ char unk_398[0x714];
    /* 0xAAC */ u16 unk_AAC;
} Unk2BD528;

typedef struct Unk2F36AC {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xEC];
    /* 0x2E4 */ Vec3f positions[15];
    /* 0x398 */ s32 count;
    /* 0x39C */ char unk_39C[0x702];
    /* 0xA9E */ u16 unk_A9E;
} Unk2F36AC;

extern "C" {

void FUN_002bd528(PlayState* play, s32 limb, MtxF* mtx, Unk2BD528* self) {
    if (self->unk_AAC != 0) {
        if (limb == 10 || limb == 11 || limb == 12 || limb == 13 || limb == 14 || limb == 15 || limb == 16 ||
            limb == 3 || limb == 4 || limb == 5 || limb == 6 || limb == 7 || limb == 8 || limb == 9 || limb == 2) {
            Vec3f* pos = &self->positions[self->count];

            CopyF32(&pos->x, &mtx->mf[0][3]);
            CopyF32(&pos->y, &mtx->mf[1][3]);
            CopyF32(&pos->z, &mtx->mf[2][3]);
            self->count++;
        }
    }
}

void FUN_002f36ac(PlayState* play, s32 limb, MtxF* mtx, Unk2F36AC* self) {
    if (self->unk_A9E != 0) {
        if (limb == 10 || limb == 11 || limb == 12 || limb == 13 || limb == 14 || limb == 15 || limb == 2 ||
            limb == 3 || limb == 4 || limb == 5 || limb == 6 || limb == 7 || limb == 8 || limb == 9 || limb == 16) {
            Vec3f* pos = &self->positions[self->count];

            CopyF32(&pos->x, &mtx->mf[0][3]);
            CopyF32(&pos->y, &mtx->mf[1][3]);
            CopyF32(&pos->z, &mtx->mf[2][3]);
            self->count++;
        }
    }
}
}
