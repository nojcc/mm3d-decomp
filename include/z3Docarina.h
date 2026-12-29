// The ocarina: its songs, what the message system asks of it, and its instruments.
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64ocarina.h. func_80152CAC compiles to
// MM3D's bytes with these values.
#ifndef MM3D_Z3DOCARINA_H
#define MM3D_Z3DOCARINA_H

#include "types.h"

typedef enum OcarinaSongId {
    /*  0 */ OCARINA_SONG_SONATA,
    /*  1 */ OCARINA_SONG_GORON_LULLABY,
    /*  2 */ OCARINA_SONG_NEW_WAVE,
    /*  3 */ OCARINA_SONG_ELEGY,
    /*  4 */ OCARINA_SONG_OATH,
    /*  5 */ OCARINA_SONG_SARIAS,
    /*  6 */ OCARINA_SONG_TIME,
    /*  7 */ OCARINA_SONG_HEALING,
    /*  8 */ OCARINA_SONG_EPONAS,
    /*  9 */ OCARINA_SONG_SOARING,
    /* 10 */ OCARINA_SONG_STORMS,
    /* 11 */ OCARINA_SONG_SUNS,
    /* 12 */ OCARINA_SONG_INVERTED_TIME,
    /* 13 */ OCARINA_SONG_DOUBLE_TIME,
    /* 14 */ OCARINA_SONG_GORON_LULLABY_INTRO,
    /* 15 */ OCARINA_SONG_WIND_FISH_HUMAN, // "Ballad of the Wind Fish"
    /* 16 */ OCARINA_SONG_WIND_FISH_GORON,
    /* 17 */ OCARINA_SONG_WIND_FISH_ZORA,
    /* 18 */ OCARINA_SONG_WIND_FISH_DEKU,
    /* 19 */ OCARINA_SONG_EVAN_PART1,
    /* 20 */ OCARINA_SONG_EVAN_PART2,
    /* 21 */ OCARINA_SONG_ZELDAS_LULLABY,
    /* 22 */ OCARINA_SONG_SCARECROW_SPAWN,
    /* 23 */ OCARINA_SONG_TERMINA_WALL,
    /* 24 */ OCARINA_SONG_MAX,
    /* 24 */ OCARINA_SONG_SCARECROW_LONG =
        OCARINA_SONG_MAX // anything larger than 24 is considered the long scarecrow's song
} OcarinaSongId;

