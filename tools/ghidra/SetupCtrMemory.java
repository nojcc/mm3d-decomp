// Splits a raw 3DS code.bin import into the segments its exheader describes and adds .bss.
// Run as a -preScript on a raw-binary import based at the exheader's .text address.
// Argument: path to exheader.bin (or set MM3D_EXHEADER).
//@category MM3D
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.file.Files;
import java.nio.file.Paths;

public class SetupCtrMemory extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String path = args.length > 0 ? args[0] : System.getenv("MM3D_EXHEADER");
        if (path == null) throw new IllegalArgumentException("pass exheader.bin as a script argument");
        ByteBuffer e = ByteBuffer.wrap(Files.readAllBytes(Paths.get(path))).order(ByteOrder.LITTLE_ENDIAN);
        long textAddr = e.getInt(0x10) & 0xFFFFFFFFL, textPages = e.getInt(0x14);
        long roAddr = e.getInt(0x20) & 0xFFFFFFFFL, roPages = e.getInt(0x24);
        long dataAddr = e.getInt(0x30) & 0xFFFFFFFFL, dataPages = e.getInt(0x34);
        long bssSize = e.getInt(0x3C) & 0xFFFFFFFFL;

        Memory mem = currentProgram.getMemory();
        MemoryBlock text = mem.getBlock(toAddr(textAddr));
        if (text == null) throw new IllegalStateException("no block at the .text address");
        mem.split(text, toAddr(roAddr));
        mem.split(mem.getBlock(toAddr(roAddr)), toAddr(dataAddr));

        MemoryBlock t = mem.getBlock(toAddr(textAddr));
        t.setName(".text"); t.setPermissions(true, false, true);
        MemoryBlock r = mem.getBlock(toAddr(roAddr));
        r.setName(".rodata"); r.setPermissions(true, false, false);
        MemoryBlock d = mem.getBlock(toAddr(dataAddr));
        d.setName(".data"); d.setPermissions(true, true, false);

        long dataEnd = dataAddr + dataPages * 0x1000;
        if (bssSize > 0) {
            MemoryBlock b = mem.createUninitializedBlock(".bss", toAddr(dataEnd), bssSize, false);
            b.setPermissions(true, true, false);
        }
        printf("text 0x%x (%d pages) ro 0x%x (%d) data 0x%x (%d) bss 0x%x+0x%x%n",
               textAddr, textPages, roAddr, roPages, dataAddr, dataPages, dataEnd, bssSize);
    }
}
