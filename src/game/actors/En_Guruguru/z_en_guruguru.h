// Guru-Guru, the music box man. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Guruguru/z_en_guruguru.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_GURUGURU_H
#define MM3D_Z_EN_GURUGURU_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnGuruguru;

typedef void (*EnGuruguruActionFunc)(struct EnGuruguru*, PlayState*);

// MM3D's offsets.
typedef struct EnGuruguru {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ SkelJoint jointTable[14]; // GURU_GURU_LIMB_MAX
    /* 0x55C */ SkelJoint morphTable[14];
    /* 0x834 */ FaceAnimations faceAnims; // MM3D's
    /* 0xA24 */ EnGuruguruActionFunc actionFunc;
    /* 0xA28 */ char unk_A28[0x6];
    /* 0xA2E */ s16 headZRotTarget;
    /* 0xA30 */ char unk_A30[0x12];
    /* 0xA42 */ s16 unk266; // mm's name
    /* 0xA44 */ s16 unk268; // mm's name, after its offset there
    /* 0xA46 */ char unk_A46[0x6];
    /* 0xA4C */ u8 unk270; // mm's name
    /* 0xA4D */ char unk_A4D[0x1];
    /* 0xA4E */ s16 unk272; // mm's name
    /* 0xA50 */ s16 textIdIndex;
    /* 0xA52 */ char unk_A52[0x2];
    /* 0xA54 */ ColliderCylinder collider;
    /* 0xAAC */ s16 unk_AAC; // MM3D's: the text id just offered
    /* 0xAAE */ s16 unk_AAE; // MM3D's: the text index just offered
} EnGuruguru;

void FUN_002523c4(EnGuruguru* self, PlayState* play);  // 0x2523C4, mm's EnGuruguru_DoNothing
void FUN_0030c124(EnGuruguru* self);                   // 0x30C124, mm's func_80BC6E10
void func_80BC6F14(EnGuruguru* self, PlayState* play); // 0x56F784
void func_80BC7520(EnGuruguru* self, PlayState* play); // 0x443C00
void func_80BC7440(EnGuruguru* self, PlayState* play); // 0x2C4498
void func_80BC7068(EnGuruguru* self, PlayState* play); // 0x569380

#ifdef __cplusplus
}
#endif

#endif
