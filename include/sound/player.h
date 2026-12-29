// The sound library's players: a base class and the three kinds derived from it, one for each kind of sound, whose
// vtable address points are 0x63B250, 0x63B2A0, 0x63B36C and 0x63B700. No assert string names them, so the names are
// placeholders after the constructors' addresses.
#ifndef MM3D_SOUND_PLAYER_H
#define MM3D_SOUND_PLAYER_H

#include "global.h"
#include "grezzo/link_list.h"
#include "sound/command.h"
#include "sound/iterator.h"
#include "sound/voice.h"
#include "z3Docarina.h"

// What a sound is played with, apart from its player's own values: volume, pitch and the rest.
struct Unk193F34Transform {
    Unk193F34Transform()
        : a(1.0f), b(1.0f), c(0.0f), d(0.0f), e(0.0f), unk_14(0.0f), unk_18(0.0f), unk_1C(0), unk_20(0), unk_24(0) {
    }
    void operator=(const Unk193F34Transform& other) {
        a = other.a;
        b = other.b;
        c = other.c;
        d = other.d;
        e = other.e;
        unk_14 = other.unk_14;
        unk_18 = other.unk_18;
        unk_1C = other.unk_1C;
        unk_20 = other.unk_20;
        unk_24 = other.unk_24;
    }

    /* 0x00 */ f32 a;
    /* 0x04 */ f32 b;
    /* 0x08 */ f32 c;
    /* 0x0C */ f32 d;
    /* 0x10 */ f32 e;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
}; // size = 0x28

// Three more of a player's values: a volume, a pitch and one that is added.
struct Unk193F34Values {
    Unk193F34Values() : volume(1.0f), pitch(1.0f), unk_8(0.0f) {
    }

    /* 0x0 */ f32 volume;
    /* 0x4 */ f32 pitch;
    /* 0x8 */ f32 unk_8;
}; // size = 0xC

// A value that goes from one float to another in limit steps.
struct Unk19A150 {
    Unk19A150() : from(0.0f), to(0.0f), limit(0), count(0) { // 0x19A150
    }
    void Reset(f32 value) {
        from = value;
        to = value;
        limit = 0;
        count = 0;
    }
    f32 Get() const {
        if (count >= limit) {
            return to;
        }
        return (to - from) * count / limit + from;
    }
    // Goes from where it is now to value in steps steps.
    void Start(f32 value, s32 steps) {
        from = Get();
        to = value;
        limit = steps;
        count = 0;
    }
    // The same, with Get out of line.
    void FadeTo(f32 value, s32 steps) {
        from = FUN_00137e3c();
        to = value;
        limit = steps;
        count = 0;
    }
    f32 FUN_00137e3c() const;             // 0x137E3C: Get, out of line
    void FUN_001c6acc(f32 to, s32 limit); // 0x1C6ACC: starts from where it is now
    void Step() {
        if (count < limit) {
            count++;
        }
    }
    bool IsDone() const {
        return count >= limit;
    }

    /* 0x0 */ f32 from;
    /* 0x4 */ f32 to;
    /* 0x8 */ s32 limit;
    /* 0xC */ s32 count;
}; // size = 0x10

struct Unk193F34;

// v, kept from min to max. Always inlined, so the game has no copy of it. 0x5D5170, 0x5DAFCC and 0x60D484 need it:
// each is 10 words off or more with CLAMP.
template <class T> inline T SoundClamp(T v, T min, T max) {
    if (v > max) {
        return max;
    }
    if (v < min) {
        return min;
    }
    return v;
}

// Where a player keeps the handle that leads to it, so that it can let go of the handle.
struct Unk193F34HandleRef {
    void Release() {
        if (handle != NULL) {
            handle->FUN_00155014();
        }
    }

    /* 0x0 */ OcarinaMgrUnk00* handle;
};

extern u32 D_006A4084; // the number the next player set up gets

// What a player's unk_10 leads to: the settings that several players share, with two lists of them.
struct Unk5D4138 {
    void FUN_00155050(Unk193F34* player); // 0x155050: moves the player to its place in the second list
    void FUN_00155078(Unk193F34* player); // 0x155078: puts the player in its place, by priority, in the second list
    void FUN_005d4138(Unk193F34* player); // 0x5D4138: takes the player out of both lists
    bool FUN_005d10ac(s32 priority);      // 0x5D10AC: whether a player of that priority can be added

