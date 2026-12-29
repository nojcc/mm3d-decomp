/* armcc 5.04 b82 NON_MATCHING. */
/* The makers of twelve effects' draw lists, each made with its texture sampler at the first use; the locations give the
 * effects' files. Their free functions are in free_list_and_model_globals.cpp and free_list_and_model_pairs.cpp.
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063c740.h"
#include "source_locations.h"
#include "unk_79cec0.h"
#include "z3Dobject.h"
#include <new>

extern "C" {

#ifdef NON_MATCHING
// 15 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_00475b00(PlayState* play) {
    if (D_0066C6BC.list == NULL) {
        D_0066C6BC.list =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_bomb2_cpp_309)) Unk79CEC0(&D_0066C6BC.desc);
        FUN_001f1a94(D_0066C6BC.list);

        if (D_0066C6BC.sampler == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066C6BC.sampler =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_bomb2_cpp_322)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_006236A8;

            FUN_001f1ebc(D_0066C6BC.sampler, FUN_001fe7d8(zarInfo, 0x39)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066C6BC.list, 0, (u32)D_0066C6BC.sampler);
    }
    return D_0066C6BC.list;
}
#endif

#ifdef NON_MATCHING
// 15 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_0047661c(PlayState* play) {
    if (D_0066D440.list == NULL) {
        D_0066D440.list =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_g_spk_cpp_200)) Unk79CEC0(&D_0066D440.desc);
        FUN_001f1a94(D_0066D440.list);

        if (D_0066D440.sampler == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066D440.sampler =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_g_spk_cpp_211)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623A78;

            FUN_001f1ebc(D_0066D440.sampler, FUN_001fe7d8(zarInfo, 0x3E)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066D440.list, 0, (u32)D_0066D440.sampler);
    }
    return D_0066D440.list;
}
#endif

#ifdef NON_MATCHING
// About 36 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_00476468(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066D094[index] == NULL) {
        D_0066D094[index] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_extra_cpp_153)) Unk79CEC0(&D_0066D0A4);
        FUN_001f1a94(D_0066D094[index]);

        if (D_0066D098[index] == NULL) {
            ZARInfo* zarInfo =
                &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, OBJECT_YABUSAME_POINT))->zarInfo;

            Unk1F1EBCDesc samplerDesc = D_00623958;

            D_0066D098[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_extra_cpp_174)) Unk1F202C();

            FUN_001f1ebc(D_0066D098[index], FUN_001fe7d8(zarInfo, 0)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066D094[index], 0, (u32)D_0066D098[index]);
    }
    return D_0066D094[index];
}
#endif

#ifdef NON_MATCHING
// 43 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004767ac(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066C0FC[index] != NULL) {
        return D_0066C0FC[index];
    }

    Unk79CEC0* list = (Unk79CEC0*)FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_hahen_cpp_217);

    if (list != NULL) {
        list = FUN_00194bd4(list, &D_0066C104);
    }
    D_0066C0FC[index] = list;
    FUN_001f1a94(D_0066C0FC[index]);

    if (D_0066C100[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066C100[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_hahen_cpp_228)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_00623508;

        FUN_001f1ebc(D_0066C100[index], FUN_001fe7d8(zarInfo, 0x43)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066C0FC[index], 0, (u32)D_0066C100[index]);
    return D_0066C0FC[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_0049a408(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066D1D0[index] != NULL) {
        return D_0066D1D0[index];
    }
    D_0066D1D0[index] =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_g_fire_cpp_160)) Unk79CEC0(&D_0066D1D8);
    FUN_001f1a94(D_0066D1D0[index]);

    if (D_0066D1D4[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066D1D4[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_g_fire_cpp_172)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_006239A0;

        FUN_001f1ebc(D_0066D1D4[index], FUN_001fe7d8(zarInfo, 68)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066D1D0[index], 0, (u32)D_0066D1D4[index]);
    return D_0066D1D0[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_0049a82c(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066E0BC[index] != NULL) {
        return D_0066E0BC[index];
    }
    D_0066E0BC[index] =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_sibuki_cpp_179)) Unk79CEC0(&D_0066E0C4);
    FUN_001f1a94(D_0066E0BC[index]);

    if (D_0066E0C0[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066E0C0[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_sibuki_cpp_190)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_00623EDC;

        FUN_001f1ebc(D_0066E0C0[index], FUN_001fe7d8(zarInfo, 59)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066E0BC[index], 0, (u32)D_0066E0C0[index]);
    return D_0066E0BC[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_0049acb4(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066E218[index] != NULL) {
        return D_0066E218[index];
    }
    D_0066E218[index] =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_stone1_cpp_167)) Unk79CEC0(&D_0066E220);
    FUN_001f1a94(D_0066E218[index]);

    if (D_0066E21C[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066E21C[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_stone1_cpp_179)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_00623F24;

        FUN_001f1ebc(D_0066E21C[index], FUN_001fe7d8(zarInfo, 48)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066E218[index], 0, (u32)D_0066E21C[index]);
    return D_0066E218[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004b50c0(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066CA7C[index] != NULL) {
        return D_0066CA7C[index];
    }
    D_0066CA7C[index] =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_dead_dd_cpp_153)) Unk79CEC0(&D_0066CA84);
    FUN_001f1a94(D_0066CA7C[index]);

    if (D_0066CA80[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066CA80[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_dead_dd_cpp_164)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_00623788;

        FUN_001f1ebc(D_0066CA80[index], FUN_001fe7d8(zarInfo, 52)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066CA7C[index], 0, (u32)D_0066CA80[index]);
    return D_0066CA7C[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004b526c(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066CBB0[index] != NULL) {
        return D_0066CBB0[index];
    }
    D_0066CBB0[index] =
        new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_dead_ds_cpp_141)) Unk79CEC0(&D_0066CBB8);
    FUN_001f1a94(D_0066CBB0[index]);

    if (D_0066CBB4[index] == NULL) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

        D_0066CBB4[index] = new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_dead_ds_cpp_152)) Unk1F202C();

        Unk1F1EBCDesc samplerDesc = D_006237B0;

        FUN_001f1ebc(D_0066CBB4[index], FUN_001fe7d8(zarInfo, 65)->GetUnk4C(), &samplerDesc);
    }
    FUN_001f1e90(D_0066CBB0[index], 0, (u32)D_0066CBB4[index]);
    return D_0066CBB0[index];
}
#endif

#ifdef NON_MATCHING
// About 35 words off: the game copies the sampler's description through float registers. The texture is not
// set when index is not 0, as in the game (0x4D78D8 skips to 0x4D790C).
Unk79CEC0* FUN_004d781c(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066DAE4[index] == NULL) {
        D_0066DAE4[index] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_ice_smoke_cpp_173)) Unk79CEC0(&D_0066DAEC);
        FUN_001f1a94(D_0066DAE4[index]);

        if (D_0066DAE8[index] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066DAE8[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_ice_smoke_cpp_184)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623C4C;
            Unk63BADC* texture;

            if (index == 0) {
                texture = FUN_001fe7d8(zarInfo, 69);
            }

            FUN_001f1ebc(D_0066DAE8[index], texture->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066DAE4[index], 0, (u32)D_0066DAE8[index]);
    }
    return D_0066DAE4[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004d79d4(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066DF74[index] == NULL) {
        D_0066DF74[index] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_ss_lightning_cpp_252)) Unk79CEC0(&D_0066DF7C);
        FUN_001f1a94(D_0066DF74[index]);

        if (D_0066DF78[index] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066DF78[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_ss_lightning_cpp_263)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623E6C;

            FUN_001f1ebc(D_0066DF78[index], FUN_001fe7d8(zarInfo, 64)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066DF74[index], 0, (u32)D_0066DF78[index]);
    }
    return D_0066DF74[index];
}
#endif

#ifdef NON_MATCHING
// 44 words off: the game copies the sampler's description through float registers.
Unk79CEC0* FUN_004f2f98(PlayState* play, s32 arg1, s32 arg2, s32 index) {
    if (D_0066BD5C[index] == NULL) {
        D_0066BD5C[index] =
            new (FUN_001df978(D_0072F7F0, sizeof(Unk79CEC0), LOC_z_eff_en_ice_block_cpp_117)) Unk79CEC0(&D_0066BD64);
        FUN_001f1a94(D_0066BD5C[index]);

        if (D_0066BD60[index] == NULL) {
            ZARInfo* zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;

            D_0066BD60[index] =
                new (FUN_001df978(D_0072F7F0, sizeof(Unk1F202C), LOC_z_eff_en_ice_block_cpp_130)) Unk1F202C();

            Unk1F1EBCDesc samplerDesc = D_00623420;

            FUN_001f1ebc(D_0066BD60[index], FUN_001fe7d8(zarInfo, 70)->GetUnk4C(), &samplerDesc);
        }
        FUN_001f1e90(D_0066BD5C[index], 0, (u32)D_0066BD60[index]);
    }
    return D_0066BD5C[index];
}
#endif
}
