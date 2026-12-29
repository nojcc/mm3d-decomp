#ifndef UNK_VOICES_H
#define UNK_VOICES_H

#include "types.h"

// The sound voices: each has two copies of its data and status, and dataIndex and statusIndex pick the current ones.
typedef struct UnkVoiceData {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk_04[0x31];
    /* 0x35 */ char unk_35[0x3];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u16 unk_3A;
    /* 0x3C */ u16 unk_3C;
    /* 0x3E */ u16 unk_3E;
    /* 0x40 */ u16 unk_40;
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u16 unk_44;
    /* 0x46 */ u16 unk_46;
    /* 0x48 */ u16 unk_48;
    /* 0x4A */ char unk_4A[0x56];
    /* 0xA0 */ u16 unk_A0;
    /* 0xA2 */ u16 unk_A2;
    /* 0xA4 */ char unk_A4[0xC];
    /* 0xB0 */ u32 unk_B0;
    /* 0xB4 */ char unk_B4[0x8];
    /* 0xBC */ u16 unk_BC;
    /* 0xBE */ u16 unk_BE;
} UnkVoiceData;

typedef struct UnkVoiceStatus {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u16 unk_8;
} UnkVoiceStatus;

// One of the main record's two parts, and what FUN_001b4840 copies into it; the flags say which fields to take.
typedef struct UnkVoiceMainPart {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
} UnkVoiceMainPart; // size = 0x14

// One of the two longer parts after them, and what FUN_001b4994 copies into it; the flags say which fields to take.
typedef struct UnkVoiceMainLongPart {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ char unk_04[0x2];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ u16 unk_28;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ u16 unk_2C;
    /* 0x2E */ u16 unk_2E;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
} UnkVoiceMainLongPart; // size = 0x34

// What the main record's flags are about.
typedef struct UnkVoiceMainData {
    /* 0x00 */ char unk_00[0x16];
    /* 0x16 */ u16 unk_16;
    /* 0x18 */ char unk_18[0x2];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ char unk_1C[0x2];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ char unk_20[0x8];
    /* 0x28 */ UnkVoiceMainPart parts[2];
    /* 0x50 */ UnkVoiceMainLongPart longParts[2];
    /* 0xB8 */ u16 unk_B8;
    /* 0xBA */ char unk_BA[0x2];
    /* 0xBC */ u32 unk_BC; // more flags
} UnkVoiceMainData;

typedef struct UnkVoiceMain {
    /* 0x00 */ u32 flags;
    /* 0x04 */ UnkVoiceMainData data;
} UnkVoiceMain;

struct Unk1DA138; // a voice

typedef struct Unk1D615C {
    /* 0x00 */ char unk_00[0x68];
    /* 0x68 */ struct Unk1DA138* voice;
} Unk1D615C;

typedef struct UnkVoices {
    /* 0x0000 */ char unk_0000[0x10A0];
    /* 0x10A0 */ UnkVoiceMain* main[4];
    /* 0x10B0 */ UnkVoiceData* data[2][24];
    /* 0x1170 */ UnkVoiceStatus* status[2][24];
    /* 0x1230 */ char unk_1230[0xC0];
    /* 0x12F0 */ s32* unk_12F0[2][2]; // the samples of each channel, by statusIndex
    /* 0x1300 */ char unk_1300[0x1A];
    /* 0x131A */ u16 dataIndex;
    /* 0x131C */ u16 statusIndex;
    /* 0x131E */ u16 mainIndex;
    /* 0x1320 */ char unk_1320[0x2BC];
    /* 0x15DC */ Unk1D615C* unk_15DC[24];
} UnkVoices;

extern "C" {
extern UnkVoices D_007C1754;

void FUN_00162efc(UnkVoices* self, bool on);                               // 0x162EFC
void FUN_0016332c(UnkVoices* self, bool arg1);                             // 0x16332C
void FUN_0017aee0(UnkVoices* self, s32 value);                             // 0x17AEE0
bool FUN_0017af24(UnkVoices* self, u32 value);                             // 0x17AF24
bool FUN_0017b108(UnkVoices* self, s32 value);                             // 0x17B108
bool FUN_0017b150(UnkVoices* self, u32 value);                             // 0x17B150
bool FUN_001b4840(UnkVoices* self, s32 index, UnkVoiceMainPart* part);     // 0x1B4840
bool FUN_001b4994(UnkVoices* self, s32 index, UnkVoiceMainLongPart* part); // 0x1B4994
void FUN_001cbb40(struct Unk1DA138* voice);                                // 0x1CBB40
void FUN_001d0628(UnkVoices* self);                                        // 0x1D0628
void FUN_001d0760(UnkVoices* self);                                        // 0x1D0760
bool FUN_001d0868(UnkVoices* self, s64 nanoseconds); // 0x1D0868: waits for a frame, for that long at most
void FUN_001d08f0(UnkVoices* self);                  // 0x1D08F0: waits for a frame
void FUN_001d615c(UnkVoices* self);                  // 0x1D615C
void FUN_001d6308(UnkVoices* self);                  // 0x1D6308
void FUN_001da138(struct Unk1DA138* voice);          // 0x1DA138
bool FUN_001de1bc(UnkVoices* self, s32 voice);       // 0x1DE1BC
}

#endif
