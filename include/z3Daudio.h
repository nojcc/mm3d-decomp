// MM3D's sequence player manager, a singleton reached through its inline getter, SeqPlayerMgr::Get(): where mm issues
// SEQCMD_STOP_SEQUENCE, MM3D calls a method of it. The getter's static is the game's COMDAT static at 0x7CB49C (guard
// 0x6B0A3C, 137 sites): built on first use by its constructor (0x1E0FE8), its destructor (0x1E1030) registered through
// __aeabi_atexit (docs/compiler.md, Function-local statics).
#ifndef MM3D_Z3DAUDIO_H
#define MM3D_Z3DAUDIO_H

#include "types.h"
#include "z3Dmath.h"
#include "z3Dgfx.h"
#include "z3Docarina.h"
#include "grezzo/link_list.h"

#ifdef __cplusplus
#define SEQ_PLAYER_COUNT 5

struct SeqPlayerHandle;
extern "C" void FUN_0014db3c(struct SeqPlayerHandle* handle);                  // 0x14DB3C: stops D_006A0DE4's sound
extern "C" void FUN_0017bf24(OcarinaMgrUnk00* self, Unk193F34* owner);         // 0x17BF24
extern "C" void FUN_00193e1c(struct Unk193F34* sound, s32 frames);             // 0x193E1C
extern "C" void FUN_00193ee8(struct Unk193F34* sound, f32 volume, s32 frames); // 0x193EE8
extern "C" bool FUN_00135ff8(struct Unk193F34* sound);            // 0x135FF8: whether its state (+0x9D) is 1 or 2
extern "C" void FUN_00165628(void* sound, bool flag, s32 frames); // 0x165628: enters or leaves state 1
extern "C" void FUN_001c902c(u32 seqId);                          // 0x1C902C: plays seqId on the fanfare player

// mm's sequence players (include/sequence.h) and sequence flags (src/audio/code_8019AF00.c).
typedef enum SequencePlayerId {
    /* 0 */ SEQ_PLAYER_BGM_MAIN,
    /* 1 */ SEQ_PLAYER_FANFARE,
    /* 2 */ SEQ_PLAYER_SFX,
    /* 3 */ SEQ_PLAYER_BGM_SUB,
    /* 4 */ SEQ_PLAYER_AMBIENCE
} SequencePlayerId;
#define SEQ_FLAG_FANFARE (1 << 1)
#define SEQ_FLAG_FANFARE_KAMARO (1 << 2)
#define SEQ_FLAG_RESTORE (1 << 3)
#define SEQ_FLAG_NO_AMBIENCE (1 << 7)

// A sound handle: 0x193E1C stops what it holds, 0x193EE8 fades it.
// SeqPlayerMgr's constructor builds each with 0x130A20 (sound = NULL) through __aeabi_vec_ctor_nocookie_nodtor.
struct SeqPlayerHandle {
    SeqPlayerHandle();  // 0x130A20
    ~SeqPlayerHandle(); // 0x130A2C

    void Stop(s32 frames) {
        if (sound.owner != NULL) {
            FUN_00193e1c(sound.owner, frames);
        }
    }
    void Fade(f32 volume, s32 frames) {
        if (sound.owner != NULL) {
            FUN_00193ee8(sound.owner, volume, frames);
        }
    }
    // The functions of the same names, when it holds a sound.
    bool FUN_00135ff8() {
        return sound.owner != NULL && ::FUN_00135ff8(sound.owner);
    }
    void FUN_00165628(bool flag, s32 frames) {
        if (sound.owner != NULL) {
            ::FUN_00165628(sound.owner, flag, frames);
        }
    }

    /* 0x0 */ OcarinaMgrUnk00 sound; // its owner is NULL when nothing plays
};

// The base of the class below (vtable address point 0x63B444). Its constructor's argument goes to +0x191.
struct Unk63B444 {
    Unk63B444(s32 arg);   // 0x140338
    virtual ~Unk63B444(); // [0] and [1]
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual struct Unk63B148Child* vfunc_10(void* mem, u32 size, s32 arg2, s32 arg3);
    virtual void* vfunc_14(void* mem, u32 size, const char* path, s32 arg3, s32 arg4, s32 kind); // [5] 0x60C824

    /* 0x004 */ char unk_004[0x118];
    /* 0x11C */ char unk_11C[0x64]; // passed to each child
    /* 0x180 */ void* unk_180;      // FUN_005d5784 stores it under the lock
    /* 0x184 */ OsCriticalSection cs;
    /* 0x190 */ bool unk_190; // set when children can be built
    /* 0x191 */ s8 unk_191;
    /* 0x192 */ char unk_192[0x2];
}; // size = 0x194

