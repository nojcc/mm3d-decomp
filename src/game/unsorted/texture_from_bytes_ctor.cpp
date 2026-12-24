/* armcc 5.04 b82 matched TU. */
/* Texture_InitFromCtxb (0x124D6C): the texture object's constructor from a ctxb file's bytes. Written from the game's
 * code. */
#include "grezzo/class_0063badc.h"
#include "grezzo/class_0063cedc.h"

Unk63BADC::Unk63BADC(void* data, u32 unk50, bool unk54) : unk_4C(0), unk_50(0), unk_54(unk54) {
    memset(header, 0, sizeof(header));
    if (unk50 != 0) {
        unk_50 = unk50;
    }
    Texture_Load(this, data);
}
