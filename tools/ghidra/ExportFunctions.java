// Writes every function Ghidra found as CSV: entry,size,min,max,first,thumb,name
// size = bytes in the body; min/max = the body's first and last address (bodies can be split);
// first = bytes in the body's contiguous range that starts at the entry.
// Argument: output CSV path (or set MM3D_FUNCTIONS_OUT).
//@category MM3D
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import java.io.PrintWriter;
import java.math.BigInteger;

public class ExportFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args.length > 0 ? args[0] : System.getenv("MM3D_FUNCTIONS_OUT");
        if (out == null) throw new IllegalArgumentException("pass the output CSV path");
        Register tmode = currentProgram.getRegister("TMode");
        int n = 0;
        try (PrintWriter w = new PrintWriter(out)) {
            w.println("entry,size,min,max,first,thumb,name");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext()) {
                Function f = it.next();
                AddressSetView body = f.getBody();
                boolean thumb = false;
                if (tmode != null) {
                    BigInteger v = currentProgram.getProgramContext().getValue(tmode, f.getEntryPoint(), false);
                    thumb = v != null && v.intValue() == 1;
                }
                ghidra.program.model.address.AddressRange first = body.getRangeContaining(f.getEntryPoint());
                long firstLen = first == null ? 0 : first.getLength();
                w.printf("0x%08x,%d,0x%08x,0x%08x,%d,%d,%s%n", f.getEntryPoint().getOffset(), body.getNumAddresses(),
                         body.getMinAddress().getOffset(), body.getMaxAddress().getOffset(), firstLen, thumb ? 1 : 0, f.getName());
                n++;
            }
        }
        printf("wrote %d functions to %s%n", n, out);
    }
}
