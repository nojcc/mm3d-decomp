// An actor whose type is not known, as far as its draws (FUN_004d9dac) and their limbs (FUN_004c31c4) read it.
#ifndef MM3D_UNK_4D9DAC_H
#define MM3D_UNK_4D9DAC_H

#include "global.h"

typedef struct Unk4D9DACHead {
    /* 0x00 */ char unk_00[0xF];
    /* 0x0F */ s8 eyeIndex;
    /* 0x10 */ char unk_10[0xF];
    /* 0x1F */ s8 mouthIndex;
    /* 0x20 */ Vec3s rot;
    /* 0x26 */ char unk_26[0xE];
    /* 0x34 */ f32 scale;
    /* 0x38 */ char unk_38[0x8];
    /* 0x40 */ s16 unk_40;
} Unk4D9DACHead;

typedef struct Unk4D9DAC {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xA28];
    /* 0xCB0 */ FaceAnimations faceAnims;
    /* 0xEA0 */ char unk_EA0[0x94];
    /* 0xF34 */ Unk4D9DACHead head;
} Unk4D9DAC;

#endif
