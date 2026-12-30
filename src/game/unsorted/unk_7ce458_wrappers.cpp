/* armcc 5.04 b82 matched TU. */
/* Functions that set, read or call through the singleton at 0x7CE458 (include/unk_7ce458.h). No assert string names
 * the file.
 * Audio_PlaySfx_Transposed (0x4075B8) is from zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0, commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/audio/code_8019AF00.c). MM3D's: sfxId has 32 bits, and PlaySfx takes
 * the two scales by value (0x40761C), 0 for the reverb and -1 last (0x407608 to 0x407610). */
#include "global.h"
#include "unk_7ce458.h"
#include "unk_weak_ref.h"

extern "C" {

void FUN_0011e304(s8 arg) {
    Unk7CE458::Get().unk_04[0].unk_25 = arg;
}

s8 FUN_0016ea5c(void) {
    return Unk7CE458::Get().unk_04[0].unk_25;
}

void FUN_0018a728(u16 muteMask) {
    Unk7CE458::Get().FUN_00145c8c(muteMask);
}

#ifdef NON_MATCHING
// The game builds the address of unk_04 (0x7CE45C) for the three stores, stores in the order unk_15, unk_16, unk_14,
// and holds arg0 in r5; b82 stores through the object's address in field order and holds arg0 in r4.
void FUN_001fbe14(u8 arg0, u8 arg1) {
    Unk7CE458& mgr = Unk7CE458::Get();

    mgr.unk_04[0].unk_15 = arg1;
    mgr.unk_04[0].unk_16 = arg0;
    mgr.unk_04[0].unk_14 = 1;
}
#endif

// mm's Audio_PlaySfx_AtPosWithFreqAndVolume. MM3D keeps one setting, so there is no search for it (0x2247EC), and
// passes the volume and the frequency by value (0x224870, 0x224878).
void FUN_00224794(Vec3f* pos, u32 sfxId, f32 freqScale, f32 volume) {
    Unk7CE458Unk04* sfxSettings = Unk7CE458::Get().unk_04;

    if (sfxSettings != NULL) {
        if (freqScale < 0.75f) {
            sfxSettings->unk_10 = ((freqScale / 0.75f) * 0.25f) + 0.5f;
        } else {
            sfxSettings->unk_10 = freqScale;
        }

        if (sfxSettings->unk_10 > 0.5f) {
            Unk7CE458::Get().PlaySfx(sfxId, pos, 4, sfxSettings->unk_10, volume, 0, -1);
        }
    }
}

f32 FUN_00224738(void) {
    return Unk7CE458::Get().unk_04[0].unk_10;
}

void FUN_0036f1d8(void) {
    Unk7CE458::Get().unk_04[0].unk_0E = 0;
}

void FUN_004070c4(u8 arg) {
    Unk7CE458::Get().unk_04[0].unk_24 = arg;
}

#ifdef NON_MATCHING
// The game loads 0.7f into s16 (saved with vpush) before the getter and moves it to s0 for the call; b82 loads it
// into s0 at the call.
void FUN_001d8aec(Vec3f* pos, u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId + 0x20, pos, 4, 0.7f, 1.0f, 40, -1);
}
#endif

void Audio_PlaySfx_2(u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId, NULL, 0, 1.0f, 1.0f, 0, -1);
}

void FUN_0020347c(Vec3f* pos, u32 sfxId, s32 arg2, f32 arg3) {
    Unk7CE458::Get().FUN_0021b168(pos, sfxId, arg2, arg3);
}

void Audio_PlaySfx_AtPos(Vec3f* pos, u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 0, 1.0f, 1.0f, 0, -1);
}

void FUN_00213a28(Vec3f* pos, u32 sfxId, f32 arg2) {
    Unk7CE458::Get().FUN_0023d51c(arg2);
    Unk7CE458::Get().PlaySfx(sfxId, pos, 0, 1.0f, 1.0f, 0, -1);
}

void FUN_00226094(Vec3f* pos, u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 0, 1.0f, 1.0f, 0, -1);
}

#ifdef NON_MATCHING
// The game sets up the call's arguments first and calls with blne; armcc branches around the call. An inline helper
// doing the NULL test gets the blne, but armcc then sets the 0 argument with movne where the game uses mov.
u16 FUN_002b9ae4(void) {
    UnkWeakRef ref(&Unk7CE458::Get().unk_04[0].unk_18);
    s16 value;

    if (ref.obj != NULL) {
        FUN_0060bbc4(ref.obj, 0, &value);
    }
    if (value != 0) {
        return value;
    }
    return 0xFF;
}
#endif

void FUN_002b9b94(Vec3f* pos) {
    Unk7CE458::Get().PlaySfx(0x100025C, pos, 0, 1.0f, 1.0f, 0, -1);
}

void FUN_002ea8dc(Vec3f* pos, u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 0, 1.0f, 1.0f, 0, -1);
}

void FUN_0032d954(Vec3f* pos, u32 sfxId, s32 arg2) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 4, 1.0f, 1.0f, arg2, -1);
}

// mm's: AudioSfx_PlaySfx with the frequency of a semitone.
void Audio_PlaySfx_Transposed(Vec3f* pos, u32 sfxId, s8 semitone) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 4, gPitchFrequencies[semitone + 39], 1.0f, 0, -1);
}

void FUN_00407658(Vec3f* pos, u32 sfxId, f32 volume) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 4, 1.0f, volume, 0, -1);
}

void FUN_003db538(Vec3f* pos, u32 sfxId) {
    Unk7CE458::Get().PlaySfx(sfxId, pos, 0, 1.0f, 1.0f, 0, -1);
}

#ifdef NON_MATCHING
// The game stores -0x80 (mvn) through the address of unk_04 (0x7CE45C); b82 stores 0x80 through the object's address.
void FUN_00464b0c(s32 arg) {
    Unk7CE458::Get().unk_04[0].unk_17 = arg ? 0x80 : 0;
}
#endif
}
