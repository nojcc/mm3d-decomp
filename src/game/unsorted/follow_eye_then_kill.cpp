/* armcc 5.04 b82 matched TU. */
/* FUN_00468130 (0x468130): stays at the camera's eye for 150 frames, then removes itself. FUN_00489d3c (0x489D3C):
 * stays at the camera's eye for 150 frames, then removes itself. FUN_00489d8c (0x489D8C): stays at the camera's eye
 * for 150 frames, then removes itself. FUN_00489fa4 (0x489FA4): stays at the camera's eye for 75 frames, then
 * removes itself. FUN_0048a20c (0x48A20C): stays at the camera's eye for 150 frames, then removes itself.
 * FUN_0048a424 (0x48A424): stays at the camera's eye for 150 frames, then removes itself. FUN_0048a63c (0x48A63C):
 * stays at the camera's eye for 150 frames, then removes itself. Written from the game's code. */
#include "global.h"

typedef struct Unk468130 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ s16 timer;
} Unk468130;

static inline void Vec3f_CopyWords(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

extern "C" {

void FUN_00468130(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_00489d3c(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_00489d8c(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_00489fa4(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 75) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_0048a20c(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_0048a424(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}

void FUN_0048a63c(Actor* thisx, PlayState* play) {
    Unk468130* self = (Unk468130*)thisx;

    Vec3f_CopyWords(&thisx->world.pos, &GET_ACTIVE_CAM(play)->eye);
    if (self->timer < 150) {
        self->timer++;
    } else {
        Actor_Kill(thisx);
    }
}
}
