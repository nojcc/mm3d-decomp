/* armcc 5.04 b82 matched TU. */
/* FUN_0014f3e4 (0x14F3E4) and FUN_0014f3fc (0x14F3FC): what FUN_001380f4 has called once the scene's info file and its
 * archive are read: each stores the file's address in the play state and its size in the scene's table entry. Written
 * from the game's code. */
#include "z3Dplay.h"
#include "global.h"

extern "C" {

void FUN_0014f3e4(void* data, u32 size, void* arg) {
    PlayState* play = (PlayState*)arg;
    SceneTableEntry* scene = play->loadedScene;

    play->sceneSegment = data;
    scene->infoSize = size;
}

void FUN_0014f3fc(void* data, u32 size, void* arg) {
    PlayState* play = (PlayState*)arg;
    SceneTableEntry* scene = play->loadedScene;

    play->unk_0158 = data;
    scene->archiveSize = size;
}
}
