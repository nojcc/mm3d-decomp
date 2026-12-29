/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_004f8e8c (0x4F8E8C): makes the texture's sampler, the two draw lists and the two drawers of the particles,
 * coloured by the actor's kind. Written from the game's code; mm draws them without any setup. */
#include <new>
#include "game/actors/Demo_Kankyo/z_demo_kankyo.h"
#include "grezzo/class_0063badc.h"
#include "unk_168600.h"

extern "C" {

#ifdef NON_MATCHING
// About 71 words off.
static const Unk1F1EBCDesc sSamplerDesc = {
    { 0x2601, 0x2601, 0x812F, 0x812F },
    0,
    0.0f,
    { 0.0f, 0.0f, 0.0f, 1.0f },
};

void FUN_004f8e8c(DemoKankyo* self, PlayState* play) {
    ZARInfo* zarInfo = (ZARInfo*)FUN_0048e800(&self->actor, play);
    Color_RGBAf color;
    s32 quadCounts[3] = { 32, 32, 32 };
    s32 i;

    if (self->actor.params != 1) {
        D_0066894C.entryCount = quadCounts[self->actor.params] * 4;
        D_0066894C.indexCount = quadCounts[self->actor.params] * 6;
    } else {
        D_00668A64.entryCount = quadCounts[self->actor.params] * 4;
        D_00668A64.indexCount = quadCounts[self->actor.params] * 6;
    }

    s32 textureIndices[3] = { 0x51, 1, 0x20 };
    Unk63BADC* texture = FUN_001fe7d8(zarInfo, textureIndices[self->actor.params]);

    self->unk_1704 = new (FUN_001ccdb4()->Alloc(sizeof(Unk1F202C))) Unk1F202C();
    FUN_001f1ebc(self->unk_1704, texture->GetUnk4C(), &sSamplerDesc);

    for (i = 0; i < 2; i++) {
        void* buf = FUN_001ccdb4()->Alloc(sizeof(Unk79CEC0));

        if (self->actor.params != 1) {
            self->unk_1708[i] = new (buf) Unk79CEC0(&D_0066894C);
        } else {
            self->unk_1708[i] = new (buf) Unk79CEC0(&D_00668A64);
        }
        FUN_001f1a94(self->unk_1708[i]);
        FUN_001f1e90(self->unk_1708[i], 0, (u32)self->unk_1704);
        self->unk_1710[i] = FUN_00167030(FUN_001df8b8(), self->unk_1708[i], (s32)self->actor.unk_17C, 1);

        switch (self->actor.params) {
            case 0:
                if (i == 0) {
                    SetColor(&color, 250 * (1.0f / 255.0f), 180 * (1.0f / 255.0f), 0.0f, 0.0f);
                } else {
                    SetColor(&color, 0.0f, 100 * (1.0f / 255.0f), 1.0f, 0.0f);
                }
                break;

            case 1:
            case 2:
                if (i == 0) {
                    SetColor(&color, 230 * (1.0f / 255.0f), 230 * (1.0f / 255.0f), 30 * (1.0f / 255.0f), 0.0f);
                } else {
                    SetColor(&color, 200 * (1.0f / 255.0f), 200 * (1.0f / 255.0f), 30 * (1.0f / 255.0f), 0.0f);
                }
                break;
        }

        if (self->actor.params == 1) {
            Color_RGBAf color2;

            SetColor(&color2, 0.0f, 0.0f, 0.0f, 1.0f);
            FUN_0020af68(self->unk_1710[i], 5, &color2);
        } else {
            FUN_0020af68(self->unk_1710[i], 1, &color);
        }
    }
}
#endif
}
