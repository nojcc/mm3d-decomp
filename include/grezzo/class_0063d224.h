// The class whose vtable address point is 0x63D224 (header at 0x63D21C): a message's elements, as the text parser
// leaves them (docs/message.md, "Parsing"). It has two bases: a list, and at +4 (vtable 0x63D33C) what the parser
// calls, one method for a run of characters and the rest for the control codes. No assert string names any of them.
#ifndef MM3D_CLASS_0063D224_H
#define MM3D_CLASS_0063D224_H

#include "global.h"
#include "grezzo/class_0063d460.h"
#include "grezzo/message_elements.h"
#include "grezzo/unk_encoding.h"

// Message_ParseText's state.
struct UnkMessageParser {
    UnkMessageParser();          // 0x17ED0C
    virtual ~UnkMessageParser(); // 0x17ED48
    void Stop();                 // 0x603C40

    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 running;
    /* 0x07 */ u8 stopped;
    /* 0x08 */ u8 unk_08;
    /* 0x0C */ UnkEncodedString text; // what is left of it
}; // size = 0x18

// The first base of Unk63D224 and of Unk63D570 (include/grezzo/class_0063d570.h): a list of message elements.
struct Unk63D224List {
    virtual s32 vfunc_00();            // [0] how many
    virtual void* vfunc_04(s32 index); // [1] one of them
    virtual ~Unk63D224List();          // [2], [3]
}; // size = 0x4

// The second base. Its slots come after the list's four in Unk63D224's own vtable, so each is named by its offset
// there. The addresses are the ones in Unk63D224's second vtable: its overrides, entered with this at +4.
struct Unk63D224Handler {
    virtual void vfunc_10(UnkMessageParser* parser);                                           // [0] 0x6182F0
    virtual void vfunc_14(s32 arg);                                                            // [1] 0x6182CC
    virtual void vfunc_18(const UnkEncodedString* text);                                       // [2] 0x616ED0
    virtual void vfunc_1C();                                                                   // [3] 0x616DE8
    virtual void vfunc_20();                                                                   // [4] 0x616E5C
    virtual void vfunc_24();                                                                   // [5] 0x617D6C
    virtual void vfunc_28();                                                                   // [6] 0x607F48
    virtual void vfunc_2C();                                                                   // [7] 0x608240
    virtual void vfunc_30();                                                                   // [8] 0x617E6C
    virtual void vfunc_34();                                                                   // [9] 0x617D44
    virtual void vfunc_38();                                                                   // [10] 0x617DD0
    virtual void vfunc_3C();                                                                   // [11] 0x607B20
    virtual void vfunc_40();                                                                   // [12] 0x61812C
    virtual void vfunc_44();                                                                   // [13] 0x617BA4
    virtual void vfunc_48();                                                                   // [14] 0x617FF8
    virtual void vfunc_4C();                                                                   // [15] 0x617FA0
    virtual void vfunc_50();                                                                   // [16] 0x617F74
    virtual void vfunc_54();                                                                   // [17] 0x617FCC
    virtual void vfunc_58();                                                                   // [18] 0x618154
    virtual void vfunc_5C(s32 arg);                                                            // [19] 0x618024
    virtual void vfunc_60();                                                                   // [20] 0x617E94
    virtual void vfunc_64();                                                                   // [21] 0x617DA8
    virtual void vfunc_68();                                                                   // [22] 0x6179F4
    virtual void vfunc_6C(s32 arg);                                                            // [23] 0x617C58
    virtual void vfunc_70();                                                                   // [24] 0x61817C
    virtual void vfunc_74();                                                                   // [25] 0x607BF0
    virtual void vfunc_78();                                                                   // [26] 0x618230
    virtual void vfunc_7C();                                                                   // [27] 0x6181B8
    virtual void vfunc_80();                                                                   // [28] 0x6182A4
    virtual void vfunc_84();                                                                   // [29] 0x617950
    virtual void vfunc_88();                                                                   // [30] 0x6176CC
    virtual void vfunc_8C();                                                                   // [31] 0x61827C
    virtual void vfunc_90(s32 arg);                                                            // [32] 0x6181E0
    virtual void vfunc_94();                                                                   // [33] 0x618208
    virtual void vfunc_98(u16 arg, const UnkEncodedString* one, const UnkEncodedString* many); // [34] 0x617AD4
    virtual void vfunc_9C();                                                                   // [35] 0x618104
    virtual void vfunc_A0(s32 arg);                                                            // [36] 0x61777C
    virtual void vfunc_A4();                                                                   // [37] 0x61761C
    virtual void vfunc_A8();                                                                   // [38] 0x617568
    virtual void vfunc_AC(s32 arg);                                                            // [39] 0x6178D4
    virtual void vfunc_B0(s32 arg);                                                            // [40] 0x6174EC
    virtual void vfunc_B4();                                                                   // [41] 0x61712C
    virtual void vfunc_B8();                                                                   // [42] 0x616F44
    virtual void vfunc_BC(s32 frames, s8 arg);                                                 // [43] 0x617214
    virtual void vfunc_C0(s8 arg);                                                             // [44] 0x616BEC
    virtual void vfunc_C4();                                                                   // [45] 0x616B78
    virtual void vfunc_C8(s32 arg);                                                            // [46] 0x616CE8
    virtual void vfunc_CC();                                                                   // [47] 0x6171A0
    virtual void vfunc_D0(s32 arg);                                                            // [48] 0x616D68
    virtual void vfunc_D4();                                                                   // [49] 0x617384
    virtual void vfunc_D8(s8 arg);                                                             // [50] 0x616FB8
    virtual void vfunc_DC(s32 arg);                                                            // [51] 0x616AFC
    virtual void vfunc_E0(s32 arg);                                                            // [52] 0x6173F8
    virtual void vfunc_E4();                                                                   // [53] 0x617310
    virtual void vfunc_E8();                                                                   // [54] 0x617658
    virtual void vfunc_EC();                                                                   // [55] 0x617860
    virtual void vfunc_F0();                                                                   // [56] 0x617DF8
    virtual void vfunc_F4();                                                                   // [57] 0x6170B8
    virtual void vfunc_F8();                                                                   // [58] 0x617478
    virtual void vfunc_FC();                                                                   // [59] 0x61729C
    virtual void vfunc_100(s32 arg);                                                           // [60] 0x616C64
    virtual void vfunc_104(const UnkEncodedString* text);                                      // [61] 0x608654
    virtual void vfunc_108();                                                                  // [62] 0x617038
    virtual void vfunc_10C();                                                                  // [63] 0x6170AC
}; // size = 0x4