// The class whose vtable address point is 0x63B148 (header at 0x63B140), SeqPlayerMgr's first member: slot 0 is
// 0x1403C8, slot 2 0x60C940, slot 4 (0x5D571C) builds an Unk63B148Child in the caller's memory, slot 5 0x60C824. No
// assert string names it.
struct Unk63B148 : Unk63B444 {
    Unk63B148();             // 0x130C80
    virtual ~Unk63B148();    // [0] 0x1403C8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(); // [2] 0x60C940
    virtual void vfunc_0C(); // [3] 0
    // [4] 0x5D571C: builds an Unk63B148Child in mem when the object is ready and size is enough; NULL if not
    virtual struct Unk63B148Child* vfunc_10(void* mem, u32 size, s32 arg2, s32 arg3);
};

// SeqPlayerMgr's next two members, as far as its constructor shows them: each has a constructor.

struct SeqPlayerMgrUnk1A0 {
    SeqPlayerMgrUnk1A0();
    ~SeqPlayerMgrUnk1A0(); // 0x14046C

    /* 0x000 */ char unk_000[0x214];
};

struct SeqPlayerMgrUnk194 {
    SeqPlayerMgrUnk194();  // 0x130C9C
    ~SeqPlayerMgrUnk194(); // 0x130CDC

    /* 0x000 */ char unk_000[0xC];
    /* 0x00C */ SeqPlayerMgrUnk1A0 unk_00C;
};

// What starting a sound returns, 0 for success. That it is a class of one byte is inferred: the game masks the byte
// again in FUN_00165438 (0x165450) and in its caller (0x179640), which it does not do with a plain u8.
struct Unk165438Result {
    u8 unk_0;
};

// Unk63B238 (include/sound/unk_63b238.h), as this side uses it.
struct SeqPlayerMgrUnk3B4 {
    SeqPlayerMgrUnk3B4();  // 0x130D5C
    ~SeqPlayerMgrUnk3B4(); // 0x130EC0

    virtual void vfunc_00(); // [0] 0x130EC0
    virtual void vfunc_04(); // [1] 0
    // [2] 0x5D1E38: starts sound id into the handle
    virtual Unk165438Result vfunc_08(SeqPlayerHandle* handle, s32 id, s32 arg2, struct Unk165438Info* info);

    /* 0x004 */ char unk_004[0x114];
};

// What the manager keeps for each sequence player. Evidence: StopSequence (0x1DC0E0), FUN_001f5850 and FUN_001dbf14.
struct SeqPlayerState {
    /* 0x00 */ s32 unk_00; // 0 once stopped; a fade starts only if it is not
    /* 0x04 */ s32 unk_04; // what unk_00 was when the fade started
    /* 0x08 */ s32 seqId;  // -1 once stopped
    /* 0x0C */ f32 volumeStep;
    /* 0x10 */ f32 volume;
    /* 0x14 */ f32 savedVolume; // what FUN_001dbf14 goes back to
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ s32 volumeFrames; // the frames the fade takes
    /* 0x20 */ char unk_20[0xC];
    /* 0x2C */ u8 unk_2C; // 1 when FUN_001f5850 starts a fade, 0 when FUN_001dbf14 does
}; // size = 0x30

// A volume fade to start on a player when another stops (StopSequence).
struct SeqPlayerFade {
    /* 0x0 */ u8 active;
    /* 0x1 */ char unk_1[0x3];
    /* 0x4 */ s32 frames;
    /* 0x8 */ f32 volume;
}; // size = 0xC

// Lets go of its sound when the manager is destroyed.
struct SeqPlayerMgrUnk4E0 {
    SeqPlayerMgrUnk4E0() {
        sound.owner = NULL;
    }
    ~SeqPlayerMgrUnk4E0() {
        sound.FUN_00155014();
    }

    /* 0x0 */ OcarinaMgrUnk00 sound;
};

struct SeqPlayerMgrUnk974 {
    /* 0x000 */ char unk_000[0xAAC];
    /* 0xAAC */ u8 unk_AAC; // no fade starts while bit 0 is set
};

