/* armcc 5.04 b82 matched TU. */
/* Unk63D224::Parse (0x1B89D4) of the message set (include/grezzo/class_0063d224.h): empties the set, finds the message
 * with this id and parses its text. It empties the pool in place, as FUN_001454b8 does. Written from the game's code:
 * no zeldaret counterpart, and no assert string names the file. */
#include "global.h"

// The header's Make uses it, so it comes first.
inline void* operator new(size_t, void* memory) throw() {
    return memory;
}

#include "grezzo/class_0063d224.h"

bool Unk63D224::Parse(u32 id, s32 language, UnkMessageValues* values) {
    if (pool.buffer != NULL) {
        s32 i;

        for (i = 0; i < pool.count; i++) {
            pool.list[i]->~UnkMessageElement();
        }
        memset(pool.buffer, 0, pool.size);
        pool.used = 0;
        pool.count = 0;
    }

    UnkMessageEntry entry;

    if (!FUN_001bdc70(&table, id, &entry)) {
        return false;
    }

    const UnkEncodedString* text = &entry.text[language];

    if (text->data == NULL) {
        return false;
    }

    this->language = language;
    this->values = values;
    this->id = id;
    unk_45 = entry.unk_14 >= 0;
    unk_46 = entry.unk_06;
    unk_47 = entry.unk_05 == 0;
    unk_48 = entry.unk_04;

    UnkMessageParser parser;
    bool parsed = Message_ParseText(&parser, text, this);

    this->values = NULL;
    if (!parsed) {
        return false;
    }
    return !unk_44;
}
