/* armcc 5.04 b82 NON_MATCHING. */
/* Unk63C018's constructor (0x5EE0CC): cuts a skeleton's tables from one block and fills them from the file's joints.
 * Written from the game's code. */
#include "grezzo/anim_player_factories.h"
#include "global.h"
#include "z3Dmath.h"

#ifdef NON_MATCHING
// About 73 words off.
// The constructor's argument, as far as it reads it.
typedef struct Unk5EE0CCArg {
    /* 0x00 */ char unk_00[0x24];
    /* 0x24 */ Unk63C018File* file;
} Unk5EE0CCArg;

Unk63C018::Unk63C018(void* arg) : unk_04(1), unk_08(arg), file(((Unk5EE0CCArg*)arg)->file), limbCallback(NULL) {
    s32 count = file->header->jointCount;
    s32 size = count * (sizeof(Unk63C018Pose) + 4 * sizeof(MtxF) + sizeof(Vec3f));
    s32 i;

    arena.Init(FUN_001ccdb4()->Alloc(size), size);
    poses = arena.Alloc<Unk63C018Pose>(count);
    unk_10 = arena.Alloc<MtxF>(count);
    unk_18 = arena.Alloc<MtxF>(count);
    jointMtxs = arena.Alloc<MtxF>(count);
    unk_20 = arena.Alloc<Vec3f>(count);
    unk_24 = arena.Alloc<MtxF>(count);

    for (i = 0; i < count; i++) {
        FUN_00610174(Unk63C018JointRef(file, i), &unk_18[i]);
    }

    for (i = 0; i < file->header->jointCount; i++) {
        FUN_00229fdc(Unk63C018JointRef(file, i), &poses[i].unk_00, &poses[i].unk_0C, &poses[i].unk_18);
    }

    Mtx34 mtx(Mtx34::Identity());

    vfunc_08(&mtx);

    for (i = 0; i < count; i++) {
        FUN_001e0064(&unk_10[i], &jointMtxs[i]);
        Vec3f_Set(&unk_20[i], 1.0f, 1.0f, 1.0f);
    }
}
#endif