class SeqPlayerMgr {
  public:
    // The getter: the static is built on first use and destroyed at exit.
    static SeqPlayerMgr& Get() {
        static SeqPlayerMgr sInstance;
        return sInstance;
    }
    SeqPlayerMgr();  // 0x1E0FE8
    ~SeqPlayerMgr(); // 0x1E1030
    // Where mm issues SEQCMD_STOP_SEQUENCE(seqPlayerIndex, fadeOutDuration); the frames are MM3D's (30 a second).
    void StopSequence(s32 seqPlayerIndex, s32 fadeOutFrames, s32 arg3); // 0x1DC0E0
    // The methods the wrappers in unsorted/seq_player_mgr_wrappers.cpp call; what they do is not known.
    bool FUN_00179578(s32 arg);                                  // 0x179578
    void FUN_001796e4(void);                                     // 0x1796E4
    void FUN_001796a4(s32 arg0, s32 arg1);                       // 0x1796A4
    void FUN_0019189c(void);                                     // 0x19189C
    void FUN_001b3a28(s32 arg0, Vec3f* pos, s32 arg2, f32 arg3); // 0x1B3A28
    // Sets the fade [stopped][started][0] of fades.
    void FUN_001b3ba4(s32 stopped, s32 started, s32 frames, f32 volume); // 0x1B3BA4
    void FUN_001c03a4(s32 arg);                                          // 0x1C03A4
    void FUN_00191a18(s32 index, f32 volume);                            // 0x191A18
    void FUN_001c0438(s32 seqId);                                        // 0x1C0438
    void FUN_001c04bc(s32 arg0, s32 arg1, s32 arg2);                     // 0x1C04BC
    void FUN_001dbf14(s32 arg0, s32 arg1);                               // 0x1DBF14
    void FUN_001dc1c0(s32 arg0, u32 arg1, s32 arg2, s32 arg3);           // 0x1DC1C0
    s32 FUN_001e0f84(s32 arg);                                           // 0x1E0F84
    void FUN_001f581c(s32 arg);                                          // 0x1F581C
    void FUN_001f5850(s32 playerIndex, f32 volume, s32 frames);          // 0x1F5850
    s32 FUN_001f58f0(u32 seqId);                                         // 0x1F58F0
    void FUN_00223588(s32 arg);                                          // 0x223588
    void FUN_00223790(f32 arg);                                          // 0x223790
    void FUN_00239034(u32 seqId, s32 arg1, s32 arg2);                    // 0x239034
    void FUN_005a9500(s32 arg0, s32 arg1, s32 arg2);                     // 0x5A9500
    void FUN_005a9558(s32 arg0, s32 arg1, s32 arg2);                     // 0x5A9558
    void FUN_005a95c8(s32 index, s32 frames);                            // 0x5A95C8: stops a handle's sound
    void FUN_005a9650(s32 arg0, u32 seqId, Vec3f* pos);                  // 0x5A9650
    void FUN_005a98b0(s32 arg0, s32 arg1);                               // 0x5A98B0
    void FUN_005a9990(void);                                             // 0x5A9990
    void FUN_005a9b18(Vec3f* pos, s32 arg1, f32 arg2);                   // 0x5A9B18
    void FUN_005a9b54(s32 arg);                                          // 0x5A9B54
    void FUN_005a9bc4(Vec3f* pos, s32 arg1);                             // 0x5A9BC4
    void FUN_005a9c80(s32 stopped, s32 started); // 0x5A9C80: turns on fades [stopped][started][1]
    s32 FUN_005a9954(s32 index);                 // 0x5A9954: the position of a handle's sound, or -1
    s32 FUN_005a9c9c(void);                      // 0x5A9C9C
    void FUN_005a9d4c(s32 arg0, f32 arg1);       // 0x5A9D4C