// What MessageSet_Parse (0x1B89D4) hands its set at +0x34, the message manager: the names, numbers and times that the
// control codes put into the text, one method for each. No declaration of the manager has its vtable yet.
struct UnkMessageValues {
    virtual void vfunc_00(UnkEncodedString* out);
    virtual s32 vfunc_04();
    virtual s32 vfunc_08();
    virtual s32 vfunc_0C();
    virtual s32 vfunc_10();
    virtual s32 vfunc_14();
    virtual s32 vfunc_18();
    virtual s32 vfunc_1C();
    virtual s32 vfunc_20();
    virtual s32 vfunc_24(s32 index);
    virtual s32 vfunc_28();
    virtual s32 vfunc_2C(s32 arg);
    virtual s32 vfunc_30();
    virtual s32 vfunc_34();
    virtual s32 vfunc_38();
    virtual s32 vfunc_3C(s32 arg);
    virtual s32 vfunc_40();
    virtual s32 vfunc_44();
    virtual s32 vfunc_48();
    virtual s32 vfunc_4C();
    virtual s32 vfunc_50(s32 arg);
    virtual s32 vfunc_54();
    virtual s32 vfunc_58();
    virtual const void* vfunc_5C();
    virtual s32 vfunc_60();
    virtual void vfunc_64(UnkEncodedString* out);
    virtual s32 vfunc_68();
};

// A message as FUN_001bdc70 finds it by its id.
struct UnkMessageEntry {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ u8 unk_04; // MessageSet_Parse keeps these three bytes and unk_14's sign in the set
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ char unk_07[0xD];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ char unk_18[0xC];
    /* 0x24 */ UnkEncodedString text[14]; // by language
}; // size = 0xCC

// Where the set makes its elements: from the end of buffer down, with the pointers to them from its start up. A file
// that calls Make defines placement new before it includes this header.
struct UnkMessageElementPool {
    // Makes one at the end of what is free and adds it to the list, or returns false when there is no room for it.
    template <typename T> bool Make(T** out) {
        u32 pointers = count * 4;
        char* top = buffer + (size - used);
        u32 room = size - used - pointers;
        if (room < sizeof(T) + 4) {
            return false;
        }
        used += sizeof(T);
        T* element = (T*)(top - sizeof(T));
        new (element) T;
        *out = element;
        list[count] = element;
        count++;
        return true;
    }

