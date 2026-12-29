/* armcc 5.04 b82 matched TU. */
/* FUN_001380f4 (0x1380F4): once the sound manager is done, asks for the scene's info file and its archive.
 * FUN_00138420 (0x138420): once those are read, sets the environment up. Written from the game's code.
 * Play_InitEnvironment is mm's (zeldaret/mm, CC0-1.0, commit c632c7afa7c1, src/code/z_play.c), inlined: the skybox's
 * number is read before the first call (0x138450). MM3D asks for the environment's file before the skybox's (0x138464,
 * 0x138488), the skybox's call gets whether the scene is upside down and not the number (0x13846C), and FUN_0017e63c is
 * called unless the number is 1 (0x13848C). */
#include "global.h"
#include "z3Daudio.h"

static inline void Play_InitEnvironment(PlayState* play, s16 skyboxId) {
    FUN_0014efe4(&play->unk_CB1C, play, play->unk_86B0, 0);
    FUN_0014de64(&play->unk_CB1C, &play->skyboxCtx, Environment_IsSceneUpsideDown(play));
    if (skyboxId != 1) {
        FUN_0017e63c(0);
    }
}

extern "C" {

s32 FUN_001380f4(PlayState* play) {
    SceneTableEntry* scene;

    if (!FUN_0015a3dc(&SfxPlayMgr::Get())) {
        return 1;
    }

    scene = play->loadedScene;
    FUN_00167bf0(&play->unk_CB1C, scene->infoPath, play->sceneNum | 0x10000000, FUN_0014f3e4, play);
    FUN_00167bf0(&play->unk_CB1C, scene->archivePath, play->sceneNum | 0x20000000, FUN_0014f3fc, play);
    return 3;
}

s32 FUN_00138420(PlayState* play) {
    if (play->unk_CB1C.count > 0) {
        return 1;
    }

    FUN_0014f0b4(play);
    Play_InitEnvironment(play, play->skyboxId);
    return 3;
}
}
