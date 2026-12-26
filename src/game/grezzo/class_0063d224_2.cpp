/* armcc 5.04 b82 matched TU. */
/* What the class at vtable 0x63D224 (include/grezzo/class_0063d224.h) builds its elements with: room for their text, a
 * run of characters and a number. Its virtual methods are in class_0063d224.cpp. No assert string names the file, so
 * the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "global.h"

// The header's Make uses it, so it comes first.
inline void* operator new(size_t, void* memory) throw() {
    return memory;
}

#include "grezzo/class_0063d224.h"

#ifdef NON_MATCHING
// 10 words off: registers, and the game takes the used size off the buffer's size before it adds the buffer.
void* Unk63D224::Alloc(u32 size) {
    u32 bytes = (size + 3) & ~3;
    u32 pointers = pool.count * 4;
    char* top = pool.buffer + (pool.size - pool.used);
    u32 room = pool.size - pool.used - pointers;

    if (bytes > room) {
        return NULL;
    }
    pool.used += bytes;
    return top - bytes;
}

// 22 words off: the game loads the pool's fields one by one, armcc uses LDM.
void Unk63D224::AddText(const UnkEncodedString* text) {
    Unk63D51C* element;

    if (!pool.Make(&element)) {
        Fail();
        return;
    }
    element->text = *text;
    element->length = FUN_00613968(&element->text);
}
#endif

s32 Unk63D224::FUN_00612b28(s32 code) {
    switch (code) {
        case 6:
            return values->vfunc_0C();
        case 7:
            return values->vfunc_10();
        case 8:
            return values->vfunc_14();
        case 9:
            return values->vfunc_18();
        case 10:
            return values->vfunc_1C();
        case 12:
            return values->vfunc_24(0);
        case 13:
            return values->vfunc_24(1);
        case 14:
            return values->vfunc_24(2);
        case 15:
            return values->vfunc_24(3);
        case 16:
            return values->vfunc_28();
        case 19:
            return values->vfunc_34();
        case 22:
            return values->vfunc_40() / 60;
        case 25:
            return values->vfunc_44();
        case 26:
            return values->vfunc_48();
        case 29:
            return values->vfunc_54();
        case 33:
            return values->vfunc_60();
        case 24:
            return values->vfunc_40() % 24;
    }
    return 0;
}

// The next three are 5 words off, order only: the game loads the language first of all and sets the 1 for unk_44 last
// before the test; armcc loads the language after the parameter's copy.
#ifdef NON_MATCHING
void Unk63D224::FUN_00607c18(s32 minutes) {
    if (language != 0) {
        u32 size = FUN_00608e98(NULL, 0, FUN_006091fc(), language, minutes);
        void* data = Alloc(size);

        if (data == NULL) {
            Fail();
            return;
        }
        size = FUN_00608e98(data, size, FUN_006091fc(), language, minutes);

        UnkEncodedString text(FUN_006091fc(), data, size);

        AddText(&text);
    } else {

        UnkEncodedString text;
        u16 buffer[8];

        text.encoding = FUN_006091fc();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", minutes / 60);
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data1 = Alloc(text.size);

        if (data1 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data1, text.size, FUN_006091fc(), &text);
        text.data = data1;
        AddText(&text);
        wcscpy((wchar_t*)buffer, L"\x3058\x304B\x3093");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_104(&text);
        wcscpy((wchar_t*)buffer, L"\x6642\x9593");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_18(&text);
        vfunc_108();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", minutes % 60);
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data3 = Alloc(text.size);

        if (data3 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data3, text.size, FUN_006091fc(), &text);
        text.data = data3;
        AddText(&text);
        wcscpy((wchar_t*)buffer, L"\x3075\x3093");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_104(&text);
        wcscpy((wchar_t*)buffer, L"\x5206");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_18(&text);
        vfunc_108();
    }
}

void Unk63D224::FUN_00607f70(s32 milliseconds) {
    if (language != 0) {
        u32 size = FUN_00609008(NULL, 0, FUN_006091fc(), language, milliseconds);
        void* data = Alloc(size);

        if (data == NULL) {
            Fail();
            return;
        }
        size = FUN_00609008(data, size, FUN_006091fc(), language, milliseconds);

        UnkEncodedString text(FUN_006091fc(), data, size);

        AddText(&text);
    } else {

        UnkEncodedString text;
        u16 buffer[8];

        text.encoding = FUN_006091fc();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", milliseconds / 1000 % 60);
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data1 = Alloc(text.size);

        if (data1 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data1, text.size, FUN_006091fc(), &text);
        text.data = data1;
        AddText(&text);
        wcscpy((wchar_t*)buffer, L"\x3073\x3087\x3046");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_104(&text);
        wcscpy((wchar_t*)buffer, L"\x79D2");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_18(&text);
        vfunc_108();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", milliseconds % 1000 / 10);
        buffer[2] = 0;
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data3 = Alloc(text.size);

        if (data3 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data3, text.size, FUN_006091fc(), &text);
        text.data = data3;
        AddText(&text);
    }
}

void Unk63D224::FUN_00608268(s32 milliseconds) {
    if (language != 0) {
        u32 size = FUN_00609208(NULL, 0, FUN_006091fc(), language, milliseconds);
        void* data = Alloc(size);

        if (data == NULL) {
            Fail();
            return;
        }
        size = FUN_00609208(data, size, FUN_006091fc(), language, milliseconds);

        UnkEncodedString text(FUN_006091fc(), data, size);

        AddText(&text);
    } else {

        UnkEncodedString text;
        u16 buffer[8];

        text.encoding = FUN_006091fc();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", milliseconds / 60000);
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data1 = Alloc(text.size);

        if (data1 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data1, text.size, FUN_006091fc(), &text);
        text.data = data1;
        AddText(&text);
        wcscpy((wchar_t*)buffer, L"\x3075\x3093");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_104(&text);
        wcscpy((wchar_t*)buffer, L"\x5206");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_18(&text);
        vfunc_108();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", milliseconds / 1000 % 60);
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data3 = Alloc(text.size);

        if (data3 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data3, text.size, FUN_006091fc(), &text);
        text.data = data3;
        AddText(&text);
        wcscpy((wchar_t*)buffer, L"\x3073\x3087\x3046");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_104(&text);
        wcscpy((wchar_t*)buffer, L"\x79D2");
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        vfunc_18(&text);
        vfunc_108();
        FUN_0010030c(buffer, sizeof(buffer), (const u16*)L"%02d", milliseconds % 1000 / 10);
        buffer[2] = 0;
        text.data = buffer;
        text.size = FUN_0010048a(buffer) * sizeof(u16);
        text.size = FUN_00608d88(NULL, 0, FUN_006091fc(), &text);

        void* data5 = Alloc(text.size);

        if (data5 == NULL) {
            Fail();
            return;
        }
        text.size = FUN_00608d88(data5, text.size, FUN_006091fc(), &text);
        text.data = data5;
        AddText(&text);
    }
}
#endif
