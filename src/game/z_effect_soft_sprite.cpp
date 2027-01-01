/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_effect_soft_sprite.c.
 * EffectSs_LerpU8 as mm's but for the order of the multiply's operands, which MM3D's vmla takes the other way;
 * EffectSs_LerpInv as mm's but for an (s16) on the sum, which keeps the zero case from sharing its sign extension.
 * FUN_001d8e78 (0x1D8E78) is mm's EffectSs_Delete with MM3D's lists: an entry that has a model and is not told to free
 * it (arg1 0) goes to the list at D_0079633C, any other frees its model and goes to the list at D_007962C0.
 * EffectSs_Reset as mm's but that MM3D's leaves gfx and clears unk_60, unk_64 and unk_6C. */
#include "global.h"

extern "C" {

// Takes an entry out of the list it is in.
static inline void EffectSs_Unlink(EffectSs* effectSs) {
    effectSs->prev->next = effectSs->next;
    effectSs->next->prev = effectSs->prev;
}

// Puts an entry at the front of a list.
static inline void EffectSs_Link(EffectSs* effectSs, EffectSs* list) {
    effectSs->prev = list;
    effectSs->next = list->next;
    list->next->prev = effectSs;
    list->next = effectSs;
}

static inline void EffectSs_Reset(EffectSs* effectSs) {
    u32 i;

    effectSs->type = EFFECT_SS_MAX;
    effectSs->accel.x = effectSs->accel.y = effectSs->accel.z = 0;
    effectSs->velocity.x = effectSs->velocity.y = effectSs->velocity.z = 0;
    effectSs->vec.x = effectSs->vec.y = effectSs->vec.z = 0;
    effectSs->pos.x = effectSs->pos.y = effectSs->pos.z = 0;
    effectSs->life = -1;
    effectSs->flags = 0;
    effectSs->priority = 128;
    effectSs->draw = NULL;
    effectSs->update = NULL;
    effectSs->actor = NULL;

    for (i = 0; i < ARRAY_COUNT(effectSs->regs); i++) {
        effectSs->regs[i] = 0;
    }

    effectSs->unk_60 = NULL;
    effectSs->unk_64 = NULL;
    effectSs->unk_6C = 0;
}

s32 FUN_001d8e78(EffectSs* effectSs, s32 arg1) {
    if (effectSs->flags & 2) {
        AudioSfx_StopByPos(&effectSs->pos);
    }

    if (effectSs->flags & 4) {
        AudioSfx_StopByPos(&effectSs->vec);
    }

    if (effectSs->unk_68 == NULL || arg1 != 0) {
        EffectSs_Reset(effectSs);

        Model* model = effectSs->unk_68;

        if (model != NULL) {
            FUN_001ee4b4(FUN_001f19e8(), model);
        }
        effectSs->unk_68 = NULL;

        EffectSs_Unlink(effectSs);
        EffectSs_Link(effectSs, &D_007962C0);
        return 1;
    }

    EffectSs_Reset(effectSs);

    EffectSs_Unlink(effectSs);
    EffectSs_Link(effectSs, &D_0079633C);
    return 0;
}

u8 EffectSs_LerpU8(u8 a, u8 b, f32 weight) {
    return ((f32)b - (f32)a) * weight + a;
}

s16 EffectSs_LerpInv(s16 a, s16 b, s32 weightInv) {
    s16 ret = (weightInv == 0) ? b : (s16)(a + (s32)((b - a) / (f32)weightInv));

    return ret;
}
}
