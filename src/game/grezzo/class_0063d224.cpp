/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63D224 (include/grezzo/class_0063d224.h): slots 0 and 1, how many elements its list has and one
 * of them, and most of the methods the text parser calls, each with a copy for the second base. The destructor is not
 * defined here, so this file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart.
 * The constructor (0x135374) empties the element pool and has FUN_001454b8 clear the rest. */
#include "global.h"

// The header's Make uses it, so it comes first.
inline void* operator new(size_t, void* memory) throw() {
    return memory;
}

#include "grezzo/class_0063d224.h"

Unk63D224::Unk63D224() {
    pool.buffer = NULL;
    pool.size = 0;
    pool.used = 0;
    pool.list = NULL;
    pool.count = 0;
    FUN_001454b8(this);
}

s32 Unk63D224::vfunc_00() {
    return pool.count;
}

void* Unk63D224::vfunc_04(s32 index) {
    return pool.list[index];
}

void Unk63D224::AddNumber(s32 value) {
    u32 size = FUN_00608a44(NULL, 0, FUN_006091fc(), language, value);
    void* data = Alloc(size);

    if (data == NULL) {
        Fail();
        return;
    }
    size = FUN_00608a44(data, size, FUN_006091fc(), language, value);

    UnkEncodedString text(FUN_006091fc(), data, size);

    AddText(&text);
}

void Unk63D224::vfunc_10(UnkMessageParser* parser) {
    this->parser = parser;
    unk_40 = 11;
}

void Unk63D224::vfunc_14(s32 arg) {
    unk_44 = unk_44 || arg;
    parser = NULL;
}

void Unk63D224::vfunc_18(const UnkEncodedString* text) {
    UnkEncodedString copy;

    if (!Copy(text, &copy)) {
        Fail();
        return;
    }
    AddText(&copy);
}