typedef enum OcarinaSongActionId {
    /* 0x00 */ OCARINA_ACTION_0, // acts like free play but never set
    /* 0x01 */ OCARINA_ACTION_FREE_PLAY,
    /* 0x02 */ OCARINA_ACTION_DEMONSTRATE_SONATA, // Song demonstrated/previewed by another actor/teacher
    /* 0x03 */ OCARINA_ACTION_DEMONSTRATE_GORON_LULLABY,
    /* 0x04 */ OCARINA_ACTION_DEMONSTRATE_NEW_WAVE,
    /* 0x05 */ OCARINA_ACTION_DEMONSTRATE_ELEGY,
    /* 0x06 */ OCARINA_ACTION_DEMONSTRATE_OATH,
    /* 0x07 */ OCARINA_ACTION_DEMONSTRATE_SARIAS,
    /* 0x08 */ OCARINA_ACTION_DEMONSTRATE_TIME,
    /* 0x09 */ OCARINA_ACTION_DEMONSTRATE_HEALING,
    /* 0x0A */ OCARINA_ACTION_DEMONSTRATE_EPONAS,
    /* 0x0B */ OCARINA_ACTION_DEMONSTRATE_SOARING,
    /* 0x0C */ OCARINA_ACTION_DEMONSTRATE_STORMS,
    /* 0x0D */ OCARINA_ACTION_DEMONSTRATE_SUNS,
    /* 0x0E */ OCARINA_ACTION_DEMONSTRATE_INVERTED_TIME,
    /* 0x0F */ OCARINA_ACTION_DEMONSTRATE_DOUBLE_TIME,
    /* 0x10 */ OCARINA_ACTION_DEMONSTRATE_GORON_LULLABY_INTRO,
    /* 0x11 */ OCARINA_ACTION_11,
    /* 0x12 */ OCARINA_ACTION_PROMPT_SONATA, // User plays back song through inputing 1 note at a time, as a tutorial.
                                             // Each note is verified.
    /* 0x13 */ OCARINA_ACTION_PROMPT_GORON_LULLABY,
    /* 0x14 */ OCARINA_ACTION_PROMPT_NEW_WAVE,
    /* 0x15 */ OCARINA_ACTION_PROMPT_ELEGY,
    /* 0x16 */ OCARINA_ACTION_PROMPT_OATH,
    /* 0x17 */ OCARINA_ACTION_PROMPT_SARIAS,
    /* 0x18 */ OCARINA_ACTION_PROMPT_TIME,
    /* 0x19 */ OCARINA_ACTION_PROMPT_HEALING,
    /* 0x1A */ OCARINA_ACTION_PROMPT_EPONAS,
    /* 0x1B */ OCARINA_ACTION_PROMPT_SOARING,
    /* 0x1C */ OCARINA_ACTION_PROMPT_STORMS,
    /* 0x1D */ OCARINA_ACTION_PROMPT_SUNS,
    /* 0x1E */ OCARINA_ACTION_PROMPT_INVERTED_TIME,
    /* 0x1F */ OCARINA_ACTION_PROMPT_DOUBLE_TIME,
    /* 0x20 */ OCARINA_ACTION_PROMPT_GORON_LULLABY_INTRO,
    /* 0x21 */ OCARINA_ACTION_21,
    /* 0x22 */ OCARINA_ACTION_CHECK_SONATA, // Once the entire song is played, checks for a specific song. Broken as
                                            // playing any dungeon song will softlock.
    /* 0x23 */ OCARINA_ACTION_CHECK_GORON_LULLABY,
    /* 0x24 */ OCARINA_ACTION_CHECK_NEW_WAVE,
    /* 0x25 */ OCARINA_ACTION_CHECK_ELEGY,
    /* 0x26 */ OCARINA_ACTION_CHECK_OATH,
    /* 0x27 */ OCARINA_ACTION_CHECK_SARIAS,
    /* 0x28 */ OCARINA_ACTION_CHECK_TIME,
    /* 0x29 */ OCARINA_ACTION_CHECK_HEALING,
    /* 0x2A */ OCARINA_ACTION_CHECK_EPONAS,
    /* 0x2B */ OCARINA_ACTION_CHECK_SOARING,
    /* 0x2C */ OCARINA_ACTION_CHECK_STORMS,
    /* 0x2D */ OCARINA_ACTION_CHECK_SUNS,
    /* 0x2E */ OCARINA_ACTION_CHECK_INVERTED_TIME,
    /* 0x2F */ OCARINA_ACTION_CHECK_DOUBLE_TIME,
    /* 0x30 */ OCARINA_ACTION_CHECK_GORON_LULLABY_INTRO,
    /* 0x31 */ OCARINA_ACTION_CHECK_SCARECROW_SPAWN, // TODO: Verify (may include more)
    /* 0x32 */ OCARINA_ACTION_FREE_PLAY_DONE,
    /* 0x33 */ OCARINA_ACTION_SCARECROW_LONG_RECORDING,
    /* 0x34 */ OCARINA_ACTION_SCARECROW_LONG_DEMONSTRATION,
    /* 0x35 */ OCARINA_ACTION_SCARECROW_SPAWN_RECORDING,
    /* 0x36 */ OCARINA_ACTION_SCARECROW_SPAWN_DEMONSTRATION,
    /* 0x37 */ OCARINA_ACTION_37,
    /* 0x38 */ OCARINA_ACTION_CHECK_NOTIME,
    /* 0x39 */ OCARINA_ACTION_CHECK_NOTIME_DONE,
    /* 0x3A */ OCARINA_ACTION_3A, // Monkey Instrument Prompt
    /* 0x3B */ OCARINA_ACTION_3B,
    /* 0x3C */ OCARINA_ACTION_3C,
    /* 0x3D */ OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_FIRST_HALF,  // Evan Part 1 demonstrate first half (Japa)
    /* 0x3E */ OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_FIRST_HALF,  // Evan Part 2 demonstrate first half (Japa)
    /* 0x3F */ OCARINA_ACTION_DEMONSTRATE_EVAN_PART1_SECOND_HALF, // Evan Part 1 demonstrate second half (Diary)
    /* 0x40 */ OCARINA_ACTION_DEMONSTRATE_EVAN_PART2_SECOND_HALF, // Evan Part 2 demonstrate second half (Diary)
    /* 0x41 */ OCARINA_ACTION_PROMPT_EVAN_PART1_SECOND_HALF,      // Evan Part 1 prompt second half (Japa)
    /* 0x42 */ OCARINA_ACTION_PROMPT_EVAN_PART2_SECOND_HALF,      // Evan Part 2 prompt second half (Japa)
    /* 0x43 */ OCARINA_ACTION_PROMPT_WIND_FISH_HUMAN,
    /* 0x44 */ OCARINA_ACTION_PROMPT_WIND_FISH_GORON,
    /* 0x45 */ OCARINA_ACTION_PROMPT_WIND_FISH_ZORA,
    /* 0x46 */ OCARINA_ACTION_PROMPT_WIND_FISH_DEKU,
    /* 0x47 */ OCARINA_ACTION_TIMED_PROMPT_SONATA, // Playing back a particular song, but must also time the notes
                                                   // properly. Not fully implemented
    /* 0x48 */ OCARINA_ACTION_TIMED_PROMPT_GORON_LULLABY,
    /* 0x49 */ OCARINA_ACTION_TIMED_PROMPT_NEW_WAVE,
    /* 0x4A */ OCARINA_ACTION_TIMED_PROMPT_ELEGY,
    /* 0x4B */ OCARINA_ACTION_TIMED_PROMPT_OATH,
    /* 0x4C */ OCARINA_ACTION_TIMED_PROMPT_SARIAS,
    /* 0x4D */ OCARINA_ACTION_TIMED_PROMPT_TIME,
    /* 0x4E */ OCARINA_ACTION_TIMED_PROMPT_HEALING,
    /* 0x4F */ OCARINA_ACTION_TIMED_PROMPT_EPONAS,
    /* 0x50 */ OCARINA_ACTION_TIMED_PROMPT_SOARING,
    /* 0x51 */ OCARINA_ACTION_TIMED_PROMPT_STORMS
} OcarinaSongActionId;

