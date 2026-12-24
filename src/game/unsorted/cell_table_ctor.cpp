/* armcc 5.04 b82 matched TU. */
/* FUN_00115704 (0x115704): the constructor of a table of rows by columns, the class at vtable 0x63B9E8
 * (include/grezzo/class_0063b9e8.h). Written from the game's code. */
#include "global.h"

struct Unk115704 {
    Unk115704(u16 cols, u16 rows);
    virtual ~Unk115704();
    u16 rows, cols;
    u16 a, b;
    u32* second;
    u32* first;
    bool owns;
};

extern "C" {

Unk115704::Unk115704(u16 cols, u16 rows) : rows(rows), cols(cols), a(0), b(0), owns(true) {
    u32 count = cols + rows;
    u32* p = (u32*)FUN_001ccdb4()->Alloc(count * 4);

    memset(p, 0, count);
    first = p;
    second = first + this->cols;
}
}