    /* 0x00 */ char* buffer;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 used;
    /* 0x0C */ UnkMessageElement** list;
    /* 0x10 */ s32 count;
}; // size = 0x14

extern "C" {
UnkEncoding* FUN_006091fc(void); // 0x6091FC: the encoding at 0x656738

// The text of value in language, into buffer, or only its size when that is NULL. Returns the size in bytes.
u32 FUN_00608a44(void* buffer, u32 size, UnkEncoding* encoding, s32 language, s32 value); // 0x608A44
u32 FUN_00608e98(void* buffer, u32 size, UnkEncoding* encoding, s32 language, s32 value); // 0x608E98: minutes
u32 FUN_00609008(void* buffer, u32 size, UnkEncoding* encoding, s32 language, s32 value); // 0x609008: seconds
u32 FUN_00609208(void* buffer, u32 size, UnkEncoding* encoding, s32 language, s32 value); // 0x609208: minutes too
// text in encoding, into buffer or only its size, as the four above.
u32 FUN_006138a0(const UnkEncodedString* text, void* buffer, u32 size, UnkEncoding* encoding); // 0x6138A0
u32 FUN_00608d88(void* buffer, u32 size, UnkEncoding* encoding,
                 const UnkEncodedString* text); // 0x608D88: ASCII widened

bool FUN_001bdc70(Unk63D460* table, u32 id, UnkMessageEntry* out); // 0x1BDC70: false if there is none
bool FUN_00196c24(s32 language);                                   // 0x196C24: true for 0, 10 and 11
bool FUN_0060946c(s32 language, s32 number);                       // 0x60946C: true if it takes a plural
bool Message_ParseText(UnkMessageParser* parser, const UnkEncodedString* text, Unk63D224Handler* handler); // 0x17EB24
s32 FUN_0010030c(u16* out, u32 size, const u16* format, ...); // 0x10030C: swprintf
u16 FUN_00608e78(u16 c);                                      // 0x608E78

wchar_t* wcscpy(wchar_t* out, const wchar_t* str); // 0x100380

extern UnkEncoding D_0065673C; // 0x65673C: of UTF-32 text

extern const s32 D_0061FAA8[]; // 0x0061FAA8: vfunc_6C's colours
}

struct Unk63D224 : Unk63D224List, Unk63D224Handler {
    Unk63D224();                                         // 0x135374
    virtual ~Unk63D224();                                // [2] 0x1353B8, [3] 0
    virtual s32 vfunc_00();                              // [0] 0x612D4C: count
    virtual void* vfunc_04(s32 index);                   // [1] 0x612D54: list[index]
    virtual void vfunc_10(UnkMessageParser* parser);     // [4] 0x6089E8: a parse starts
    virtual void vfunc_14(s32 arg);                      // [5] 0x6089C8: and ends, with an error if arg is set
    virtual void vfunc_18(const UnkEncodedString* text); // [6]
    virtual void vfunc_1C();                             // [7]
    virtual void vfunc_20();                             // [8]
    virtual void vfunc_24();                             // [9]
    virtual void vfunc_28();                             // [10]
    virtual void vfunc_2C();                             // [11]
    virtual void vfunc_30();                             // [12]
    virtual void vfunc_34();                             // [13]
    virtual void vfunc_38();                             // [14]
    virtual void vfunc_3C();                             // [15]
    virtual void vfunc_40();                             // [16]
    virtual void vfunc_44();                             // [17]
    virtual void vfunc_48();                             // [18]
    virtual void vfunc_4C();                             // [19]
    virtual void vfunc_50();                             // [20]
    virtual void vfunc_54();                             // [21]
    virtual void vfunc_58();                             // [22]
    virtual void vfunc_5C(s32 arg);                      // [23]
    virtual void vfunc_60();                             // [24]
    virtual void vfunc_64();                             // [25]
    virtual void vfunc_68();                             // [26]
    virtual void vfunc_6C(s32 arg);                      // [27]
    virtual void vfunc_70();                             // [28]
    virtual void vfunc_74();                             // [29]
    virtual void vfunc_78();                             // [30]
    virtual void vfunc_7C();                             // [31]
    virtual void vfunc_80();                             // [32]
    virtual void vfunc_84();                             // [33]
    virtual void vfunc_88();                             // [34]
    virtual void vfunc_8C();                             // [35]
    virtual void vfunc_90(s32 arg);                      // [36]
    virtual void vfunc_94();                             // [37]
    virtual void vfunc_98(u16 arg, const UnkEncodedString* one, const UnkEncodedString* many); // [38]
    virtual void vfunc_9C();                                                                   // [39]
    virtual void vfunc_A0(s32 arg);                                                            // [40]
    virtual void vfunc_A4();                                                                   // [41]
    virtual void vfunc_A8();                                                                   // [42]
    virtual void vfunc_AC(s32 arg);                                                            // [43]
    virtual void vfunc_B0(s32 arg);                                                            // [44]
    virtual void vfunc_B4();                                                                   // [45]
    virtual void vfunc_B8();                                                                   // [46]
    virtual void vfunc_BC(s32 frames, s8 arg);                                                 // [47]
    virtual void vfunc_C0(s8 arg);                                                             // [48]
    virtual void vfunc_C4();                                                                   // [49]
    virtual void vfunc_C8(s32 arg);                                                            // [50]
    virtual void vfunc_CC();                                                                   // [51]
    virtual void vfunc_D0(s32 arg);                                                            // [52]
    virtual void vfunc_D4();                                                                   // [53]
    virtual void vfunc_D8(s8 arg);                                                             // [54]
    virtual void vfunc_DC(s32 arg);                                                            // [55]
    virtual void vfunc_E0(s32 arg);                                                            // [56]
    virtual void vfunc_E4();                                                                   // [57]
    virtual void vfunc_E8();                                                                   // [58]
    virtual void vfunc_EC();                                                                   // [59]
    virtual void vfunc_F0();                                                                   // [60]
    virtual void vfunc_F4();                                                                   // [61]
    virtual void vfunc_F8();                                                                   // [62]
    virtual void vfunc_FC();                                                                   // [63]
    virtual void vfunc_100(s32 arg);                                                           // [64]
    virtual void vfunc_104(const UnkEncodedString* text);                                      // [65]
    virtual void vfunc_108();                                                                  // [66]
    virtual void vfunc_10C();                                                                  // [67]

