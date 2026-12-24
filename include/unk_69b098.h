// The scene configurations' functions at 0x69B098, by PlayState.sceneConfig; mm's sSceneDrawConfigs has the draw one.
#ifndef MM3D_UNK_69B098_H
#define MM3D_UNK_69B098_H

#include "global.h"

struct Unk16EB0C;
struct Unk16EB0CArg;

typedef struct Unk69B098 {
    /* 0x0 */ void* unk_0;
    /* 0x4 */ void (*update)(struct PlayState* play, void* room, s32 isCurrent);
    /* 0x8 */ void (*draw)(struct PlayState* play, void* room, s32 isCurrent);
    /* 0xC */ void (*unk_C)(struct Unk16EB0C* self, struct Unk16EB0CArg* arg); // called by FUN_0016eb0c
} Unk69B098;                                                                   // size = 0x10

#ifdef __cplusplus
extern "C" {
#endif

extern Unk69B098 D_0069B098[];

#ifdef __cplusplus
}
#endif

#endif