    /* 0x00 */ SoundList<Unk193F34, 0xFC> unk_00;
    /* 0x0C */ SoundList<Unk193F34, 0x104> unk_0C;
    /* 0x18 */ char unk_18[0x18];
    /* 0x30 */ s32 unk_30; // the most players at once
    /* 0x34 */ char unk_34[0x8];
    /* 0x3C */ f32 volume;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 unk_44; // -1: the player's own unk_4C and unk_48 are used
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ s8 unk_58; // set: a new player needs more than the lowest priority, not as much
};

extern "C" void FUN_00193dd4(Unk193F34* player,
                             s32 value); // 0x193DD4: sets unk_A0, and unk_96 to whether it is positive
extern "C" void FUN_005d416c(Unk193F34* player, Unk5D4138* settings); // 0x5D416C: the player has no settings any more

// Memory a player keeps for its caller.
struct Unk193F34Block {
    Unk193F34Block() : start(NULL), size(0) {
    }

    /* 0x0 */ void* start;
    /* 0x4 */ u32 size;
};

// Where a player's values come from, when it has one of these.
struct Unk193F34Source {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Unk193F34Values values;
};

// What a player calls at each update.
struct Unk193F34Callback1C {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(void* block, s32 id, Unk193F34Transform* transform); // changes the transform
};

struct Unk193F34Callback20 {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(void* block, Unk193F34* player);
};

struct Unk193F34 {
    Unk193F34();                       // 0x193F34
    virtual void vfunc_00();           // [0] 0x60BB38
    virtual void vfunc_04();           // [1] 0
    virtual void vfunc_08();           // [2] 0
    virtual void vfunc_0C();           // [3] 0x5D3C1C: sets the player up
    virtual void vfunc_10();           // [4] 0x5D41EC: stops it and lets go of what it uses
    virtual bool vfunc_14() = 0;       // [5]
    virtual bool vfunc_18() = 0;       // [6] whether it has its data
    virtual void vfunc_1C() = 0;       // [7]
    virtual Unk1B5D68* vfunc_20() = 0; // [8] what the commands take as their target
    virtual void vfunc_24();           // [9] 0x5D41D8: its priority changed
    virtual void vfunc_28();           // [10] 0x5D40DC: steps the three counters
    virtual void vfunc_2C();           // [11] 0x5D4030
    virtual void vfunc_30();           // [12] 0x5D3E84: sends the volume, pitch and the rest to the sound thread

    // unk_30.unk_20 plus unk_99, from 0 to 127: the lists are kept in this order.
    s32 GetPriority() const {
        return SoundClamp<s32>(unk_99 + unk_30.unk_20, 0, 127);
    }

    void FUN_00130ee8();                      // 0x130EE8: the player's update
    void FUN_00193e1c(s32 steps);             // 0x193E1C: stops it, after a fade of that many steps
    void FUN_00193ee8(f32 volume, s32 steps); // 0x193EE8: fades it to that volume
    void FUN_005d4178(u8 priority);           // 0x5D4178: sets the part of the priority at unk_99
    void FUN_005d3dc0(bool arg1);             // 0x5D3DC0
    void FUN_005d3e1c(bool arg1);             // 0x5D3E1C
    void FUN_005d3e78(u8 arg1, s32 arg2);     // 0x5D3E78: sets the two parts of the priority
    void FUN_005d4080(bool arg1);             // 0x5D4080

    /* 0x004 */ u32 unk_04;
    /* 0x008 */ Unk193F34HandleRef unk_08; // the two handles that lead to this player
    /* 0x00C */ Unk193F34HandleRef unk_0C;
    /* 0x010 */ Unk5D4138* unk_10;
    /* 0x014 */ Unk193F34Source* unk_14;
    /* 0x018 */ LinkList* unk_18; // the list that holds unk_10C; FUN_00193e10 clears it
    /* 0x01C */ Unk193F34Callback1C* unk_1C;
    /* 0x020 */ Unk193F34Callback20* unk_20;
    /* 0x024 */ struct Unk193F34Pool* pool; // where unk_28 came from
    /* 0x028 */ void* unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ Unk193F34Transform unk_30;
    /* 0x058 */ Unk193F34Values unk_58;
    /* 0x064 */ Unk19A150 unk_64;
    /* 0x074 */ Unk19A150 unk_74;
    /* 0x084 */ Unk19A150 unk_84;
    /* 0x094 */ u8 unk_94;
    /* 0x095 */ u8 unk_95;
    /* 0x096 */ u8 unk_96;
    /* 0x097 */ u8 unk_97;
    /* 0x098 */ u8 unk_98; // the sound thread writes it
    /* 0x099 */ u8 unk_99;
    /* 0x09A */ s8 unk_9A;
    /* 0x09B */ u8 unk_9B; // 1 once set up, 2 once stopped
    /* 0x09C */ u8 unk_9C;
    /* 0x09D */ u8 unk_9D;
    /* 0x09E */ u8 unk_9E;
    /* 0x09F */ u8 unk_9F;
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ s32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 id;     // -1 until it is given one
    /* 0x0B0 */ u32 unk_B0; // each player set up gets the next number
    /* 0x0B4 */ Unk19A150 unk_B4;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ f32 unk_DC[2]; // FUN_001313d0 sets one by its index
    /* 0x0E4 */ f32 unk_E4;
    /* 0x0E8 */ Unk193F34Block block; // cleared when the player is set up
    /* 0x0F0 */ void (*unk_F0)(void); // called once when it stops
    /* 0x0F4 */ LinkNode link;
    /* 0x0FC */ LinkNode unk_FC;
    /* 0x104 */ LinkNode unk_104;
    /* 0x10C */ LinkNode unk_10C; // the link FUN_00193dec takes out of unk_18's list
}; // size = 0x114

