// The element class of the array at 0x79CEC0 (0x204 bytes each, destroyed by FUN_00241c94 through FUN_00100394): a list
// of draw commands and the description it is made from. No assert string names the file and no zeldaret counterpart, so
// the names are placeholders.
#ifndef MM3D_UNK_79CEC0_H
#define MM3D_UNK_79CEC0_H

#include "global.h"

// One of the description's six 8-byte entries, which FUN_005e1a20 fills.
typedef struct Unk79CEC0Entry {
    /* 0x0 */ u8 unk_0;
    /* 0x1 */ u8 unk_1;
    /* 0x2 */ s16 unk_2;
    /* 0x4 */ f32 unk_4;
} Unk79CEC0Entry; // size = 0x8

// The description, as far as its setters write it. FUN_005e17f8 fills it with defaults.
typedef struct Unk79CEC0Desc {
    void SetFlag(u32 flag, s32 on) {
        if (on) {
            flags |= flag;
        } else {
            flags &= ~flag;
        }
    }
    /* 0x000 */ const void* entries;
    /* 0x004 */ char unk_004[0x8];
    /* 0x00C */ s32 entryCount;
    /* 0x010 */ const u16* indices;
    /* 0x014 */ s32 indexCount;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ u32 flags;
    /* 0x020 */ s16 unk_020;
    /* 0x022 */ s16 unk_022;
    /* 0x024 */ char unk_024[0xF8];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ char unk_120[0x14];
    /* 0x134 */ s16 unk_134;
    /* 0x136 */ s16 unk_136;
    /* 0x138 */ u8 unk_138;
    /* 0x139 */ char unk_139[0x3];
    /* 0x13C */ u16 unk_13C;
    /* 0x13E */ char unk_13E[0x2];
    /* 0x140 */ s16 unk_140;
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144;
    /* 0x145 */ u8 unk_145;
    /* 0x146 */ u8 unk_146;
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ Unk79CEC0Entry unk_148[6];
    /* 0x178 */ char unk_178[0x14];
    /* 0x18C */ void* unk_18C[16];
} Unk79CEC0Desc; // size = 0x1CC

class Unk79CEC0 {
  public:
    Unk79CEC0();                          // 0x1407C0
    Unk79CEC0(const Unk79CEC0Desc* desc); // 0x20AE8C
    ~Unk79CEC0();                         // 0x1C4514
    void FUN_001c449c();

    /* 0x000 */ Unk79CEC0Desc* unk_000; // the description in use: its own copy
    /* 0x004 */ Unk79CEC0Desc unk_004;
    /* 0x1D0 */ char unk_1D0[0x10];
    /* 0x1E0 */ u32 unk_1E0[4]; // FUN_001f1e90 stores one by its index
    /* 0x1F0 */ void* unk_1F0;
    /* 0x1F4 */ void* unk_1F4;
    /* 0x1F8 */ void* unk_1F8;
    /* 0x1FC */ void* unk_1FC;
    /* 0x200 */ char unk_200[0x4];
}; // size = 0x204

// The texture sampler's description, as FUN_001f1ebc reads it.
typedef struct Unk1F1EBCDesc {
    /* 0x00 */ u32 unk_00[4]; // filters and wraps
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18[4]; // the border color
} Unk1F1EBCDesc;              // size = 0x28

