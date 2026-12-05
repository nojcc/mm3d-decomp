#!/usr/bin/env python3
"""extract_code.py: pull the executable out of a decrypted MM3D dump.

Reads a decrypted cartridge image (.3ds / .cci) or a decrypted .cia, finds the
game's NCCH, and writes:

  <outdir>/code.bin      the ExeFS .code, decompressed when the exheader says so
                         (the image as it sits in memory from its .text address)
  <outdir>/exheader.bin  the 0x400-byte extended header

then prints the hashes and checks them against config/versions.json.

No decryption is done here: the NCCH must have its NoCrypto flag set (GodMode9's
"decrypt" output, or a decrypted .cia).

Usage:
  python3 tools/extract_code.py <dump.3ds|.cci|.cia> [outdir]
"""

import argparse
import hashlib
import json
import os
import struct
import sys

MEDIA_UNIT = 0x200
REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u64(b, o):
    return struct.unpack_from("<Q", b, o)[0]


def align(x, a):
    return (x + a - 1) // a * a


def blz_decompress(data: bytes) -> bytes:
    """Nintendo backward-LZSS (BLZ) used for 3DS ExeFS .code. Port of CUE's BLZ_Decode.

    Footer (last 8 bytes):
      u24 enc_len   size of the compressed region (low 24 bits of u32 @ end-8)
      u8  hdr_len   bytes of footer to skip (@ end-5)
      u32 inc_len   extra length to add for the decompressed size (@ end-4)

    Decoding runs from the end backward. Each flag bit: set => (len, disp) backref;
    clear => literal.
    """
    pak_len = len(data)
    inc_len = u32(data, pak_len - 4)
    if inc_len == 0:
        # not actually compressed; strip footer and return
        enc_len = u32(data, pak_len - 8)
        return bytes(data[: pak_len - enc_len])
    hdr_len = data[pak_len - 5]
    enc_len = u32(data, pak_len - 8) & 0x00FFFFFF
    dec_len = pak_len + inc_len

    buf = bytearray(data) + bytearray(inc_len)
    raw_len = pak_len - enc_len
    pak = raw_len + enc_len - hdr_len
    out = dec_len
    raw_end = raw_len

    mask = 0
    flags = 0
    while out > raw_end:
        mask >>= 1
        if mask == 0:
            pak -= 1
            flags = buf[pak]
            mask = 0x80
        if flags & mask:
            pak -= 1
            b1 = buf[pak]
            pak -= 1
            b2 = buf[pak]
            length = (b1 >> 4) + 3
            disp = (((b1 & 0x0F) << 8) | b2) + 3
            for _ in range(length):
                out -= 1
                buf[out] = buf[out + disp]
        else:
            pak -= 1
            out -= 1
            buf[out] = buf[pak]
    return bytes(buf[:dec_len])


def find_ncch(f) -> int:
    """Return the file offset of the game's NCCH (content 0 / partition 0)."""
    f.seek(0x100)
    magic = f.read(4)
    if magic == b"NCSD":  # cartridge image (.3ds / .cci)
        f.seek(0x120)
        off = u32(f.read(8), 0)
        return off * MEDIA_UNIT
    if magic == b"NCCH":  # bare NCCH (.cxi)
        return 0
    # CIA: header at 0, sections aligned to 64 bytes in this order:
    # header, certificate chain, ticket, TMD, content.
    f.seek(0)
    hdr = f.read(0x20)
    hdr_size, _typ, _ver, cert_size, tik_size, tmd_size, _meta, _content = struct.unpack_from("<IHHIIIIQ", hdr, 0)
    if hdr_size != 0x2020:
        raise SystemExit("not a .3ds/.cci, NCCH or CIA file")
    content_off = align(hdr_size, 64) + align(cert_size, 64) + align(tik_size, 64) + align(tmd_size, 64)
    f.seek(content_off + 0x100)
    if f.read(4) != b"NCCH":
        raise SystemExit("CIA content 0 is not a plain NCCH (is the CIA decrypted?)")
    return content_off


def extract(path):
    with open(path, "rb") as f:
        base = find_ncch(f)
        f.seek(base + 0x100)
        ncch = f.read(0x100)
        if ncch[0:4] != b"NCCH":
            raise SystemExit("no NCCH at 0x%x" % base)
        flags = ncch[0x88:0x90]
        if not flags[7] & 0x04:
            raise SystemExit("the NCCH is encrypted; decrypt the dump first (e.g. GodMode9)")
        title_id = u64(ncch, 0x08)
        product = ncch[0x50:0x60].split(b"\x00")[0].decode("ascii")

        f.seek(base + 0x200)
        exheader = f.read(0x400)
        text_addr = u32(exheader, 0x10)
        compressed = exheader[0x0D] & 1
        remaster = struct.unpack_from("<H", exheader, 0x0E)[0]

        exefs = base + u32(ncch, 0xA0) * MEDIA_UNIT
        f.seek(exefs)
        exefs_hdr = f.read(0x200)
        for i in range(10):
            name = exefs_hdr[i * 16 : i * 16 + 8].split(b"\x00")[0]
            if name == b".code":
                off, size = u32(exefs_hdr, i * 16 + 8), u32(exefs_hdr, i * 16 + 12)
                stored_hash = exefs_hdr[0xC0 + (9 - i) * 32 : 0xC0 + (10 - i) * 32]
                break
        else:
            raise SystemExit(".code not found in ExeFS")
        f.seek(exefs + 0x200 + off)
        raw = f.read(size)
    if hashlib.sha256(raw).digest() != stored_hash:
        raise SystemExit(".code does not match the ExeFS hash; the dump is damaged")
    code = blz_decompress(raw) if compressed else raw
    return dict(
        title_id=title_id,
        product=product,
        remaster=remaster,
        text_addr=text_addr,
        exheader=exheader,
        code=code,
        raw_size=len(raw),
    )


def known_version(md5):
    try:
        with open(os.path.join(REPO, "config", "versions.json")) as f:
            versions = json.load(f)
    except OSError:
        return None
    for key, v in versions.items():
        if v["code_bin"]["md5"] == md5:
            return key, v
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("dump", help="decrypted .3ds, .cci or .cia")
    ap.add_argument("outdir", nargs="?", default=".", help="where to write code.bin and exheader.bin")
    args = ap.parse_args()

    r = extract(args.dump)
    os.makedirs(args.outdir, exist_ok=True)
    with open(os.path.join(args.outdir, "code.bin"), "wb") as f:
        f.write(r["code"])
    with open(os.path.join(args.outdir, "exheader.bin"), "wb") as f:
        f.write(r["exheader"])

    md5 = hashlib.md5(r["code"]).hexdigest()
    sha1 = hashlib.sha1(r["code"]).hexdigest()
    print(f"title {r['title_id']:016X}  {r['product']}  remaster version {r['remaster']}")
    print(f".text at 0x{r['text_addr']:08x}; code.bin 0x{len(r['code']):x} bytes (ExeFS .code 0x{r['raw_size']:x})")
    print(f"code.bin md5 {md5}  sha1 {sha1}")
    match = known_version(md5)
    if match:
        key, v = match
        print(f"known version: {key} ({v['region']} {v['version']})")
    else:
        print("WARNING: code.bin matches no version in config/versions.json", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
