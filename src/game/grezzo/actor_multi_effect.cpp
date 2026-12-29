/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005efd54 (0x5EFD54) and FUN_005efe88 (0x5EFE88), of ActorMultiEffect.cpp, which the location records of their
 * allocations name: each takes a node of the pool, makes it an effect and sets the effect up, one with FUN_0021acb4 and
 * the other with FUN_0021ae2c. Written from the game's code. */
#include "unk_actor_multi_effect.h"
#include "source_locations.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// About 47 words off: the game keeps the constructor's 0 and 1 in other registers.
Unk21ACB4* FUN_005efd54(Unk5EFD54* self, PlayState* play, s32 arg2, s32 objectId, s32 textureIndex,
                        const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, s32 arg7) {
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
                        const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, s32 arg7) {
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
}
