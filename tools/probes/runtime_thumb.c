// Compiler probe: three of ARM's runtime-library routines in the image, written as C
// (docs/compiler.md "The runtime library"). ARM's own source for them is not public; these
// are guesses at its shape. Compiled as Thumb for ARMv4T with -O3 -Ospace, armcc 5.04 b82
// reproduces the first two exactly (0x303484, 0x10048A) and the third's instructions with two
// registers swapped (0x100380). Run: python3 tools/probes/run.py
int guard_acquire(int* guard) {
    if (*guard != 0) {
        return 0;
    }
    return *guard = 1;
}
unsigned int wcslen_u16(const unsigned short* s) {
    unsigned int n;
    for (n = 0; *s != 0; s++) {
        n++;
    }
    return n;
}
unsigned short* wcscpy_u16(unsigned short* dst, const unsigned short* src) {
    unsigned short* ret = dst;
    unsigned short c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c != 0);
    return ret;
}