typedef enum OcarinaInstrumentId {
    /*  0 */ OCARINA_INSTRUMENT_OFF,
    /*  1 */ OCARINA_INSTRUMENT_DEFAULT,
    /*  2 */ OCARINA_INSTRUMENT_FEMALE_VOICE,
    /*  3 */ OCARINA_INSTRUMENT_WHISTLING_FLUTE,
    /*  4 */ OCARINA_INSTRUMENT_HARP,
    /*  5 */ OCARINA_INSTRUMENT_IKANA_KING,
    /*  6 */ OCARINA_INSTRUMENT_TATL, // Sounds like bells
    /*  7 */ OCARINA_INSTRUMENT_GORON_DRUMS,
    /*  8 */ OCARINA_INSTRUMENT_ZORA_GUITAR,
    /*  9 */ OCARINA_INSTRUMENT_DEKU_PIPES,
    /* 10 */ OCARINA_INSTRUMENT_MONKEY,
    /* 11 */ OCARINA_INSTRUMENT_DEKU_TRUMPET, // Pull out ocarina for captured monkey
    /* 12 */ OCARINA_INSTRUMENT_ELDER_GORON_DRUMS,
    /* 13 */ OCARINA_INSTRUMENT_PIANO,
    /* 14 */ OCARINA_INSTRUMENT_BASS_GUITAR,
    /* 15 */ OCARINA_INSTRUMENT_BABY_SINGING,
    /* 16 */ OCARINA_INSTRUMENT_AMPLIFIED_GUITAR // Related to WEEKEVENTREG_41_20
} OcarinaInstrumentId;

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/audio/effects.h.
#define OCARINA_BTN_INVALID 0xFF

typedef struct OcarinaStaff {
    /* 0x0 */ u8 buttonIndex;
    /* 0x1 */ u8 state; // original name: "status"
    /* 0x2 */ u8 pos;   // original name: "locate"
} OcarinaStaff;         // size = 0x3

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64ocarina.h.
typedef struct OcarinaNote {
    /* 0x0 */ u8 pitch;
    /* 0x2 */ u16 length;
    /* 0x4 */ u8 volume;
    /* 0x5 */ u8 vibrato;
    /* 0x6 */ s8 bend;
    /* 0x7 */ u8 bFlat4Flag;
} OcarinaNote; // size = 0x8

