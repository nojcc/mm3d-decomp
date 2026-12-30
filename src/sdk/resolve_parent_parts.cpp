/* RVCT 4.1 b1049 matched TU. */
/* FUN_005c7310 (0x5C7310): finds the part of a UTF-16 path that is in front of path (0x61C828 and 0x61C8B4 call it),
 * walking back from it to root, where the text starts, and leaving out each "." and each ".." with the part before it;
 * one part more if path is itself "..". out is empty when no part is left, and the result is 0xE0E046C9 when there are
 * more ".." than parts. The test for p == root after the walk sets nothing new, but the game makes it (0x5C73E4,
 * 0x5C73E8). No assert string names its class. Written from the game's code. */
#include "sdk/result.h"

// A UTF-16 string by its length and its first character.
struct Unk5C7310Path {
    /* 0x0 */ u32 length;
    /* 0x4 */ const wchar_t* data;
}; // size = 0x8

extern "C" SdkResult FUN_005c7310(Unk5C7310Path* out, const Unk5C7310Path* path, const wchar_t* root) {
    Unk5C7310Path part = *path;
    const wchar_t* last = part.data + (part.length - 1);
    s32 depth = 1;

    if (part.length == 2 && part.data[0] == L'.' && part.data[1] == L'.') {
        depth = 2;
    }

    if (part.data > root) {
        const wchar_t* p;
        s32 count = 0;

        for (p = part.data - 1; p >= root; p--, count++) {
            if (*p == L'/') {
                if (count == 1) {
                    if (p[1] == L'.') {
                        depth++;
                    }
                } else if (count == 2) {
                    if (p[1] == L'.' && p[2] == L'.') {
                        depth += 2;
                    }
                }

                if (depth == 0) {
                    part.data = p + 1;
                    break;
                }

                while (*--p == L'/') {}

                last = p;
                count = 0;
                depth--;
            }
        }

        if (depth != 0) {
            return 0xE0E046C9;
        }

        if (p == root) {
            part.data = root + 1;
        }
    }

    if (root >= last) {
        out->length = 0;
        out->data = root;
    } else {
        out->length = last - part.data + 1;
        out->data = part.data;
    }

    return 0;
}