    // The constructor makes the three members in unk_000, unk_194 and unk_3B4 (0x130C80, 0x130C9C, 0x130D5C), then the
    // handles. Its size is not known: at most 0x980 (the next static).
    /* 0x000 */ Unk63B148 unk_000;
    /* 0x194 */ SeqPlayerMgrUnk194 unk_194;
    /* 0x3B4 */ SeqPlayerMgrUnk3B4 unk_3B4;
    /* 0x4CC */ SeqPlayerHandle handles[SEQ_PLAYER_COUNT];
    /* 0x4E0 */ SeqPlayerMgrUnk4E0 unk_4E0; // 0 from the constructor
    /* 0x4E4 */ char unk_4E4[0x4];
    /* 0x4E8 */ s32 unk_4E8; // FUN_00179578 passes it on
    /* 0x4EC */ char unk_4EC[0x10];
    /* 0x4FC */ SeqPlayerState players[SEQ_PLAYER_COUNT];
    /* 0x5EC */ SeqPlayerFade fades[SEQ_PLAYER_COUNT][SEQ_PLAYER_COUNT][2]; // StopSequence starts the stopped player's
    /* 0x844 */ char unk_844[0x98];
    /* 0x8DC */ u8 unk_8DC; // mm's sPrevSeqMode, for FUN_00223588
    /* 0x8DD */ char unk_8DD[0x3];
    /* 0x8E0 */ u32 unk_8E0; // mm's sNumFramesStill
    /* 0x8E4 */ u32 unk_8E4; // mm's sNumFramesMoving
    /* 0x8E8 */ s32 unk_8E8; // whether FUN_001dbf14 has the volumes lowered
    /* 0x8EC */ char unk_8EC[0xC];
    /* 0x8F8 */ s32 unk_8F8; // FUN_00223588 takes mode 3 while it is 1
    /* 0x8FC */ char unk_8FC[0x4];
    /* 0x900 */ s32 unk_900; // FUN_001ea718 sets it to 1 before it calls FUN_001f581c
    /* 0x904 */ u8 unk_904;  // FUN_00223588 takes mode 3 while it is set (0x2235A8)
    /* 0x905 */ bool unk_905;
    /* 0x906 */ u8 unk_906;  // 0 from the constructor
    /* 0x907 */ u8 unk_907;  // StopSequence leaves sequence 0x3A alone while it is set
    /* 0x908 */ u32 unk_908; // mm's sObjSoundMainBgmSeqId, 0 for none (FUN_005a9650)
    /* 0x90C */ u8 unk_90C;  // mm's sIsFinalHoursOrSoaring
    /* 0x90D */ char unk_90D[0x3];
    /* 0x910 */ s32 unk_910;   // the object sound's player
    /* 0x914 */ Vec3f unk_914; // its position
    /* 0x920 */ s16 unk_920;   // its flags
    /* 0x922 */ char unk_922[0x2];
    /* 0x924 */ f32 unk_924; // its least distance
    /* 0x928 */ f32 unk_928; // its greatest distance
    /* 0x92C */ f32 unk_92C; // its greatest volume
    /* 0x930 */ f32 unk_930; // its least volume
    /* 0x934 */ char unk_934[0x18];
    /* 0x94C */ s32 unk_94C; // FUN_001796a4 keeps its id here
    /* 0x950 */ s32 unk_950;
    /* 0x954 */ char unk_954[0x4];
    /* 0x958 */ f32 unk_958; // mm's sBgmEnemyVolume
    /* 0x95C */ char unk_95C[0xC];
    /* 0x968 */ s32 unk_968; // -1 for none; FUN_00179578 sets it once
    /* 0x96C */ char unk_96C[0x4];
    /* 0x970 */ u8 unk_970;
    /* 0x971 */ char unk_971[0x3];
    /* 0x974 */ struct SeqPlayerMgrUnk974* unk_974;
    /* 0x978 */ s8 unk_978; // FUN_001dbf14's argument; no fade starts while it is 1
};

struct PlayState;

// A list of the players (include/sound/player.h) of an entry's sounds, linked through their node at +0x10C.
typedef struct Unk1C0280Sounds {
    /* 0x0 */ LinkList list;
    /* 0xC */ char unk_C[0x4];
} Unk1C0280Sounds; // size = 0x10

// One of SfxStopMgr's 24 sounds (FUN_001c0280 restarts one, FUN_001c0390 gives it a position).
typedef struct Unk1C0280 {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ Unk1C0280Sounds sounds[4];
    /* 0x48 */ char unk_48[0x78];
    /* 0xC0 */ struct Unk193F34* sound;
    /* 0xC4 */ Vec3f* pos; // SfxStopMgr::StopByPos looks for it
    /* 0xC8 */ char unk_C8[0x14];
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ char unk_E0[0x4];
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ char unk_E5[0x7];
    /* 0xEC */ struct PlayState* unk_EC;
    /* 0xF0 */ char unk_F0[0x8];
    /* 0xF8 */ u32 unk_F8;
} Unk1C0280; // size = 0xFC

extern "C" void FUN_001c0390(Unk1C0280* self, Vec3f* pos); // 0x1C0390: keeps pos and applies it

