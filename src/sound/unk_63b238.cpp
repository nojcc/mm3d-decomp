/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B238 (include/sound/unk_63b238.h): slot 2, and FUN_0017c58c (0x17C58C), which gives every
 * player of its three pools a block for its caller, one after another in the memory it is given, and says whether they
 * fit. Slot 0 is not defined here, so this file does not emit the vtable. No assert string names the file, so the name
 * is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "sound/unk_63b238.h"

Unk165438Result Unk63B238::vfunc_08(SeqPlayerHandle* handle, s32 id, s32 arg3, Unk165438Info* info) {
    Unk165438Result result;

    result.unk_0 = FUN_005d20cc(handle, id, NULL, NULL, arg3, info);
    return result;
}

typedef SoundList<Unk193F34, 0xF4> PlayerList;

static inline u32 Align(u32 size, u32 alignment) {
    return (size + alignment - 1) & ~(alignment - 1);
}

static inline PlayerList::Iterator Begin(PlayerList& players) {
    return PlayerList::Iterator(players.list.head.next);
}

static inline PlayerList::Iterator End(PlayerList& players) {
    return PlayerList::Iterator(&players.list.head);
}

bool Unk63B238::FUN_0017c58c(u8** memory, u8* end, u32 size) {
    u8* next = *memory;

    if ((u32)next % 32 != 0) {
        return false;
    }

    u32 blockSize = Align(size, 4);

    {
        PlayerList& players = wavePlayers.list2;

        for (PlayerList::Iterator it = Begin(players); it != End(players); it++) {
            Unk193F34* player = it.Get();
            Unk193F34Block& block = player->block;
            u8* start = next;

            block.start = start;
            block.size = blockSize;
            next = start + blockSize;
        }
    }
    {
        PlayerList& players = sequencePlayers.list2;

        for (PlayerList::Iterator it = Begin(players); it != End(players); it++) {
            Unk193F34* player = it.Get();
            Unk193F34Block& block = player->block;
            u8* start = next;

            block.start = start;
            block.size = blockSize;
            next = start + blockSize;
        }
    }
    {
        PlayerList& players = streamPlayers.list2;

        for (PlayerList::Iterator it = Begin(players); it != End(players); it++) {
            Unk193F34* player = it.Get();
            Unk193F34Block& block = player->block;
            u8* start = next;

            block.start = start;
            block.size = blockSize;
            next = start + blockSize;
        }
    }
    unk_10C = blockSize;
    return next - end <= 0;
}
