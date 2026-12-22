#ifndef UNK_CHAR_CURSOR_H
#define UNK_CHAR_CURSOR_H

#include "types.h"

// A cursor over a text, with the object that reads its characters.
class UnkCharReader {
  public:
    virtual s32 Read(char* text, s32 length, s32* used) = 0;
};

typedef struct UnkCharCursor {
    /* 0x0 */ UnkCharReader* reader;
    /* 0x4 */ char* text;
    /* 0x8 */ s32 length;
} UnkCharCursor;

#endif
