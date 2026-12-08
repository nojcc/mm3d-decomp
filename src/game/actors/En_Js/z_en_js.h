// The Moon's children actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Js/z_en_js.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_JS_H
#define MM3D_Z_EN_JS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJs;

typedef void (*EnJsActionFunc)(struct EnJs*, PlayState*);

// MM3D's skeleton animations are indices; mm's gMoonChildStandingAnim is the fifth.
#define ENJS_ANIM_STANDING ((struct AnimationHeader*)4)

#define ENJS_GET_TYPE(thisx) ((thisx)->params & 0xF)

// MM3D's skeleton and the byte its standing loop clears, addressed together from the skeleton.
typedef struct EnJsSkeleton {
    /* 0x00 */ SkelAnime skelAnime;
    /* 0x88 */ char unk_88[0x1];
    /* 0x89 */ u8 unk_89; // cleared when the standing loop starts again (MM3D only)
} EnJsSkeleton;

typedef struct EnJs {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ EnJsSkeleton skeleton;
    /* 0x288 */ ColliderCylinder collider;
    /* 0x2E0 */ char unk_2E0[0x6FA];
    /* 0x9DA */ s16 csIdList[2];
    /* 0x9DE */ s16 csIdIndex;
    /* 0x9E0 */ EnJsActionFunc actionFunc;
} EnJs;

s32 func_80968E38(s32 arg0);                     // 0x2F20C4
s32 func_809692A8(s32 arg0);                     // 0x521D8C
void func_8096A38C(EnJs* self, PlayState* play); // 0x30F9A0
void func_8096A1E8(EnJs* self, PlayState* play); // 0x2AC0B8

#ifdef __cplusplus
}
#endif

#endif
