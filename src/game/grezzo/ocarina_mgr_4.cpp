/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/audio/code_8019AF00.c: OcarinaMgr::SetInstrument (0x1CFB14, include/z3Docarina.h) is AudioOcarina_SetInstrument.
 * MM3D's: an unchanged id returns, where mm goes on for OCARINA_INSTRUMENT_DEFAULT (0x1CFB24), but 0xF0 never
 * counts as unchanged, as the kept id is read signed (0x1CFB1C); no channel is
 * told the id; turned off, it also calls FUN_001ca0dc with 127 (0x1CFB80); the id 0xF0, whose meaning is not known,
 * only resets (0x1CFB34, 0x1CFB90); otherwise three more members are cleared (0x1CFB44 to 0x1CFB4C) and FUN_001ca0dc
 * is called with 20 where mm has two calls that lower the volume (0x1CFB6C). */
#include "global.h"

void OcarinaMgr::SetInstrument(u8 ocarinaInstrumentId) {
    if (unk_18 != ocarinaInstrumentId) {
        unk_18 = ocarinaInstrumentId;

        if (ocarinaInstrumentId == OCARINA_INSTRUMENT_OFF) {
            FUN_001ca3e4(this);
            FUN_001ca0dc(this, 127);
        } else if (ocarinaInstrumentId == 0xF0) {
            FUN_001ca3e4(this);
        } else {
            unk_10 = 0;
            unk_14 = 0;
            unk_4C = 0;
            unk_0C = 0;
            FUN_001ca37c(this);
            unk_48 = unk_10;
            FUN_001ca0dc(this, 20);
        }
    }
}