typedef enum OcarinaPitch {
    /* 0x0 */ OCARINA_PITCH_C4,
    /* 0x1 */ OCARINA_PITCH_DFLAT4,
    /* 0x2 */ OCARINA_PITCH_D4,
    /* 0x3 */ OCARINA_PITCH_EFLAT4,
    /* 0x4 */ OCARINA_PITCH_E4,
    /* 0x5 */ OCARINA_PITCH_F4,
    /* 0x6 */ OCARINA_PITCH_GFLAT4,
    /* 0x7 */ OCARINA_PITCH_G4,
    /* 0x8 */ OCARINA_PITCH_AFLAT4,
    /* 0x9 */ OCARINA_PITCH_A4,
    /* 0xA */ OCARINA_PITCH_BFLAT4,
    /* 0xB */ OCARINA_PITCH_B4,
    /* 0xC */ OCARINA_PITCH_C5,
    /* 0xD */ OCARINA_PITCH_DFLAT5,
    /* 0xE */ OCARINA_PITCH_D5,
    /* 0xF */ OCARINA_PITCH_EFLAT5,
    /*  -1 */ OCARINA_PITCH_NONE = 0xFF
} OcarinaPitch;

typedef enum OcarinaRecordingState {
    /*  0 */ OCARINA_RECORD_OFF,
    /*  1 */ OCARINA_RECORD_SCARECROW_LONG,
    /*  2 */ OCARINA_RECORD_SCARECROW_SPAWN,
    /* -1 */ OCARINA_RECORD_REJECTED = 0xFF
} OcarinaRecordingState;

#ifdef __cplusplus
extern "C" OcarinaNote D_006A1886[OCARINA_SONG_MAX][20]; // mm's sOcarinaSongNotes
// mm's OcarinaSongButtons.
typedef struct OcarinaSongButtons {
    /* 0x0 */ u8 numButtons;
    /* 0x1 */ u8 buttonIndex[8];
} OcarinaSongButtons; // size = 0x9

extern "C" u8 D_006A1880[5];                       // mm's sButtonToPitchMap
extern "C" u8 D_006A2AE6[];                        // mm's sPitchToButtonMap
extern "C" OcarinaSongButtons D_006A2AF6[];        // mm's gOcarinaSongButtons
extern "C" OcarinaNote D_006A2BCE[9][20];          // mm's sOoTOcarinaSongNotes
extern "C" u8 D_006A3570[];                        // mm's sOoTOcarinaSongsNumNotes
extern "C" const u8 D_0062791C[];                  // mm's sIsOcarinaSongReserved
extern "C" OcarinaNote D_006A2786[];               // mm's sScarecrowsLongSongNotes
extern "C" void FUN_0011fe20(void* self, s32 arg); // 0x11FE20
#endif

#ifdef __cplusplus
struct Unk193F34;

// The first member of OcarinaMgr: a reference to a sound's player (include/sound/player.h) that may point back at it
// from +8 or +0xC; the method OcarinaMgr's destructor calls clears those and the reference.
class OcarinaMgrUnk00 {
  public:
    void FUN_00155014(void); // 0x155014

    /* 0x0 */ Unk193F34* owner;
};

extern "C" {
u32 FUN_0017c72c(Unk193F34* self);  // 0x17C72C: whether unk_0C is set
void FUN_0015500c(Unk193F34* self); // 0x15500C: calls FUN_00155014 on unk_0C
u32 FUN_005d41dc(Unk193F34* self);  // 0x5D41DC: whether unk_08 is set
void FUN_005d41d0(Unk193F34* self); // 0x5D41D0: calls FUN_00155014 on unk_08
}

