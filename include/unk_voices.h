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

typedef struct UnkVoiceMain {
    /* 0x00 */ u32 flags;
    /* 0x04 */ char unk_04[0x16];
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ char unk_1C[0x2];
    /* 0x1E */ u16 unk_1E;
} UnkVoiceMain;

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
} UnkVoices;

extern "C" {
extern UnkVoices D_007C1754;

void FUN_00162efc(UnkVoices* self, bool on);         // 0x162EFC
void FUN_0016332c(UnkVoices* self, bool arg1);       // 0x16332C
bool FUN_0017b108(UnkVoices* self, s32 value);       // 0x17B108
void FUN_001d0628(UnkVoices* self);                  // 0x1D0628
void FUN_001d0760(UnkVoices* self);                  // 0x1D0760
bool FUN_001d0868(UnkVoices* self, s64 nanoseconds); // 0x1D0868: waits for a frame, for that long at most
void FUN_001d08f0(UnkVoices* self);                  // 0x1D08F0: waits for a frame
}

#endif
