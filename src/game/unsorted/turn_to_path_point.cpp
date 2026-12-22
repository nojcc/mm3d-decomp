/* armcc 5.04 b82 matched TU. */
/* FUN_00345fec (0x345FEC): once flagged, plays the first animation and turns to the next path point. Written from the
 * game's code. */
#include "global.h"

typedef void (*Unk345FECFunc)(Unk345FEC* self, PlayState* play);

struct Unk345FEC {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ char unk_01F8[0x11E8];
    /* 0x13E0 */ SkelAnime* skelAnime;
    /* 0x13E4 */ char unk_13E4[0x14];
    /* 0x13F8 */ u16 flags;
    /* 0x13FA */ char unk_13FA[2];
    /* 0x13FC */ s16 yaw;
    /* 0x13FE */ char unk_13FE[2];
    /* 0x1400 */ f32 height;
    /* 0x1404 */ Path* path;
    /* 0x1408 */ s32 waypoint;
    /* 0x140C */ char unk_140C[0x14];
    /* 0x1420 */ Unk345FECFunc unk_1420;
    /* 0x1424 */ Unk345FECFunc actionFunc;
}; // size = 0x1428

extern "C" {

void FUN_00345fec(Unk345FEC* self, PlayState* play) {
    if (self->flags & 1) {
        self->unk_1420 = FUN_00345f2c;
        FUN_0046bf8c(self->skelAnime, (struct AnimationHeader*)0, 1.0f, 0.0f, 36.0f, 2, 0.0f);
        self->actionFunc = FUN_00411fbc;
        Vec3s* point = &((Vec3s*)Lib_SegmentedToVirtual(self->path->points))[self->waypoint];
        f32 x = point->x - self->actor.world.pos.x;
        f32 z = point->z - self->actor.world.pos.z;
        self->yaw = Math_Atan2S_XY(z, x);
        self->height = point->y;
    }
}
}
