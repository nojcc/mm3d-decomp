// The class whose vtable address point is 0x63B238 (header at 0x63B230): slot 0 is 0x130EC0, slot 2 (0x5D1E38) passes
// its arguments on to FUN_005d20cc with two zeros between them. It is SeqPlayerMgr's member at +0x3B4: it starts the
// archive's sounds, and has the pools that the players and their loading tasks come from. No assert string names it, so
// the names are placeholders.
#ifndef MM3D_SOUND_UNK_63B238_H
#define MM3D_SOUND_UNK_63B238_H

#include "sound/player.h"
#include "sound/unk_63b344.h"
#include "unk_165438.h"
#include "unk_60b690.h"

struct Unk63B238;

// Stands for an object that FUN_0060d2f8 has no use for: its constructor and destructor did nothing, so the linker
// removed the calls (symbols/removed.csv).
struct Unk5D35E4Local {
    Unk5D35E4Local();
    ~Unk5D35E4Local();

    /* 0x0 */ u32 unk_0;
};

// What starts a voice's sequence (vtable address point 0x63B224).
struct Unk63B224 {
    virtual void vfunc_00(); // [0] 0
    virtual void vfunc_04(); // [1] 0
    // [2] 0x5D35E4: starts one of the voice's banks, when there is an archive
    virtual s32 vfunc_08(Unk1B5E04* voice, s32 index, void* arg);

    /* 0x4 */ Unk63B238* owner;
}; // size = 0x8

struct Unk63B238 {
    Unk63B238();          // 0x130D5C
    virtual ~Unk63B238(); // [0] 0x130EC0, [1] 0 (--vfe removed the deleting one)
    // [2] 0x5D1E38: starts sound id into the handle
    virtual Unk165438Result vfunc_08(SeqPlayerHandle* handle, s32 id, s32 arg3, Unk165438Info* info);

    // 3972 bytes; unread.
    s32 FUN_005d20cc(SeqPlayerHandle* handle, s32 id, void* arg3, struct Unk63B07C* arg4, s32 arg5,
                     Unk165438Info* info); // 0x5D20CC

    bool FUN_0017c58c(u8** memory, u8* end, u32 size); // 0x17C58C: gives each player size bytes for its caller

    /* 0x004 */ Unk60B690* unk_004;
    /* 0x008 */ Unk63B224 unk_008;
    /* 0x010 */ char unk_010[0x10];
    /* 0x020 */ Unk193F34Owner sequencePlayers;
    /* 0x040 */ Unk63B35C sequenceTasks;
    /* 0x06C */ Unk193F34Owner wavePlayers;
    /* 0x08C */ Unk63B344 waveTasks;
    /* 0x0B8 */ Unk193F34Owner streamPlayers;
    /* 0x0D8 */ char unk_0D8[0x34];
    /* 0x10C */ u32 unk_10C; // the size of what FUN_0017c58c gave each player
    /* 0x110 */ char unk_110[0x8];
}; // size = 0x118

extern "C" {
// 0x60D2F8: gets a channel for one of a bank's sounds and starts it
s32 FUN_0060d2f8(Unk5D35E4Local* self, Unk5D5420* bank, Unk5D5E84* waves, void* arg);
}

#endif