extern "C" {
extern const Unk1F1EBCDesc D_0062546C; // FUN_0014f0b4's texture samplers (z_fbdemo_wipe3.cpp)
extern const Unk79CEC0Desc D_0066E664; // z_eff_tire_mark.cpp's draw list
extern struct Unk1F202C* D_0066E36C;   // its texture sampler, which FUN_004feea8 makes
extern u16 D_0066E370[63 * 6];         // its indices: two triangles between neighbouring elements
// The draw lists and texture samplers of effects, by a type that is always 0, then the lists' descriptions.
extern class Unk79CEC0* D_0066BD5C[1]; // z_eff_en_ice_block.cpp's
extern struct Unk1F202C* D_0066BD60[1];
extern class Unk79CEC0* D_0066C0FC[1]; // z_eff_hahen.cpp's
extern struct Unk1F202C* D_0066C100[1];
extern class Unk79CEC0* D_0066CA7C[1]; // z_eff_ss_dead_dd.cpp's
extern struct Unk1F202C* D_0066CA80[1];
extern class Unk79CEC0* D_0066CBB0[1]; // z_eff_ss_dead_ds.cpp's
extern struct Unk1F202C* D_0066CBB4[1];
extern class Unk79CEC0* D_0066D094[1]; // z_eff_ss_extra.cpp's
extern struct Unk1F202C* D_0066D098[1];
extern class Unk79CEC0* D_0066D1D0[1]; // z_eff_ss_g_fire.cpp's
extern struct Unk1F202C* D_0066D1D4[1];
extern class Unk79CEC0* D_0066DAE4[1]; // z_eff_ss_ice_smoke.cpp's
extern struct Unk1F202C* D_0066DAE8[1];
extern class Unk79CEC0* D_0066DF74[1]; // z_eff_ss_lightning.cpp's
extern struct Unk1F202C* D_0066DF78[1];
extern class Unk79CEC0* D_0066E0BC[1]; // z_eff_ss_sibuki.cpp's
extern struct Unk1F202C* D_0066E0C0[1];
extern class Unk79CEC0* D_0066E218[1]; // z_eff_ss_stone1.cpp's
extern struct Unk1F202C* D_0066E21C[1];
extern const Unk79CEC0Desc D_0066C104;
extern const Unk79CEC0Desc D_0066C818;
extern const Unk79CEC0Desc D_0066C950;
extern const Unk79CEC0Desc D_0066CA84;
extern const Unk79CEC0Desc D_0066CBB8;
extern const Unk79CEC0Desc D_0066D0A4;
extern const Unk79CEC0Desc D_0066D1D8;
extern const Unk79CEC0Desc D_0066D314;
extern const Unk79CEC0Desc D_0066E0C4;
extern const Unk79CEC0Desc D_0066E220;
extern const Unk79CEC0Desc D_0066BD64;
extern const Unk79CEC0Desc D_0066DAEC;
extern const Unk79CEC0Desc D_0066DF7C;
extern const Unk79CEC0Desc D_006501A0; // MultiTorchModelContainer.cpp's
extern Unk79CEC0Desc D_00675348;       // FUN_004f9854's two
extern Unk79CEC0Desc D_00675460;
// The descriptions of the draw lists that are static in src/game/unsorted/free_lists_and_models_*.cpp, by several
// types.
extern const Unk79CEC0Desc D_0066BEA0;
extern const Unk79CEC0Desc D_0066CD04;
extern const Unk79CEC0Desc D_0066CE3C;
extern const Unk79CEC0Desc D_0066CF54;
extern const Unk79CEC0Desc D_0066D584;
extern const Unk79CEC0Desc D_0066D69C;
extern const Unk79CEC0Desc D_0066D7E0;
extern const Unk79CEC0Desc D_0066D8F8;
extern const Unk79CEC0Desc D_0066DC18;
extern const Unk79CEC0Desc D_0066DD30;
extern const Unk79CEC0Desc D_0066DE48;
// z_eff_ss_bomb2.cpp's draw list and texture sampler, then the list's description.
struct Unk66C6BCStatics {
    /* 0x00 */ class Unk79CEC0* list;
    /* 0x04 */ struct Unk1F202C* sampler;
    /* 0x08 */ char unk_08[0xC];
    /* 0x14 */ Unk79CEC0Desc desc;
};
extern struct Unk66C6BCStatics D_0066C6BC;
// The same of z_eff_ss_g_spk.cpp.
struct Unk66D440Statics {
    /* 0x00 */ class Unk79CEC0* list;
    /* 0x04 */ struct Unk1F202C* sampler;
    /* 0x08 */ Unk79CEC0Desc desc;
};
extern struct Unk66D440Statics D_0066D440;
// Texture samplers' descriptions, one for each effect.
extern const Unk1F1EBCDesc D_00623508;
extern const Unk1F1EBCDesc D_006236A8;
extern const Unk1F1EBCDesc D_006236F0;
extern const Unk1F1EBCDesc D_00623760;
extern const Unk1F1EBCDesc D_00623788;
extern const Unk1F1EBCDesc D_006237B0;
extern const Unk1F1EBCDesc D_00623958;
extern const Unk1F1EBCDesc D_006239A0;
extern const Unk1F1EBCDesc D_00623A08;
extern const Unk1F1EBCDesc D_00623A78;
extern const Unk1F1EBCDesc D_00623EDC;
extern const Unk1F1EBCDesc D_00623F24;
extern const Unk1F1EBCDesc D_00623420;
extern const Unk1F1EBCDesc D_00623468;
extern const Unk1F1EBCDesc D_006237F8;
extern const Unk1F1EBCDesc D_00623840;
extern const Unk1F1EBCDesc D_00623B18;
extern const Unk1F1EBCDesc D_00623C4C;
extern const Unk1F1EBCDesc D_00623E6C;
extern const Unk1F1EBCDesc D_00623F4C;
extern const Unk1F1EBCDesc D_00623B98; // z_eff_ss_hitmark.cpp's
extern const Unk1F1EBCDesc D_00623DFC; // z_eff_ss_kirakira.cpp's
// The textures of z_eff_ss_hitmark.cpp's samplers, which FUN_004c985c copies whole.
typedef struct Unk4C985CTextures {
    /* 0x00 */ s32 index[10];
} Unk4C985CTextures; // size = 0x28
extern const Unk4C985CTextures D_00623BC0;
extern const Unk1F1EBCDesc D_0061D76C[3]; // MultiTorchModelContainer.cpp's, by texture
extern const Unk1F1EBCDesc D_006233A0;    // z_eff_blure.cpp's
extern const Unk1F1EBCDesc D_00623598;    // z_eff_shield_particle.cpp's
extern const Unk1F1EBCDesc D_006235C0;    // z_eff_spark.cpp's
extern const Unk1F1EBCDesc D_00623608;    // z_eff_ss_blast.cpp's
extern const Unk1F1EBCDesc D_00626190;
extern const f32 D_00626150[];
void FUN_001f1ebc(struct Unk1F202C* self, void* texture, const Unk1F1EBCDesc* desc); // 0x1F1EBC
Unk79CEC0* FUN_0017db0c(Unk79CEC0* self, const Unk79CEC0Desc* desc);                 // 0x17DB0C
void FUN_001f20c4(Unk79CEC0Desc* self, s32 arg1);                                    // 0x1F20C4: fills it
void FUN_001f2264(Unk79CEC0Desc* self, s32 on);                      // 0x1F2264: clears flags bit 3 when on
void FUN_001f227c(Unk79CEC0Desc* self, s32 on);                      // 0x1F227C: clears flags bit 4 when on
void FUN_001f19f8(Unk79CEC0Desc* self, s32 arg1);                    // 0x1F19F8
Unk79CEC0* FUN_00194bd4(Unk79CEC0* self, const Unk79CEC0Desc* desc); // 0x194BD4: readies an empty list
Unk79CEC0* FUN_001f592c(Unk79CEC0* self, const Unk79CEC0Desc* desc); // 0x1F592C
void FUN_001f1e90(Unk79CEC0* self, s32 index, u32 value);            // 0x1F1E90
void FUN_003002fc(Unk79CEC0Desc* self);                              // 0x3002FC: clears it
void FUN_005e1a14(Unk79CEC0Desc* self, s32 index, void* value);      // 0x5E1A14
void FUN_005e1ad8(Unk79CEC0Desc* self, u16 value);                   // 0x5E1AD8
}

#endif