// The singleton behind mm's AudioSfx_StopById, AudioSfx_StopByPos and AudioSfx_StopByPosAndId: the game's COMDAT
// static at 0x7CBE1C (guard 0x6B0A40). Its name is not known.
class SfxStopMgr {
  public:
    static SfxStopMgr& Get() {
        static SfxStopMgr sInstance;
        return sInstance;
    }
    SfxStopMgr();                               // 0x1E1108
    ~SfxStopMgr();                              // 0x1E1174
    void StopById(u32 sfxId);                   // 0x1E1078
    void StopByPos(Vec3f* pos);                 // 0x1B3EE4
    void StopByPosAndId(u32 sfxId, Vec3f* pos); // 0x5B4D10
    void FUN_001c1e8c(s32 frames);              // 0x1C1E8C
    void FUN_0022398c(u32 sfxId, f32 arg);      // 0x22398C: stores arg in each entry with sfxId
    void FUN_00120c18(struct PlayState* play);  // 0x120C18: updates the listener and the sounds with a position
    void FUN_00120cb8();                        // 0x120CB8
    // Whether an entry holds sfxId and SfxPlayMgr answers for it (FUN_001cd3c0, FUN_001cd398, FUN_001cd3ac).
    bool FUN_001c07e4(Vec3f* pos, s32 sfxId); // 0x1C07E4: at pos
    bool FUN_001c08d4(Vec3f* pos, s32 sfxId); // 0x1C08D4: at any position
    bool FUN_001c09ac(Vec3f* pos, s32 sfxId); // 0x1C09AC: whether two entries do, at pos

    /* 0x0000 */ char unk_00[0x3C];
    /* 0x003C */ char unk_3C[0x6C];        // the listener's start; FUN_00124914 moves it. It is 0x2B0 bytes
    /* 0x00A8 */ struct Unk17BFA4* unk_A8; // in the listener
    /* 0x00AC */ char unk_AC[0x240];
    /* 0x02EC */ Unk1C0280 entries[24];
    /* 0x1A8C */ char unk_1A8C[0x30]; // the listener's matrix
    /* 0x1ABC */ u32 activeEntries;
    /* 0x1AC0 */ char unk_1AC0[0x64];
    s32 unk_1B24;
    s32 unk_1B28;
    Vec3f unk_1B2C; // the position a NULL one stands for
};

// The member of SfxPlayMgr that FUN_001c66fc looks a sound up in, as far as it reads it.
struct Unk1C66FC {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ void* unk_4; // FUN_0015a98c's argument
    /* 0x8 */ void* unk_8; // an object whose virtual method gives the result, or NULL
}; // size = 0xC

// The singleton behind mm's Audio_PlaySfx: the game's COMDAT static at 0x7CDD68 (guard 0x6B0B48). Its name is not
// known.
class SfxPlayMgr {
  public:
    static SfxPlayMgr& Get() {
        static SfxPlayMgr sInstance;
        return sInstance;
    }
    SfxPlayMgr();                  // 0x17F6D0
    ~SfxPlayMgr();                 // 0x17F748
    void PlaySfx(u32 sfxId);       // 0x197E68
    void FUN_001bafb8(s32 frames); // 0x1BAFB8: stops the sound at +0x648
    void FUN_00135a6c(void* heap); // 0x135A6C

    /* 0x000 */ char unk_000[0x39C];
    /* 0x39C */ Unk1C66FC unk_39C;
    /* 0x3A8 */ char unk_3A8[0x188];
    /* 0x530 */ char unk_530[0x118]; // FUN_00145880 starts a sound with it
    /* 0x648 */ SeqPlayerHandle unk_648;
    /* 0x64C */ char unk_64C[0x88];
    /* 0x6D4 */ u8 unk_6D4; // set until FUN_0015a330 has run (0x15A3CC); FUN_0015a3dc tests it
    /* 0x6D5 */ char unk_6D5[0x3];
    /* 0x6D8 */ f32 volume; // the Adjust Volume option's scale, set by Audio_SetVolumeSetting
    /* 0x6DC */ char unk_6DC[0x8];
    /* 0x6E4 */ f32 unk_6E4;
    /* 0x6E8 */ s32 unk_6E8; // the sound FUN_00145880 started
    /* 0x6EC */ bool unk_6EC;
};

// Each returns one bit of what FUN_001c66fc gives for sfxId.
extern "C" {
u32 FUN_001c66fc(Unk1C66FC* self, u32 sfxId);  // 0x1C66FC
u32 FUN_001cd398(SfxPlayMgr* self, u32 sfxId); // 0x1CD398: 0x1000
u32 FUN_001cd3ac(SfxPlayMgr* self, u32 sfxId); // 0x1CD3AC: 0x4000
u32 FUN_001cd3c0(SfxPlayMgr* self, u32 sfxId); // 0x1CD3C0: 0x40000000
// 0x145880: starts the sound into handle; whether it failed
s32 FUN_00145880(SfxPlayMgr* self, struct OcarinaMgrUnk00* handle, s32 sfxId);
}
#endif

#endif