    // MessageSet_Parse (0x1B89D4): parses the message with this id; false if there is none or something did not fit
    bool Parse(u32 id, s32 language, UnkMessageValues* values);
    void* Alloc(u32 size);                      // 0x6089F8: from the end of the pool, NULL when there is no room
    void AddText(const UnkEncodedString* text); // 0x60874C: adds a run of characters
    s32 FUN_00612b28(s32 code);                 // 0x612B28: the number that a code of vfunc_98 and vfunc_A0 stands for
    void AddNumber(s32 value);                  // 0x607B48
    void FUN_00607c18(s32 minutes);             // 0x607C18
    void FUN_00607f70(s32 milliseconds);        // 0x607F70: seconds and hundredths
    void FUN_00608268(s32 milliseconds);        // 0x608268: minutes, seconds and hundredths

    // Copies text to the pool; false when there is no room.
    bool Copy(const UnkEncodedString* text, UnkEncodedString* out) {
        void* data = Alloc(text->size);

        if (data == NULL) {
            return false;
        }
        memcpy(data, text->data, text->size);
        out->encoding = text->encoding;
        out->data = data;
        out->size = text->size;
        return true;
    }

    void AddMessage(u32 id) {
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

        UnkMessageParser parser;

        Message_ParseText(&parser, text, this);
    }

    void Fail() {
        parser->Stop();
        unk_44 = true;
    }

    /* 0x08 */ Unk63D460 table; // the messages, which FUN_001bdc70 searches
    /* 0x1C */ UnkMessageElementPool pool;
    /* 0x30 */ UnkMessageParser* parser; // while it parses
    /* 0x34 */ UnkMessageValues* values;
    /* 0x38 */ s32 id;
    /* 0x3C */ s32 language;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s8 unk_44; // set when something did not fit
    /* 0x45 */ s8 unk_45; // whether the message's unk_14 is not negative
    /* 0x46 */ u8 unk_46; // the message's unk_06
    /* 0x47 */ u8 unk_47; // whether the message's unk_05 is 0
    /* 0x48 */ u8 unk_48; // the message's unk_04
};

extern "C" bool FUN_001b89ac(Unk63D224* self,
                             const wchar_t* text); // 0x1B89AC: sets the text itself; false if it did not fit
extern "C" void FUN_001454b8(Unk63D224* self);     // 0x1454B8: destroys the elements and clears it

#endif