// What gave a player its unk_28.
struct Unk193F34Pool {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C(void* block, Unk193F34* player); // gives the block back
};

// What the players are linked into through their link at 0xF4: two lists, those in use and those that are free.
struct Unk193F34Owner {
    // Moves the player from the first list to the second.
    void Free(Unk193F34* player) {
        list1.Remove(player);
        player->vfunc_10();
        list2.PushBack(player);
    }

    // Puts the player in its place in the first list, which is kept by priority: unk_30.unk_20 plus unk_99, from 0 to
    // 127.
    void Insert(Unk193F34* player, s32 priority) {
        SoundList<Unk193F34, 0xF4>::Iterator it = list1.list.head.next;

        for (; it != SoundList<Unk193F34, 0xF4>::Iterator(&list1.list.head); it++) {
            if (it->GetPriority() > priority) {
                break;
            }
        }
        list1.Insert(it, player);
    }

    // Moves it to its place there.
    void Move(Unk193F34* player, s32 priority) {
        list1.Erase(SoundList<Unk193F34, 0xF4>::Iterator(&player->link));
        Insert(player, priority);
    }
    // The same, by the priority it has now.
    void Sort(Unk193F34* player) {
        Move(player, player->GetPriority());
    }

    /* 0x00 */ u8* memory;
    /* 0x04 */ u32 memorySize;
    /* 0x08 */ SoundList<Unk193F34, 0xF4> list1;
    /* 0x14 */ SoundList<Unk193F34, 0xF4> list2;
};

struct Unk194780 {
    Unk194780(); // 0x194780

    /* 0x000 */ char unk_000[0x14];
    /* 0x014 */ u32 unk_014;
    /* 0x018 */ char unk_018[0xC1C];
}; // size = 0xC34

// What an Unk17C7AC keeps at 0x2AF4: the link of whoever follows it, which has the player's address in turn.
struct Unk17C7ACLinkHolder {
    void Release(struct Unk1B38E8Link* other) {
        if (link == other) {
            link = NULL;
        }
    }

    /* 0x00 */ struct Unk1B38E8Link* link;
};

struct Unk17C7AC : Unk193F34 {
    Unk17C7AC(Unk193F34Owner* arg); // 0x17C7AC
    virtual void vfunc_00();
    virtual void vfunc_0C();       // [3] 0x5D454C
    virtual void vfunc_10();       // [4] 0x5D49CC
    virtual bool vfunc_14();       // [5] 0x60BB44
    virtual bool vfunc_18();       // [6] 0x5D4888: whether there is a link
    virtual void vfunc_1C();       // [7] 0x1B4E40: undoes the link
    virtual Unk1B5D68* vfunc_20(); // [8] 0x5D4880: unk_0114
    virtual void vfunc_24();       // [9] 0x5D47D8
    virtual void vfunc_28();       // [10] 0x5D4724: the base's, then steps the fades fadeMask selects
    virtual void vfunc_30();       // [12] 0x5D4610

    void FUN_005d46d4(u32 arg1, u32 arg2, u32 arg3); // 0x5D46D4
    void FUN_005d4970(u32 arg1, u32 arg2, u32 arg3); // 0x5D4970

