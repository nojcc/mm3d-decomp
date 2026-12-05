// Finds functions Ghidra's analysis missed and creates them, until nothing new turns up.
//   1. code pointers: 4-aligned words in .rodata/.data whose value is a 4-aligned
//      address in .text that is not inside a known function (vtables, callback tables);
//   2. prologues in gaps: STMFD sp!,{...,lr} (0xE92D4xxx) at a 4-aligned address in .text
//      that no function covers;
//   3. call and tail-call targets: every BL target, and every B target that lands on such a
//      prologue. Ghidra often merges a tail-called function into its caller's body; those
//      entries are split out and the caller's body is recomputed.
// Then creates ARM functions there. Run with -process -noanalysis on an analysed project.
//@category MM3D
import ghidra.app.cmd.disassemble.ArmDisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import java.util.TreeSet;

public class DiscoverFunctions extends GhidraScript {
    private Memory mem;
    private FunctionManager fm;
    private Listing listing;
    private MemoryBlock text;

    private boolean candidate(long a) {
        if ((a & 3) != 0) return false;
        Address addr = toAddr(a);
        if (!text.contains(addr)) return false;
        if (fm.getFunctionContaining(addr) != null) return false;
        // must not sit inside an instruction that already belongs to a function's flow
        return listing.getInstructionContaining(addr) == null || listing.getInstructionAt(addr) != null;
    }

    private int readInt(long a) throws Exception {
        return mem.getInt(toAddr(a));
    }

    @Override
    public void run() throws Exception {
        mem = currentProgram.getMemory();
        fm = currentProgram.getFunctionManager();
        listing = currentProgram.getListing();
        text = mem.getBlock(".text");
        if (text == null) throw new IllegalStateException("no .text block (run SetupCtrMemory first)");
        long textLo = text.getStart().getOffset(), textHi = text.getEnd().getOffset();

        int total = 0;
        for (int round = 1; round <= 10; round++) {
            TreeSet<Long> found = new TreeSet<>();
            // 1. code pointers from data
            for (MemoryBlock b : mem.getBlocks()) {
                if (!b.isInitialized() || b == text) continue;
                long lo = b.getStart().getOffset(), hi = b.getEnd().getOffset();
                for (long a = (lo + 3) & ~3L; a + 3 <= hi; a += 4) {
                    long v = readInt(a) & 0xFFFFFFFFL;
                    if (v >= textLo && v <= textHi && candidate(v)) found.add(v);
                }
            }
            // 2. prologues in gaps
            for (long a = textLo; a + 3 <= textHi; a += 4) {
                Address addr = toAddr(a);
                if (fm.getFunctionContaining(addr) != null) continue;
                if (listing.getInstructionContaining(addr) != null && listing.getInstructionAt(addr) == null) continue;
                int w = readInt(a);
                if ((w & 0xFFFF4000) == 0xE92D4000 && candidate(a)) found.add(a);
            }
            // 3. BL targets, and B targets landing on a prologue (tail calls)
            for (long a = textLo; a + 3 <= textHi; a += 4) {
                int w = readInt(a);
                if (((w >>> 25) & 7) != 5 || ((w >>> 28) & 0xF) == 0xF) continue;
                Address at = toAddr(a);
                if (listing.getInstructionAt(at) == null) continue; // only real, decoded branches
                int imm = w & 0xFFFFFF;
                if ((imm & 0x800000) != 0) imm -= 0x1000000;
                long t = a + 8 + (long) imm * 4;
                if (t < textLo || t > textHi) continue;
                boolean link = (w & (1 << 24)) != 0;
                if (!link && (readInt(t) & 0xFFFF4000) != 0xE92D4000) continue;
                Function f = fm.getFunctionAt(toAddr(t));
                if (f == null) found.add(t);
            }
            int made = 0;
            for (long a : found) {
                Address addr = toAddr(a);
                if (fm.getFunctionAt(addr) != null) continue;
                Function owner = fm.getFunctionContaining(addr);
                if (owner != null) {
                    CreateFunctionCmd split = new CreateFunctionCmd(null, addr, null,
                        ghidra.program.model.symbol.SourceType.ANALYSIS, false, true);
                    if (split.applyTo(currentProgram, monitor)) {
                        CreateFunctionCmd.fixupFunctionBody(currentProgram, owner, monitor);
                        made++;
                    }
                    continue;
                }
                if (listing.getInstructionAt(addr) == null) {
                    if (listing.getDefinedDataContaining(addr) != null) {
                        clearListing(addr);
                    }
                    ArmDisassembleCommand dis = new ArmDisassembleCommand(addr, null, false);
                    if (!dis.applyTo(currentProgram, monitor)) continue;
                }
                CreateFunctionCmd cf = new CreateFunctionCmd(addr);
                if (cf.applyTo(currentProgram, monitor)) made++;
            }
            printf("round %d: %d candidates, %d functions created%n", round, found.size(), made);
            total += made;
            if (made == 0) break;
        }
        printf("created %d functions in total%n", total);
    }
}
