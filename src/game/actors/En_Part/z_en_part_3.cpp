/* armcc 5.04 b82 NON_MATCHING. */
/* EnPart_Init, by its place in the actor's profile (0x6801F8). mm's is empty; MM3D's sets up the skeleton of the model
 * that params chooses (0x363F88) and allocates a piece for each of its bones (z_en_part.cpp(356), 0x363FA0). */
#include "grezzo/class_0063ba7c.h"
#include "global.h"
#include "game/actors/En_Part/z_en_part.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
// About 16 words off: the order of the arguments of FUN_0046bf14 (0x363F50 to 0x363F7C).
void EnPart_Init(Actor* thisx, PlayState* play) {
    EnPart* self = (EnPart*)thisx;
    ZARInfo* zarInfo = (ZARInfo*)FUN_0048e800(&self->actor, play);
    Unk63BA7C* cmb = (Unk63BA7C*)ZARInfo_GetCMBByIndex(zarInfo, self->actor.params, 1);

    self->unk_288 = cmb->unk_24->chunk->boneCount;
    FUN_0046bf14(zarInfo, play, &self->skelAnime, cmb, self->actor.unk_17C, NULL, NULL, NULL, self->unk_288);
    self->unk_1F8 = (EnPartPiece*)FUN_001df978(D_0072F7F0, self->unk_288 * sizeof(EnPartPiece), LOC_z_en_part_cpp_356);
    memset(self->unk_1F8, 0, self->unk_288 * sizeof(EnPartPiece));
}
#endif
}
