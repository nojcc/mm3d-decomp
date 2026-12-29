// The Dodongo. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DODONGO_H
#define MM3D_Z_EN_DODONGO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// mm's object_dodongo animations, as MM3D's indices into the skeleton's animation list.
#define object_dodongo_Anim_004C20 ((struct AnimationHeader*)0)
#define object_dodongo_Anim_008B1C ((struct AnimationHeader*)2)
#define object_dodongo_Anim_0028F0 ((struct AnimationHeader*)4)
#define object_dodongo_Anim_003B14 ((struct AnimationHeader*)8)
#define object_dodongo_Anim_0042C4 ((struct AnimationHeader*)9)
#define object_dodongo_Anim_0013C4 ((struct AnimationHeader*)10)

typedef enum DodongoBodyPart {
    /* 0 */ DODONGO_BODYPART_0,
    /* 1 */ DODONGO_BODYPART_1,
    /* 2 */ DODONGO_BODYPART_2,
    /* 3 */ DODONGO_BODYPART_3,
    /* 4 */ DODONGO_BODYPART_4,
    /* 5 */ DODONGO_BODYPART_5,
    /* 6 */ DODONGO_BODYPART_6,
    /* 7 */ DODONGO_BODYPART_7,
    /* 8 */ DODONGO_BODYPART_8,
    /* 9 */ DODONGO_BODYPART_MAX
} DodongoBodyPart;

struct EnDodongo;

typedef void (*EnDodongoActionFunc)(struct EnDodongo*, PlayState*);

// From actionFunc on, mm's fields 0x6D8 bytes later.
typedef struct EnDodongo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x750];
    /* 0x9D4 */ EnDodongoActionFunc actionFunc;
    /* 0x9D8 */ u8 drawDmgEffType;
    /* 0x9DA */ s16 timer;
    /* 0x9DC */ s16 unk_304;
    /* 0x9DE */ s16 unk_306;
    /* 0x9E0 */ Vec3f unk_308;
    /* 0x9EC */ Vec3f unk_314;
    /* 0x9F8 */ Vec3f unk_320;
    /* 0xA04 */ Color_RGBA8 unk_32C;
    /* 0xA08 */ Color_RGBA8 unk_330;
    /* 0xA0C */ f32 unk_334;
    /* 0xA10 */ s32 unk_338;
    /* 0xA14 */ f32 drawDmgEffAlpha;
    /* 0xA18 */ f32 drawDmgEffScale;
    /* 0xA1C */ f32 drawDmgEffFrozenSteamScale;
    /* 0xA20 */ Vec3f bodyPartsPos[DODONGO_BODYPART_MAX];
    /* 0xA8C */ ColliderJntSph collider1;
    /* 0xAAC */ ColliderJntSphElement collider1Elements[10];
    /* 0xDCC */ ColliderJntSph collider2;
    /* 0xDEC */ ColliderJntSphElement collider2Elements[3];
    /* 0xEDC */ ColliderJntSph collider3;
    /* 0xEFC */ ColliderJntSphElement collider3Elements[3];
} EnDodongo;

void func_80876DC4(EnDodongo* self, PlayState* play);  // 0x3745D8
void func_80877500(EnDodongo* self, PlayState* play);  // 0x560324
void func_8087784C(EnDodongo* self, PlayState* play);  // 0x55868C
void func_80878424(EnDodongo* self, PlayState* play);  // 0x272EE8
void func_80876B08(EnDodongo* self, PlayState* play);  // 0x46B570
void func_80877424(EnDodongo* self, PlayState* play);  // 0x56EBCC
void func_808785B0(EnDodongo* self, PlayState* play);  // 0x5657E4
void func_808786C8(EnDodongo* self, PlayState* play);  // 0x278F88
void func_808787B0(EnDodongo* self, PlayState* play);  // 0x554E58
void EnDodongo_Destroy(Actor* thisx, PlayState* play); // 0x3F9010
void func_808773C4(EnDodongo* self);                   // 0x30BE44
void func_80877D90(EnDodongo* self, PlayState* play);  // 0x2FBEC0

static inline void func_80877494(EnDodongo* self) {
    Animation_MorphToLoop(&self->skelAnime, object_dodongo_Anim_008B1C, -4.0f);
    self->actor.speed = self->unk_334 * 1.5f;
    self->timer = FUN_001f7488(50, 70);
    self->actionFunc = func_80877500;
}

#ifdef __cplusplus
}
#endif

#endif
