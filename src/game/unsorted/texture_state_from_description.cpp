/* armcc 5.04 b82. */
/* FUN_0017db80 (0x17DB80) is NON_MATCHING: see the comment on it. Written from the game's code. */
#include "global.h"
#include "grezzo/gpu_command_buffer.h"
#include "unk_17db80.h"

extern "C" {

#ifdef NON_MATCHING
// 8 words off: the order in which the game loads the arguments of the last two calls (0x17DBC8, 0x17DBDC).
void FUN_0017db80(Unk17DB80* self, const Unk17DB80Data* data) {
    self->unk_00 = data;
    if (data == NULL) {
        return;
    }
    FUN_00167ad4(&self->unk_08, self->unk_08.unk_1, data->unk_04);
    self->unk_18 = self->unk_00->unk_20;
    self->unk_1C = self->unk_00->unk_10;
    self->unk_1E = self->unk_00->unk_12;
    self->unk_24 = FUN_001672f8(data->unk_08, data->unk_0C);

    u16 kind = self->unk_00->unk_00;

    self->unk_20 = FUN_0016722c(0, kind);
    self->unk_04 = kind;
}
#endif
}
