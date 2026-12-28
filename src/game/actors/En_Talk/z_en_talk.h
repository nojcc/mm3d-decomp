// An invisible actor that offers talk. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Talk/z_en_talk.h, as far as func_80BDE090 reads it.
#ifndef MM3D_Z_EN_TALK_H
#define MM3D_Z_EN_TALK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTalk;

typedef void (*EnTalkActionFunc)(struct EnTalk*, PlayState*);

typedef struct EnTalk {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnTalkActionFunc actionFunc;
} EnTalk;

void func_80BDE090(EnTalk* self, PlayState* play); // 0x58A648
void func_80BDE058(EnTalk* self, PlayState* play); // 0x585978
void FUN_005676b0(EnTalk* self, PlayState* play);  // 0x5676B0
void FUN_0056ad84(EnTalk* self, PlayState* play);  // 0x56AD84

#ifdef __cplusplus
}
#endif

#endif