    /* 0x0114 */ Unk63B5F4 unk_0114;
    /* 0x1DBC */ char unk_1DBC[0x104];
    /* 0x1EC0 */ Unk194780 unk_1EC0;
    /* 0x2AF4 */ Unk17C7ACLinkHolder linkHolder;
    /* 0x2AF8 */ Unk193F34Owner* owner;
    /* 0x2AFC */ Unk19A150 fades[4];
    /* 0x2B3C */ char unk_2B3C[0x204];
    /* 0x2D40 */ u16 fadeMask;
    /* 0x2D42 */ u8 unk_2D42;
    /* 0x2D44 */ u32 unk_2D44;
    /* 0x2D48 */ u32 unk_2D48;
};

// What commands 14 and 35 are filled in from.
struct Unk5D50C8Args {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ const SoundCommandPair* unk_08[5];
    /* 0x1C */ u32 unk_1C;
};

struct Unk5DAEFCArgs {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ const SoundCommandPair* unk_8;
    /* 0xC */ u32 unk_C;
};

// The two kinds that play one block of data: the class whose vtable address point is 0x63B36C and the one at 0x63B700.
struct Unk19416C : Unk193F34 {
    Unk19416C(Unk193F34Owner* arg); // 0x19416C
    virtual void vfunc_00();        // [0] 0x60BBEC
    virtual void vfunc_0C();        // [3] 0x5D50A0
    virtual void vfunc_10();        // [4] 0x5D53C0: stops it and moves it to the owner's second list
    virtual bool vfunc_14();        // [5] 0x60BB90
    virtual bool vfunc_18();        // [6] 0x5D5204: whether unk_114 is set
    virtual void vfunc_1C();        // [7] 0x17C660
    virtual Unk1B5D68* vfunc_20();  // [8] 0x5D51FC: unk_124
    virtual void vfunc_24();        // [9] 0x5D5170: moves it to its place by priority in the owner's first list
    virtual void vfunc_2C();        // [11] 0x5D50C4

    void FUN_0017d170(u32 arg1, u32 arg2);                                                        // 0x17D170
    void FUN_005d50c8(const Unk5D50C8Args* arg1, const Unk5DB074* arg2);                          // 0x5D50C8
    void FUN_005d5214(u32 arg1, u32 arg2, u32 arg3, u8 arg4, s8 arg5, SoundCommand13::Pair arg6); // 0x5D5214

    /* 0x114 */ class UnkWeakRef* unk_114; // the reference registered with it
    /* 0x118 */ Unk193F34Owner* owner;
    /* 0x11C */ u8 unk_11C;
    /* 0x11D */ u8 unk_11D;
    /* 0x120 */ char unk_120[0x4];
    /* 0x124 */ Unk1B5E04 unk_124;
};

struct Unk194B14 : Unk193F34 {
    Unk194B14(Unk193F34Owner* arg); // 0x194B14
    virtual void vfunc_00();        // [0] 0x60EDDC
    virtual void vfunc_0C();        // [3] 0x5DAED4
    virtual void vfunc_10();        // [4] 0x5DB0DC: as the other's
    virtual bool vfunc_14();        // [5] 0x60EDA8
    virtual bool vfunc_18();        // [6] 0x5DB064
    virtual void vfunc_1C();        // [7] 0x5DB058
    virtual Unk1B5D68* vfunc_20();  // [8] 0x5DB05C: unk_120
    virtual void vfunc_24();        // [9] 0x5DAFCC: as the other's
    virtual void vfunc_2C();        // [11] 0x5DAEF8

    void FUN_005daf7c(bool arg1, bool arg2);                               // 0x5DAF7C
    void FUN_005daefc(const Unk5DAEFCArgs* arg1, const Unk5DB074* arg2);   // 0x5DAEFC
    void FUN_005db074(u32 arg1, u32 arg2, const Unk5DB074* arg3, u8 arg4); // 0x5DB074

    /* 0x114 */ void* unk_114;
    /* 0x118 */ Unk193F34Owner* owner;
    /* 0x11C */ u8 unk_11C;
    /* 0x11D */ u8 unk_11D;
    /* 0x120 */ Unk1B5CD8 unk_120;
};

extern "C" {
void FUN_00193dec(LinkList* list, Unk193F34* player); // 0x193DEC: takes the player out of the list
void FUN_005d630c(void* loader);                      // 0x5D630C
void FUN_005d6be0(void* loader);                      // 0x5D6BE0: unregisters it from the static FUN_0019405c returns
void FUN_001b4e50(struct Unk1B38E8Link* link); // 0x1B4E50: undoes a link to an Unk17C7AC from the follower's side
}

#endif
