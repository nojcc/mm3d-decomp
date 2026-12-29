/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005efd54 (0x5EFD54) and FUN_005efe88 (0x5EFE88), of ActorMultiEffect.cpp, which the location records of their
 * allocations name: each takes a node of the pool, makes it an effect and sets the effect up, one with FUN_0021acb4 and
 * the other with FUN_0021ae2c. Written from the game's code.
 * FUN_0021acb4 (0x21ACB4, NON_MATCHING) makes the effect's draw list, texture sampler and model. */
#include "unk_actor_multi_effect.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "z_eff_shield_particle.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 47 words off: the game keeps the constructor's 0 and 1 in other registers.
Unk21ACB4* FUN_005efd54(Unk5EFD54* self, PlayState* play, s32 arg2, s32 objectId, s32 textureIndex,
                        const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, void* arg7) {
    Unk5EFD54Node* node = self->PopFree();

    if (node == NULL) {
        return NULL;
    }
    node->effect = new (FUN_001df978(D_0072F7F0, sizeof(Unk21ACB4), LOC_ActorMultiEffect_cpp_959)) Unk21ACB4();
    FUN_0021acb4(node->effect, play, arg2, objectId, textureIndex, desc, samplerDesc, arg7);
    node->unk_08 = -1;
    node->unk_06 = 18;
    node->unk_04++;
    self->PushUsed(node);
    return node->effect;
}
#endif

#ifdef NON_MATCHING
// About 47 words off: as FUN_005efd54.
Unk21ACB4* FUN_005efe88(Unk5EFD54* self, PlayState* play, s32 arg2, s32 objectId, s32 textureIndex,
                        const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, void* arg7) {
    Unk5EFD54Node* node = self->PopFree();

    if (node == NULL) {
        return NULL;
    }
    node->effect = new (FUN_001df978(D_0072F7F0, sizeof(Unk21ACB4), LOC_ActorMultiEffect_cpp_922)) Unk21ACB4();
    FUN_0021ae2c(node->effect, play, arg2, objectId, textureIndex, desc, samplerDesc, arg7);
    node->unk_08 = -1;
    node->unk_06 = 18;
    node->unk_04++;
    self->PushUsed(node);
    return node->effect;
}
#endif

#ifdef NON_MATCHING
// 14 words off: registers.
bool FUN_0021acb4(Unk21ACB4* self, PlayState* play, s32 arg2, s16 objectId, s32 textureIndex, const Unk79CEC0Desc* desc,
                  Unk1F1EBCDesc* samplerDesc, void* arg7) {
    if (self->unk_27) {
        return false;
    }

    self->unk_0C = arg2;

    Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_ActorMultiEffect_cpp_699);
    self->unk_04 = list != NULL ? FUN_001f592c(list, desc) : list;
    FUN_001f1a94(self->unk_04);

    ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, objectId))->zarInfo;
    Unk63BADC* texture = FUN_001fe7d8(zarInfo, textureIndex);

    self->unk_08 = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_ActorMultiEffect_cpp_712)) Unk1F202C();
    FUN_001f1ebc(self->unk_08, texture->GetUnk4C(), samplerDesc);
    FUN_001f1e90(self->unk_04, 0, (u32)self->unk_08);
    self->unk_00 = FUN_001fd604(FUN_001df8b8(), self->unk_04, arg7, 1);

    self->unk_10 = self->unk_14 = self->unk_18 = 1.0f;
    self->unk_24 = 1;
    self->unk_26 = 1;
    self->unk_1C = self->unk_20 = 1.0f;
    self->unk_28 = self->unk_29 = 0;
    self->unk_2A = 0;
    self->unk_2B = 0;
    self->unk_27 = 1;
    return true;
}
#endif
}
