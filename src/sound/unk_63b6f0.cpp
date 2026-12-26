/* RVCT 4.1 b1049 matched TU. */
/* The class at vtable 0x63B6F0 (include/grezzo/class_0063b6f0.h), which carries out a sequence's commands: slot 0
 * (0x60D484) does one that sets something, for the track, for its voice or, over 0xFF, in a variable; slot 1 (0x60E1E8)
 * passes its arguments on. No assert string names the file, so the name is a placeholder. Written from the game's
 * code. */
#include "grezzo/class_0063b6f0.h"

#include "sound/player.h"

void Unk63B6F0::vfunc_00(Unk63B520* track, u32 command, s32 arg1, s32 arg2) {
    Unk63B520State& state = track->state;
    Unk1B5E04* voice = track->voice;
    Unk1B5E04Levels& levels = voice->unk_74;

    if (command <= 0xFF) {
        switch (command) {
            case 0xE1:
                levels.unk_2 = SoundClamp<s32>(arg1, 0, 1023);
                break;
            case 0x81:
                if (arg1 < 0x10000) {
                    state.unk_68 = (u16)arg1;
                }
                break;
            case 0xDD:
                track->FUN_005d7ed0((u8)arg1);
                break;
            case 0xC1:
                state.unk_70.Start(arg1, arg2);
                break;
            case 0xD5:
                state.unk_76.Start(arg1, arg2);
                break;
            case 0xC2:
                levels.unk_4.Start(arg1, arg2);
                break;
            case 0xC3:
                state.unk_D8 = arg1;
                break;
            case 0xC4:
                state.unk_88.Start(arg1, arg2);
                break;
            case 0xC5:
                state.unk_D5 = arg1;
                break;
            case 0xC0:
                state.unk_7C.Start(arg1 - 64, arg2);
                break;
            case 0xDC:
                state.unk_D6 = arg1 - 64;
                break;
            case 0xD7:
                state.unk_82.Start(arg1, arg2);
                break;
            case 0xC6:
                state.unk_D9 = arg1;
                break;
            case 0xC7:
                state.reader.unk_9 = arg1 != 0;
                break;
            case 0xBF:
                state.unk_5D = arg1 != 0;
                break;
            case 0xCF:
                state.unk_DB = arg1;
                break;
            case 0xCA:
                state.unk_90[0].unk_0 = (u8)arg1 / 128.0f;
                break;
            case 0xCB:
                state.unk_90[0].unk_4 = (u8)arg1 * 0.390625f;
                break;
            case 0xE4: {
                s16 period = arg1;

                if (period == 0) {
                    state.unk_90[0].unk_4 = 0.0f;
                } else {
                    state.unk_90[0].unk_4 = 100.0f / period;
                }
                break;
            }
            case 0xCD:
                state.unk_90[0].unk_C = arg1;
                break;
            case 0xE0:
                state.unk_90[0].unk_8 = arg1 * 5;
                break;
            case 0xCC:
                state.unk_D0[0] = arg1;
                break;
            case 0xBE:
                state.unk_90[0].unk_D = arg1;
                break;
            case 0xBD:
                state.unk_90[0].unk_E = arg1;
                break;
            case 0xE3:
                state.unk_6C = arg1 / 64.0f;
                break;
            case 0xD0:
                state.unk_DC[0] = arg1;
                break;
            case 0xD1:
                state.unk_DC[1] = arg1;
                break;
            case 0xD2:
                state.unk_DC[2] = arg1;
                break;
            case 0xD3:
                state.unk_DC[3] = arg1;
                break;
            case 0xB1:
                state.unk_E0 = (u8)arg1;
                break;
            case 0xFB: // back to the voices' own envelope
                state.unk_DC[0] = 0xFF;
                state.unk_DC[1] = 0xFF;
                state.unk_DC[2] = 0xFF;
                state.unk_DC[3] = 0xFF;
                state.unk_E0 = 0xFF;
                break;
            case 0xDF:
                state.unk_66 = (u8)arg1 >= 64;
                break;
            case 0xC8:
                state.reader.unk_A = arg1 != 0;
                FUN_005d7a74(track, -1);
                track->FUN_005d79bc();
                break;
            case 0xB2:
                state.reader.unk_B = arg1 != 0;
                if (state.reader.unk_B) {
                    FUN_005d7a74(track, -1);
                    track->FUN_005d79bc();
                }
                break;
            case 0xC9:
                state.unk_65 = true;
                state.unk_DA = arg1 + state.unk_D8;
                break;
            case 0xCE:
                state.unk_65 = arg1 != 0;
                break;
            case 0xD8:
                state.unk_E8 = (arg1 - 64) / 64.0f;
                break;
            case 0xD9:
                state.unk_E4 = arg1;
                break;
            case 0xDA:
                state.unk_E5 = arg1;
                break;
            case 0xDB:
                state.unk_E3 = arg1;
                break;
            case 0xB0:
                levels.unk_1 = arg1;
                break;
            case 0xB3:
                state.unk_D4 = arg1;
                break;
            case 0xB4:
                state.unk_E2 = arg1;
                break;
            case 0xB5:
                state.unk_EC = arg1 / 127.0f;
                break;
            case 0xB6:
                state.unk_67 = arg1;
                break;
            case 0xD6: // looks the variable up and does nothing with it
                if (D_006B08D8) {
                    voice->GetVariable(track, arg1);
                }
                break;
            case 0x88: { // starts another of the voice's tracks
                Unk63B520* other = FUN_001c3d70(voice, arg1);

                if (other != NULL && other != track) {
                    FUN_001d0f28(other);
                    FUN_001cc680(other, state.reader.data, arg2);
                    FUN_001cc690(other);
                }
                break;
            }
            case 0x89: // a jump
                state.reader.position = state.reader.data + arg1;
                break;
            case 0x8A: { // a call
                if (state.IsStackFull()) {
                    break;
                }
                Unk63B520Return& entry = state.stack[state.depth];

                entry.position = state.reader.position;
                entry.isLoop = false;
                state.depth++;
                state.reader.position = state.reader.data + arg1;
                break;
            }
            case 0xFD: { // the end of a call, and of the loops inside it
                Unk63B520Return* entry = NULL;

                while (state.depth != 0) {
                    state.depth--;
                    if (!state.stack[state.depth].isLoop) {
                        entry = &state.stack[state.depth];
                        break;
                    }
                }
                if (entry == NULL) {
                    break;
                }
                state.reader.position = entry->position;
                break;
            }
            case 0xD4: // the start of a loop
                if (state.IsStackFull()) {
                    break;
                }
                state.PushLoop(true, arg1);
                break;
            case 0xFC:
                state.EndLoop();
                break;
        }
    } else if (command < 0x10000) {
        u32 extended = command & 0xFF;
        volatile s16* variable = NULL;

        if ((extended & 0xF0) == 0x80 || (extended & 0xF0) == 0x90) {
            variable = voice->GetVariable(track, arg1);
            if (variable == NULL) {
                return;
            }
        }
        switch (extended) {
            case 0x80:
                *variable = arg2;
                break;
            case 0x81:
                *variable += (s16)arg2;
                break;
            case 0x82:
                *variable -= (s16)arg2;
                break;
            case 0x83:
                *variable *= (s16)arg2;
                break;
            case 0x84:
                if (arg2 != 0) {
                    *variable /= (s16)arg2;
                }
                break;
            case 0x85:
                if (arg2 >= 0) {
                    *variable <<= arg2;
                } else {
                    *variable = *variable >> -arg2;
                }
                break;
            case 0x86: { // a random number up to arg2, on its side of 0
                bool isNegative = false;

                if (arg2 < 0) {
                    isNegative = true;
                    arg2 = (s16)-arg2;
                }
                s32 random = FUN_00194720();

                random *= arg2 + 1;
                random >>= 16;
                if (isNegative) {
                    random = -random;
                }
                *variable = random;
                break;
            }
            case 0x87:
                *variable &= arg2;
                break;
            case 0x88:
                *variable |= arg2;
                break;
            case 0x89:
                *variable ^= arg2;
                break;
            case 0x8A:
                *variable = ~arg2;
                break;
            case 0x8B:
                if (arg2 != 0) {
                    *variable %= arg2;
                }
                break;
            case 0x90:
                state.reader.flag = *variable == arg2;
                break;
            case 0x91:
                state.reader.flag = *variable >= arg2;
                break;
            case 0x92:
                state.reader.flag = *variable > arg2;
                break;
            case 0x93:
                state.reader.flag = *variable <= arg2;
                break;
            case 0x94:
                state.reader.flag = *variable < arg2;
                break;
            case 0x95:
                state.reader.flag = *variable != arg2;
                break;
            case 0xE0:
                voice->FUN_005d9e14(arg1, track);
                break;
            case 0xA2:
                state.unk_90[1].unk_0 = (u8)arg1 / 128.0f;
                break;
            case 0xA3:
                state.unk_90[1].unk_4 = (u8)arg1 * 0.390625f;
                break;
            case 0xE1:
                state.unk_90[1].unk_8 = arg1 * 5;
                break;
            case 0xE2: {
                s16 period = arg1;

                if (period == 0) {
                    state.unk_90[1].unk_4 = 0.0f;
                } else {
                    state.unk_90[1].unk_4 = 100.0f / period;
                }
                break;
            }
            case 0xA1:
                state.unk_90[1].unk_E = arg1;
                break;
            case 0xA4:
                state.unk_D0[1] = arg1;
                break;
            case 0xA5:
                state.unk_90[1].unk_C = arg1;
                break;
            case 0xA0:
                state.unk_90[1].unk_D = arg1;
                break;
            case 0xA8:
                state.unk_90[2].unk_0 = (u8)arg1 / 128.0f;
                break;
            case 0xA9:
                state.unk_90[2].unk_4 = (u8)arg1 * 0.390625f;
                break;
            case 0xE3:
                state.unk_90[2].unk_8 = arg1 * 5;
                break;
            case 0xE4: {
                s16 period = arg1;

                if (period == 0) {
                    state.unk_90[2].unk_4 = 0.0f;
                } else {
                    state.unk_90[2].unk_4 = 100.0f / period;
                }
                break;
            }
            case 0xA7:
                state.unk_90[2].unk_E = arg1;
                break;
            case 0xAA:
                state.unk_D0[2] = arg1;
                break;
            case 0xAB:
                state.unk_90[2].unk_C = arg1;
                break;
            case 0xA6:
                state.unk_90[2].unk_D = arg1;
                break;
            case 0xAE:
                state.unk_90[3].unk_0 = (u8)arg1 / 128.0f;
                break;
            case 0xAF:
                state.unk_90[3].unk_4 = (u8)arg1 * 0.390625f;
                break;
            case 0xE5:
                state.unk_90[3].unk_8 = arg1 * 5;
                break;
            case 0xE6: {
                s16 period = arg1;

                if (period == 0) {
                    state.unk_90[3].unk_4 = 0.0f;
                } else {
                    state.unk_90[3].unk_4 = 100.0f / period;
                }
                break;
            }
            case 0xAD:
                state.unk_90[3].unk_E = arg1;
                break;
            case 0xB0:
                state.unk_D0[3] = arg1;
                break;
            case 0xB1:
                state.unk_90[3].unk_C = arg1;
                break;
            case 0xAC:
                state.unk_90[3].unk_D = arg1;
                break;
        }
    }
}

void Unk63B6F0::vfunc_04(void* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    FUN_005d7bc0(arg0, arg1, arg2, arg3, arg4);
}
