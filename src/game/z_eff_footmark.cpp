/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_eff_footmark.c.
 * EffFootmark_Add. MM3D's: the matrix is three rows; the position is copied through core registers (CopyF32); the delay
 * is counted at 30 frames a second (0x208F8C); and the first footmark makes the draw list, the texture's sampler and
 * the drawer (z_eff_footmark.cpp(155) and (168)). */
#include <new>
#include "z3Dplay.h"
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_168600.h"
#include "unk_79cec0.h"
#include "z3Dmath.h"
#include "z_eff_footmark.h"
#include "z_eff_shield_particle.h"

#define FOOTMARK_FLAG_1 (1 << 0)

extern "C" {

#ifdef NON_MATCHING
// About 52 words off.
void EffFootmark_Add(PlayState* play, MtxF* mf, Actor* actor, u8 id, Vec3f* pos, u16 size, u8 red, u8 green, u8 blue,
                     u16 alpha, u16 alphaChange, u16 fadeOutDelay) {
    s32 i;
    EffFootmark* footmark;
    EffFootmark* destination = NULL;
    EffFootmark* oldest = NULL;
    s32 isNew = true;

    for (footmark = play->footprintInfo, i = 0; i < ARRAY_COUNT(play->footprintInfo); i++, footmark++) {
        if (((actor == footmark->actor) && (footmark->id == id)) && !(footmark->flags & FOOTMARK_FLAG_1)) {
            if (fabsf(footmark->pos.x - pos->x) <= 1) {
                if (fabsf(footmark->pos.z - pos->z) <= 1) {
                    isNew = false;
                    break;
                }
            }

            footmark->flags = FOOTMARK_FLAG_1;
        }

        if (footmark->actor == NULL) {
            destination = footmark;
        } else if (destination == NULL) {
            if (((oldest != NULL) && (footmark->age > oldest->age)) || (oldest == NULL)) {
                oldest = footmark;
            }
        }
    }

    if (isNew && ((destination != NULL) || (oldest != NULL))) {
        if (destination == NULL) {
            destination = oldest;
        }
        FUN_001fe8a0(&destination->mf, mf);
        destination->actor = actor;
        CopyF32(&destination->pos.x, &pos->x);
        CopyF32(&destination->pos.y, &pos->y);
        CopyF32(&destination->pos.z, &pos->z);
        destination->id = id;
        destination->flags = 0;
        destination->red = red;
        destination->green = green;
        destination->blue = blue;
        destination->alpha = alpha;
        destination->alphaChange = alphaChange;
        destination->size = size;
        destination->fadeOutDelay = (s32)(fadeOutDelay * 3.0f / 2.0f + 0.5f); // 20 frames a second to 30
        destination->age = 0;

        static Vec3f sVertices[4] = {
            { -0.5f * D_00627A9C, 0.0f, -0.5f * D_00627A9C },
            { 0.5f * D_00627A9C, 0.0f, -0.5f * D_00627A9C },
            { -0.5f * D_00627A9C, 0.0f, 0.5f * D_00627A9C },
            { 0.5f * D_00627A9C, 0.0f, 0.5f * D_00627A9C },
        };
        Unk1F1EBCDesc samplerDesc = D_00623490;

        if (play->footmarkModel == NULL) {
            play->footmarkList =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_footmark_cpp_155)) Unk79CEC0(&D_0066BFE4);
            FUN_001f1a94(play->footmarkList);

            Unk63BADC* texture =
                FUN_001fe7d8(&Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, 1))->zarInfo, 0x54);

            play->footmarkSampler =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_footmark_cpp_168)) Unk1F202C();
            FUN_001f1ebc(play->footmarkSampler, texture->unk_4C, &samplerDesc);
            FUN_001f1e90(play->footmarkList, 0, (u32)play->footmarkSampler);
            play->footmarkModel = (UnkFootmarkModel*)FUN_001fd604(FUN_001df8b8(), play->footmarkList, 0, 1);
            FUN_0020af3c(play->footmarkModel, &sVertices[0].x);
            play->footmarkModel->unk_2B0 = -3000.0f;
        }
    }
}
#endif
}