void Unk63D224::vfunc_1C() {
    Unk63D470* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_20() {
    Unk63D500* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_24() {
    UnkEncodedString text;

    values->vfunc_00(&text);
    AddText(&text);
}

void Unk63D224::vfunc_28() {
    FUN_00607f70(values->vfunc_04());
}

void Unk63D224::vfunc_2C() {
    FUN_00608268(values->vfunc_08());
}

void Unk63D224::vfunc_30() {
    AddNumber(values->vfunc_0C());
}

void Unk63D224::vfunc_34() {
    AddNumber(values->vfunc_10());
}

void Unk63D224::vfunc_38() {
    AddNumber(values->vfunc_14());
}

void Unk63D224::vfunc_3C() {
    AddNumber(values->vfunc_18());
}

void Unk63D224::vfunc_40() {
    AddNumber(values->vfunc_1C());
}

void Unk63D224::vfunc_44() {
    AddMessage(values->vfunc_20() + 20000);
}

void Unk63D224::vfunc_48() {
    AddNumber(values->vfunc_24(0));
}

void Unk63D224::vfunc_4C() {
    AddNumber(values->vfunc_24(1));
}

void Unk63D224::vfunc_50() {
    AddNumber(values->vfunc_24(2));
}

void Unk63D224::vfunc_54() {
    AddNumber(values->vfunc_24(3));
}

void Unk63D224::vfunc_58() {
    AddNumber(values->vfunc_28());
}

#ifdef NON_MATCHING
// 2 words off here and in vfunc_60 and vfunc_68, order only: the game loads values before it makes room on the stack.
void Unk63D224::vfunc_5C(s32 arg) {
    u16 digits[8];

    FUN_0010030c(digits, 8, (const u16*)L"%03d", values->vfunc_2C(arg));

    u32 size = FUN_0010048a(digits) * sizeof(u16) + sizeof(u16);
    u16* data = (u16*)Alloc(size);

    if (data == NULL) {
        Fail();
        return;
    }
    memcpy(data, digits, size);
    if (FUN_00196c24(language)) {
        for (s32 i = 0; data[i] != 0; i++) {
            data[i] = FUN_00608e78(data[i]);
        }
    }

    UnkEncodedString text(data);

    AddText(&text);
}

void Unk63D224::vfunc_60() {
    u16 digits[8];

    FUN_0010030c(digits, 8, (const u16*)L"%03d", values->vfunc_30());

    u32 size = FUN_0010048a(digits) * sizeof(u16) + sizeof(u16);
    u16* data = (u16*)Alloc(size);

    if (data == NULL) {
        Fail();
        return;
    }
    memcpy(data, digits, size);
    if (FUN_00196c24(language)) {
        for (s32 i = 0; data[i] != 0; i++) {
            data[i] = FUN_00608e78(data[i]);
        }
    }

    UnkEncodedString text(data);

    AddText(&text);
}
#endif

void Unk63D224::vfunc_64() {
    AddNumber(values->vfunc_34());
}

#ifdef NON_MATCHING
void Unk63D224::vfunc_68() {
    u16 digits[8];

    FUN_0010030c(digits, 8, (const u16*)L"%05d", values->vfunc_38());

    u32 size = FUN_0010048a(digits) * sizeof(u16) + sizeof(u16);
    u16* data = (u16*)Alloc(size);

    if (data == NULL) {
        Fail();
        return;
    }
    memcpy(data, digits, size);
    if (FUN_00196c24(language)) {
        for (s32 i = 0; data[i] != 0; i++) {
            data[i] = FUN_00608e78(data[i]);
        }
    }

    UnkEncodedString text(data);

    AddText(&text);
}
#endif

void Unk63D224::vfunc_6C(s32 arg) {
    s32 value = values->vfunc_3C(arg);
    u32 id = value + 20020;
    UnkMessageEntry entry;

    if (!FUN_001bdc70(&table, id, &entry)) {
        Fail();
        return;
    }

    const UnkEncodedString* text = &entry.text[language];

    if (text->data == NULL) {
        Fail();
        return;
    }

    s32 oldColour = unk_40;
    s32 colour = D_0061FAA8[value];

    vfunc_100(colour);

    UnkMessageParser parser;

    Message_ParseText(&parser, text, this);
    vfunc_100(oldColour);
}

void Unk63D224::vfunc_70() {
    AddNumber(values->vfunc_40() / 60);
}

void Unk63D224::vfunc_74() {
    FUN_00607c18(values->vfunc_40());
}

void Unk63D224::vfunc_78() {
    FUN_00607c18(values->vfunc_40() % 1440);
}

void Unk63D224::vfunc_7C() {
    AddNumber(values->vfunc_44());
}

void Unk63D224::vfunc_80() {
    AddNumber(values->vfunc_48());
}

void Unk63D224::vfunc_84() {
    s32 value = values->vfunc_58();

    if (value == 0x7FFFFFFF) {
        return;
    }
    AddNumber(value);

    Unk63D71C* element;

    if (!pool.Make(&element)) {
        Fail();
    }
}

void Unk63D224::vfunc_88() {
    UnkEncodedString text;

    text.data = values->vfunc_5C();
    AddText(&text);

    Unk63D658* element;

    if (!pool.Make(&element)) {
        Fail();
    }
}

void Unk63D224::vfunc_8C() {
    FUN_00608268(values->vfunc_4C());
}

void Unk63D224::vfunc_90(s32 arg) {
    FUN_00608268(values->vfunc_50(arg));
}

void Unk63D224::vfunc_94() {
    AddNumber(values->vfunc_54());
}

void Unk63D224::vfunc_98(u16 arg, const UnkEncodedString* one, const UnkEncodedString* many) {
    UnkEncodedString copy;

    if (!FUN_0060946c(language, FUN_00612b28(arg))) {
        if (!Copy(one, &copy)) {
            Fail();
            return;
        }
    } else {
        if (!Copy(many, &copy)) {
            Fail();
            return;
        }
    }
    AddText(&copy);
}

void Unk63D224::vfunc_9C() {
    AddNumber(values->vfunc_60());
}

#ifdef NON_MATCHING
// 4 words off in the copy for the second base, the only one the game has: registers only.
void Unk63D224::vfunc_A0(s32 arg) {
    s32 flag = (arg >> 15) & 1;
    u32 one = 22400;
    u32 many = 22450;
    s32 number = FUN_00612b28(arg & 0x7FFF);

    if (number < 0) {
        number = 0;
    } else if (number > 30) {
        number = 30;
    }
    AddMessage((flag ? one : many) + number);
}
#endif

void Unk63D224::vfunc_A4() {
    UnkEncodedString text;

    values->vfunc_64(&text);
    AddText(&text);
}

void Unk63D224::vfunc_A8() {
    AddMessage(values->vfunc_68() + 23200);
}

void Unk63D224::vfunc_AC(s32 arg) {
    Unk63D6AC* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_B0(s32 arg) {
    Unk63D0A4* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_B4() {
    Unk63D674* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_B8() {
    Unk63D554* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_BC(s32 frames, s8 arg) {
    Unk63D6E4* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->frames = frames;
    element->arg = arg;
}

#ifdef NON_MATCHING
// 10 words off: the game loads the pool's fields one by one, armcc steps a pointer to them and uses LDM.
void Unk63D224::vfunc_C0(s8 arg) {
    Unk63D088* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}
#endif

void Unk63D224::vfunc_C4() {
    Unk63D06C* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_C8(s32 arg) {
    Unk63D184* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_CC() {
    Unk63D690* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_D0(s32 arg) {
    Unk63D444* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_D4() {
    Unk63D754* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_D8(s8 arg) {
    Unk63D538* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_DC(s32 arg) {
    Unk63CF98* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_E0(s32 arg) {
    Unk63D770* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
}

void Unk63D224::vfunc_E4() {
    Unk63D738* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_E8() {
    Unk63D7A8* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_EC() {
    Unk63D7C4* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_F0() {
    Unk63D7E0* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_F4() {
    Unk63D63C* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_F8() {
    Unk63D78C* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

void Unk63D224::vfunc_FC() {
    Unk63D700* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}

#ifdef NON_MATCHING
// This copy matches; the one for the second base (0x616C64) is 10 words off, as vfunc_C0.
void Unk63D224::vfunc_100(s32 arg) {
    Unk63D0D8* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->arg = arg;
    unk_40 = arg;
}

// 19 words off: the game loads the pool's fields one by one, armcc uses LDRD.
void Unk63D224::vfunc_104(const UnkEncodedString* text) {
    UnkEncodedString copy;
    Unk63D6C8* element;

    if (!pool.Make(&element) || !Copy(text, &copy)) {
        Fail();
        return;
    }
    element->text = copy;
}

// 10 words off, as vfunc_C0.
void Unk63D224::vfunc_108() {
    Unk63D608* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
}
#endif

void Unk63D224::vfunc_10C() {
    unk_44 = true;
}
