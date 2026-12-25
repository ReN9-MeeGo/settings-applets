// Renames functions from a names file, then decompiles all functions in [start,end) ranges.
// args: namesfile rangesfile outdir
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DecompRanges extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        AddressSpace sp = currentProgram.getAddressFactory().getDefaultAddressSpace();
        Listing L = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (String line : java.nio.file.Files.readAllLines(new File(a[0]).toPath())) {
            String[] p = line.trim().split("\\s+", 2);
            if (p.length < 2) continue;
            Address ad = sp.getAddress(Long.parseLong(p[0], 16));
            if (p[1].startsWith("=")) {   // data label
                try { createLabel(ad, p[1].substring(1), true, SourceType.USER_DEFINED); } catch (Exception e) {}
                continue;
            }
            Function f = fm.getFunctionAt(ad);
            if (f == null) {
                try { f = createFunction(ad, null); } catch (Exception e) {}
            }
            if (f != null) {
                try { f.setName(p[1], SourceType.USER_DEFINED); } catch (Exception e) {}
            }
        }
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        for (String line : java.nio.file.Files.readAllLines(new File(a[1]).toPath())) {
            String[] p = line.trim().split("\\s+");
            if (p.length < 3) continue;
            Address s = sp.getAddress(Long.parseLong(p[1], 16));
            Address e = sp.getAddress(Long.parseLong(p[2], 16));
            PrintWriter w = new PrintWriter(new FileWriter(a[2] + "/" + p[0] + ".c"));
            for (Function f : fm.getFunctions(new AddressSet(s, e.subtract(1)), true)) {
                DecompileResults r = di.decompileFunction(f, 60, monitor);
                w.println("// ===== " + f.getEntryPoint() + " " + f.getName());
                if (r != null && r.decompileCompleted())
                    w.println(r.getDecompiledFunction().getC());
                else
                    w.println("// decompile failed");
            }
            w.close();
        }
    }
}
