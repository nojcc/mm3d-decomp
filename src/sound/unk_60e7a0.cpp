/* RVCT 4.1 b1049 matched TU. */
/* FUN_0060e7a0 (0x60E7A0): reads an argument of a sequence's command. Its kind says how it is stored: 1 a byte, 2 two
 * bytes, 3 seven bits a byte, 4 a random number between two, 5 a variable's number. Written from the game's code. */
#include "sound/voice.h"

static inline u8 ReadByte(const u8** position) {
    return *(*position)++;
}

static inline u16 ReadShort(const u8** position) {
    u16 value = ReadByte(position);

    value <<= 8;
    value |= ReadByte(position);
    return value;
}

static inline s32 ReadVariable(const u8** position) {
    s32 value = 0;
    u8 byte;

    do {
        byte = ReadByte(position);
        value = (value << 7) | (byte & 0x7F);
    } while (byte & 0x80);
    return value;
}

extern "C" {

s32 FUN_0060e7a0(void* self, const u8** position, Unk1B5E04* voice, Unk63B520* track, s32 kind) {
    s32 value = 0;

    switch (kind) {
        case 0:
            break;
        case 1:
            value = ReadByte(position);
            break;
        case 2:
            value = ReadShort(position);
            break;
        case 3:
            value = ReadVariable(position);
            break;
        case 5: {
            u8 index = ReadByte(position);
            volatile s16* variable = voice->GetVariable(track, index);

            if (variable != NULL) {
                value = *variable;
            }
            break;
        }
        case 4: {
            s32 min = (s16)ReadShort(position);
            s32 max = (s16)ReadShort(position);
            s32 random = FUN_00194720();

            random *= max - min + 1;
            random >>= 16;
            random += min;
            value = random;
            break;
        }
    }
    return value;
}
}
