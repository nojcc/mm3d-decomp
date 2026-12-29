/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Horse/z_en_horse.c: the horse's cutscene cue functions func_80884010
 * and FUN_004e7910 (mm's func_80883DE0).
 * MM3D's differences:
 * - func_80884010 (0x3B0698): loops the walk at 2.0 (mm plays it once at 1.0; 0x3B06EC-0x3B070C), sets the player's
 *   animation back to its start when it is 542 or 488 (0x3B0710-0x3B0730), and sets unk_F64 to 0 and curFrame to the
 *   skeleton's current frame (0x3B0734-0x3B0748).
 * - FUN_004e7910 (0x4E7910): unchanged.
 * FUN_0040636c (0x40636C) is cue 12, which mm's table does not have, written like func_80883BEC with one set animation
 * and the player's animation rewound (0x4063D8-0x4063F8). FUN_0023fecc (0x23FECC) returns curFrame; the player's riding
 * action calls it. Both are written from the game's code.
 * FUN_0043594c (0x43594C) is cue 11, which mm's table does not have either: a gallop at 4.0, with the player's
 * animations 362 and 452 rewound and sped up to match (0x4359D8 to 0x4359F0). */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

f32 FUN_0023fecc(EnHorse* self) {
    return self->curFrame;
}

void func_80884010(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Player* player;

    FUN_0032d0f0(self, cue);
    self->cueId = 5;
    self->animIndex = ENHORSE_ANIM_WALK;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 2.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_LOOP, -3.0f);
    player = GET_PLAYER(play);
    if ((player != NULL) && ((player->skelAnime.unk_3C.animation == (struct AnimationHeader*)542) ||
                             (player->skelAnime.unk_3C.animation == (struct AnimationHeader*)488))) {
        player->skelAnime.unk_3C.curFrame = 0.0f;
    }
    self->unk_F64 = 0;
    self->curFrame = FUN_004d19ec(&self->skelAnime);
}

void FUN_0040636c(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Player* player;

    FUN_0032d0f0(self, cue);
    self->animIndex = ENHORSE_ANIM_IDLE;
    self->cueId = 12;
    self->stateFlags &= ~ENHORSE_SANDDUST_SOUND;
    FUN_0046bf8c(&self->skelAnime, (struct AnimationHeader*)13, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)13), ANIMMODE_ONCE, 0.0f);
    player = GET_PLAYER(play);
    if ((player != NULL) && ((player->skelAnime.unk_3C.animation == (struct AnimationHeader*)488) ||
                             (player->skelAnime.unk_3C.animation == (struct AnimationHeader*)542))) {
        player->skelAnime.unk_3C.curFrame = 0.0f;
    }
    self->stateFlags |= ENHORSE_SANDDUST_SOUND;
}

void FUN_004e7910(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    SkelAnime_Update(&self->skelAnime);
}

void FUN_0043594c(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Player* player;

    FUN_0032d0f0(self, cue);
    self->cueId = 11;
    self->animIndex = ENHORSE_ANIM_GALLOP;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 4.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
    player = GET_PLAYER(play);
    if ((player != NULL) && ((player->skelAnime.unk_3C.animation == (struct AnimationHeader*)362) ||
                             (player->skelAnime.unk_3C.animation == (struct AnimationHeader*)452))) {
        player->skelAnime.unk_3C.curFrame = 0.0f;
        player->skelAnime.unk_3C.playSpeed = 4.0f * 2.0f / 3.0f;
    }
    if (self->type == HORSE_TYPE_2) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
    } else {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
    }
}
}
