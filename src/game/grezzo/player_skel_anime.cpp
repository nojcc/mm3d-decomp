/* armcc 5.04 b82 matched TU. */
/* PlayerSkelAnime::vfunc_1C (0x22D3B4), slot 7 of the vtable at 0x63A4D8: starts an animation on the player's skeleton,
 * then, when a morph goes from an animation without FUN_0022dd70's top bit to one with it, scales the root's
 * translation in the morph's start pose by the age properties' unk_08 and copies it to the pose. The Giant's Mask
 * alone does this. PlayerSkelAnime::vfunc_20 (0x229154), slot 8, takes the scale off again once a morph from such an
 * animation is over. FUN_0022dd68 (0x22DD68) gives FUN_0022dd70 of the skeleton's playing animation. No assert string
 * names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/player_skel_anime.h"

#ifdef NON_MATCHING
// 1 word off: the game reads the flags once for the last pair of tests, where this reads them twice.
void PlayerSkelAnime::vfunc_1C(PlayState* play, AnimationHeader* animation, uint8_t mode, float playSpeed,
                               float startFrame, float endFrame, float morphFrames) {
    Player* player = this->player;

    unk_98 = false;
    SkelAnime::vfunc_1C(play, animation, mode, playSpeed, startFrame, endFrame, morphFrames);
    if (player == NULL || player->currentMask != PLAYER_MASK_GIANT) {
        unk_94 = FUN_0022dd70(this, (u32)animation);
        return;
    }

    u32 prev = unk_94;
    u32 next = FUN_0022dd70(this, (u32)animation);

    if (unk_3C.update != 3 && unk_3C.morphWeight != 0.0f) {
        if (!(prev & 0x80000000)) {
            if (next & 0x80000000) {
                f32 value;

                if (!(unk_3C.unk_22 & 4) || (unk_3C.unk_22 & 1)) {
                    vfunc_2C()[1].mtx[0][3] *= player->ageProperties->unk_08;
                    vfunc_2C()[1].mtx[2][3] *= player->ageProperties->unk_08;
                    CopyF32(&value, &vfunc_2C()[1].mtx[0][3]);
                    CopyF32(&vfunc_24()[1].mtx[0][3], &value);
                    CopyF32(&value, &vfunc_2C()[1].mtx[2][3]);
                    CopyF32(&vfunc_24()[1].mtx[2][3], &value);
                }
                if (!(unk_3C.unk_22 & 4) || (unk_3C.unk_22 & 2)) {
                    vfunc_2C()[1].mtx[1][3] *= player->ageProperties->unk_08;
                    CopyF32(&value, &vfunc_2C()[1].mtx[1][3]);
                    CopyF32(&vfunc_24()[1].mtx[1][3], &value);
                }
            }
        } else if (!(next & 0x80000000)) {
            unk_98 = true;
        }
    }
    unk_94 = next;
}
#endif

s32 PlayerSkelAnime::vfunc_20(PlayState* play) {
    Player* player = this->player;

    if (player != NULL && player->currentMask == PLAYER_MASK_GIANT && unk_3C.morphWeight == 1.0f && unk_98) {
        if (!(unk_3C.unk_22 & 4) || (unk_3C.unk_22 & 1)) {
            vfunc_2C()[1].mtx[0][3] *= 1.0f / player->ageProperties->unk_08;
            vfunc_2C()[1].mtx[2][3] *= 1.0f / player->ageProperties->unk_08;
        }

        u8 flags = unk_3C.unk_22; // read again, after the calls above

        if (!(flags & 4) || (flags & 2)) {
            vfunc_2C()[1].mtx[1][3] *= 1.0f / player->ageProperties->unk_08;
        }
    }
    unk_98 = false;
    return SkelAnime::vfunc_20(play);
}

extern "C" u32 FUN_0022dd68(PlayerSkelAnime* skelAnime) {
    return FUN_0022dd70(skelAnime, (u32)skelAnime->unk_3C.animation);
}
