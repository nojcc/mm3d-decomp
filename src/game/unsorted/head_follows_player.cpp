/* armcc 5.04 b82. */
/* FUN_0049d264 (0x49D264): updates its skeleton and has its head follow the player. Written from the game's code. */
#include "global.h"

struct Unk49D264;
typedef void (*Unk49D264ActionFunc)(struct Unk49D264* self, PlayState* play);

typedef struct Unk49D264 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x680];
    /* 0x904 */ Unk49D264ActionFunc actionFunc;
    /* 0x908 */ Vec3s headRot;
    /* 0x90E */ Vec3s torsoRot;
} Unk49D264;
static inline void Vec3f_CopyWords(Vec3f* dest, const Vec3f* src) {
    CopyF32(&dest->x, &src->x);
    CopyF32(&dest->y, &src->y);
    CopyF32(&dest->z, &src->z);
}

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves play to r5 one instruction later, after its next instruction.
void FUN_0049d264(Actor* thisx, PlayState* play) {
    Unk49D264* self = (Unk49D264*)thisx;

    self->actionFunc(self, play);
    Vec3f_CopyWords(&self->actor.focus.pos, &self->actor.world.pos);
    self->actor.focus.pos.y += 30.0f;
    SkelAnime_Update(&self->skelAnime);
    if (self->skelAnime.unk_3C.animation != (struct AnimationHeader*)18) {
        Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);
    } else {
        Actor_TrackNone(&self->headRot, &self->torsoRot);
    }
}
#endif
}
