/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * FUN_00246040 (mm's EnHorse_CsRearing) in its own unit: defining it in z_en_horse.cpp reschedules the functions
 * already matched there. The land sound is 0x1000281 at world.pos; mm plays NA_SE_EV_KID_HORSE_LAND2 at projectedPos
 * from both branches of a type test. The last frame is FUN_00240c08's s16, and the change is FUN_0046bf8c.
 * EnHorse_CsMoveToPoint scales the speed by 0.45 (mm's 0.3) and turns by 0x215 (mm's 0x320). It has no rumble.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Horse/z_en_horse.h"

#define NA_SE_EV_KID_HORSE_LAND2 0x1000281

// The cutscene turn rate is the halfword at 0x679120 + 8 (0x215). The rest of this block is not read here.
typedef struct EnHorseCsParams {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u16 turnYaw;
} EnHorseCsParams;

extern EnHorseCsParams sEnHorseCsParams; // 0x00679120

extern "C" {

void FUN_00246040(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    self->actor.speed = 0.0f;
    if (self->curFrame > 25.0f) {
        if (!(self->stateFlags & ENHORSE_LAND2_SOUND)) {
            self->stateFlags |= ENHORSE_LAND2_SOUND;
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_LAND2);
        }
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        self->animIndex = ENHORSE_ANIM_IDLE;
        if (!(self->cutsceneFlags & 4)) {
            self->cutsceneFlags |= 4;
            FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                         -3.0f);
        } else {
            FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP,
                         0.0f);
        }
    }
}

// The same body at 0x464668. The calls are the same; only the branch offsets differ.
void FUN_00464668(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    self->actor.speed = 0.0f;
    if (self->curFrame > 25.0f) {
        if (!(self->stateFlags & ENHORSE_LAND2_SOUND)) {
            self->stateFlags |= ENHORSE_LAND2_SOUND;
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_LAND2);
        }
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        self->animIndex = ENHORSE_ANIM_IDLE;
        if (!(self->cutsceneFlags & 4)) {
            self->cutsceneFlags |= 4;
            FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                         -3.0f);
        } else {
            FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP,
                         0.0f);
        }
    }
}

#ifdef NON_MATCHING
// 17 words off, same size. The turn rate is loaded through r0 where the game uses r2, the stopped horse's
// position copies use r0 where the game uses r1, and the animation table is in r2 where the game keeps it in r1.
// The playSpeed store is a call to FUN_004f7144, which the link replaces with the game's vstr.
void EnHorse_CsMoveToPoint(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Vec3f endPos;

    endPos.x = cue->endPos.x;
    endPos.y = cue->endPos.y;
    endPos.z = cue->endPos.z;

    if (Math3D_Vec3f_DistXYZ(&endPos, &self->actor.world.pos) > 8.0f) {
        u16 turnYaw = sEnHorseCsParams.turnYaw;
        Horse_RotateToPoint(&self->actor, &endPos, turnYaw);
        self->actor.speed = 8.0f;
        FUN_004f7144(&self->skelAnime, self->actor.speed * 0.45000002f);
    } else {
        CopyF32(&self->actor.world.pos.x, &endPos.x);
        CopyF32(&self->actor.world.pos.y, &endPos.y);
        CopyF32(&self->actor.world.pos.z, &endPos.z);
        self->actor.speed = 0.0f;
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
        }
        FUN_00516e28(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], self->actor.speed * 0.45000002f);
    }
}
#endif

#ifdef NON_MATCHING
// 15 words off, two short. The playSpeed store folds skelAnime + 0x4C into one vstr; the game adds the skel base,
// stores through it, adds the base again and has a nop before SkelAnime_Update. The moving speeds are 1.5 times
// mm's (0.75, 0.375, 0.3), and ENHORSE_ANIM_9 shares the gallop speed.
void EnHorse_UpdateIngoRace(EnHorse* self, PlayState* play) {
    f32 playSpeed;

    if ((self->animIndex == ENHORSE_ANIM_IDLE) || (self->animIndex == ENHORSE_ANIM_WHINNY)) {
        EnHorse_IdleAnimSounds(self, play);
    } else if (self->animIndex == ENHORSE_ANIM_WALK) {
        EnHorse_PlayWalkingSound(self);
    }

    if (!self->inRace) {
        self->actor.speed = 0.0f;
        self->rider->speed = 0.0f;
        if (self->animIndex != ENHORSE_ANIM_IDLE) {
            EnHorse_UpdateIngoHorseAnim(self);
        }
    }

    if (self->animIndex == ENHORSE_ANIM_WALK) {
        playSpeed = self->actor.speed * 0.75f;
    } else if (self->animIndex == ENHORSE_ANIM_TROT) {
        playSpeed = self->actor.speed * 0.375f;
    } else if ((self->animIndex == ENHORSE_ANIM_GALLOP) || (self->animIndex == ENHORSE_ANIM_9)) {
        playSpeed = self->actor.speed * 0.3f;
    } else {
        playSpeed = 1.0f;
    }
    self->skelAnime.playSpeed = playSpeed;

    if (SkelAnime_Update(&self->skelAnime) || ((self->animIndex == ENHORSE_ANIM_IDLE) && (self->actor.speed != 0.0f))) {
        EnHorse_UpdateIngoHorseAnim(self);
    }
}
#endif
}