// The singleton behind mm's AudioOcarina_* calls, which in MM3D call its methods: the game's COMDAT static at
// 0x7CB2D0 (guard 0x6B0A30). It holds what mm keeps in file statics (sOcarinaFlags, the three staffs). Its name is not
// known.
class OcarinaMgr {
  public:
    static OcarinaMgr& Get() {
        static OcarinaMgr sInstance;
        return sInstance;
    }
    OcarinaMgr();                                                // 0x1CA47C
    ~OcarinaMgr();                                               // 0x1CA5AC
    s32 FUN_0012bd54(void);                                      // 0x12BD54
    void FUN_0012be68(u32 ocarinaFlags);                         // 0x12BE68
    void FUN_0012be74(u32 ocarinaFlags);                         // 0x12BE74
    void SetInstrument(u8 ocarinaInstrumentId);                  // 0x1CFB14
    void SetPlaybackSong(s8 songIndexPlusOne, s8 playbackState); // 0x1D42D4
    void FUN_005a030c(void);                                     // 0x5A030C
    void FUN_005a0364(void);                                     // 0x5A0364
    void FUN_005a064c(s32 arg);                                  // 0x5A064C
    void FUN_005a0700(void);                                     // 0x5A0700
    void FUN_005a070c(s32 arg);                                  // 0x5A070C
    void FUN_005a0754(u32 ocarinaFlags, u8 start);               // 0x5A0754
    void FUN_005a07ec(s32 arg);                                  // 0x5A07EC
    void FUN_005a0814(s32 arg0, s32 arg1);                       // 0x5A0814

    /* 0x00 */ OcarinaMgrUnk00 unk_00;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ u32 unk_0C; // SetInstrument clears it
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ s8 unk_18; // mm's sOcarinaInstrumentId
    /* 0x19 */ char unk_19[0x3];
    /* 0x1C */ u32 ocarinaFlags;
    /* 0x20 */ char unk_20[0x3];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ char unk_24[0x8];
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ char unk_2E[0x2];
    /* 0x30 */ u32 unk_30;
    /* 0x34 */ OcarinaStaff playingStaff;
    /* 0x37 */ OcarinaStaff playbackStaff;
    /* 0x3A */ OcarinaStaff recordingStaff;
    /* 0x3D */ char unk_3D[0x1];
    /* 0x3E */ OcarinaNote unk_3E; // mm's sScarecrowsLongSongSecondNote
    /* 0x46 */ char unk_46[0x2];
    /* 0x48 */ u32 unk_48;
    /* 0x4C */ u32 unk_4C;
    /* 0x50 */ char unk_50[0x18];
    /* 0x68 */ u8 unk_68; // mm's D_801D8530
    /* 0x69 */ u8 unk_69;
    /* 0x6A */ char unk_6A[0xE];
    /* 0x78 */ u8 unk_78; // mm's sRecordSongPos
    /* 0x79 */ char unk_79[0x3];
    /* 0x7C */ f32 unk_7C; // mm's sOcarinaRecordTaskStart
    /* 0x80 */ u8 unk_80;  // mm's sRecordOcarinaPitch
    /* 0x81 */ u8 unk_81;  // mm's sRecordOcarinaVolume
    /* 0x82 */ u8 unk_82;  // mm's sRecordOcarinaVibrato
    /* 0x83 */ s8 unk_83;  // mm's sRecordOcarinaBendIndex
    /* 0x84 */ char unk_84[0x1];
    /* 0x85 */ u8 unk_85; // mm's sRecordOcarinaButtonIndex
    /* 0x86 */ char unk_86[0x1];
    /* 0x87 */ u8 unk_87; // mm's sIsOcarinaInputEnabled
    /* 0x88 */ char unk_88[0x5];
    /* 0x8D */ u8 unk_8D; // mm's sRecordingState
    /* 0x8E */ char unk_8E[0x2];
    /* 0x90 */ u8 unk_90; // mm's sMusicStaffNumNotesPerTest
    /* 0x91 */ u8 unk_91; // mm's sOcarinaStaffPlayingPos
    /* 0x92 */ char unk_92[0x16];
    /* 0xA8 */ u16 unk_A8[OCARINA_SONG_MAX]; // mm's sMusicStaffPos
    /* 0xD8 */ char unk_D8[0x78];
    /* 0x150 */ u32 unk_150[OCARINA_SONG_MAX]; // cleared by 0x1CA3E4 and the constructor
    /* 0x1B0 */ char unk_1B0[0xC];
    /* 0x1BC */ f32 unk_1BC; // mm's sOcarinaUpdateTaskStart
    /* 0x1C0 */ u8 unk_1C0;
    /* 0x1C1 */ char unk_1C1[0x3];
    /* 0x1C4 */ u32 unk_1C4; // mm's sOcarinaWallCounter
    /* 0x1C8 */ u8 unk_1C8;  // mm's sOcarinaMemoryGameAppendPos
    /* 0x1C9 */ u8 unk_1C9;  // mm's sOcarinaMemoryGameEndPos
};
#endif

#endif
