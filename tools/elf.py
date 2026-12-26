"""elf.py: a minimal reader for the ELF32 little-endian objects armcc and GNU as write.

Sections, symbols and REL/RELA relocations; enough for the build, the probe and the
progress tools without a third-party package.
"""

import collections
import struct

SHT_SYMTAB, SHT_RELA, SHT_REL = 2, 4, 9
STT_FUNC = 2
SHN_UNDEF, SHN_ABS, SHN_COMMON = 0, 0xFFF1, 0xFFF2


class Elf:
    def __init__(self, data):
        if data[:4] != b"\x7fELF":
            raise ValueError("not an ELF file")
        self.d = data
        (shoff,) = struct.unpack_from("<I", data, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
        self.shoff, self.shentsize = shoff, shentsize
        self.sections = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
                "<10I", data, shoff + i * shentsize
            )
            self.sections.append(
                dict(
                    index=i,
                    name=name,
                    type=typ,
                    flags=flags,
                    off=off,
                    size=size,
                    link=link,
                    info=info,
                    align=align,
                    entsize=entsize,
                )
            )
        strtab = self.sections[shstrndx]
        for s in self.sections:
            s["name"] = self._str(strtab, s["name"])

    @classmethod
    def load(cls, path):
        with open(path, "rb") as f:
            return cls(f.read())

    def _str(self, sec, off):
        start = sec["off"] + off
        return self.d[start : self.d.index(b"\0", start)].decode("latin-1")

    def section_header(self, index):
        """The file offset of a section's header."""
        return self.shoff + index * self.shentsize

    def data(self, index):
        s = self.sections[index]
        if s["type"] == 8:  # NOBITS
            return b"\0" * s["size"]
        return self.d[s["off"] : s["off"] + s["size"]]

    def symbols(self):
        for s in self.sections:
            if s["type"] == SHT_SYMTAB:
                strs = self.sections[s["link"]]
                for k in range(s["size"] // 16):
                    name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", self.d, s["off"] + k * 16)
                    yield dict(
                        index=k,
                        name=self._str(strs, name),
                        value=value,
                        size=size,
                        type=info & 0xF,
                        bind=info >> 4,
                        shndx=shndx,
                    )

    def relocations(self):
        """target section index -> [(offset, type, symbol index)]."""
        out = collections.defaultdict(list)
        for s in self.sections:
            if s["type"] in (SHT_REL, SHT_RELA):
                ent = 8 if s["type"] == SHT_REL else 12
                for k in range(s["size"] // ent):
                    off, info = struct.unpack_from("<II", self.d, s["off"] + k * ent)
                    out[s["info"]].append((off, info & 0xFF, info >> 8))
        return out

    def reloc_offsets(self):
        return {i: {o for o, _, _ in rs} for i, rs in self.relocations().items()}
