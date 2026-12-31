import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.ExternalLocation;
import ghidra.program.model.symbol.ExternalLocationIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ExternalManager;
import ghidra.program.model.symbol.ReferenceManager;
import java.io.FileWriter;
import java.util.HashSet;
import java.util.Set;

public class DumpGraphics extends ghidra.app.script.GhidraScript {
    @Override
    public void run() throws Exception {
        if (getScriptArgs().length < 1) {
            println("Usage: DumpGraphics.java <output-file>");
            return;
        }
        ExternalManager external = currentProgram.getExternalManager();
        ReferenceManager refs = currentProgram.getReferenceManager();
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        Set<String> dumped = new HashSet<String>();
        int maxFunctions = 100;
        try (FileWriter out = new FileWriter(getScriptArgs()[0])) {
            for (String library : external.getExternalLibraryNames()) {
                if (library == null ||
                    (!library.toLowerCase().contains("videoout") &&
                     !library.toLowerCase().contains("gnm") &&\n                     !library.toLowerCase().contains("gpuaddress"))) continue;
                out.write("\n===== GRAPHICS IMPORT LIBRARY: " + library + " =====\n");
                ExternalLocationIterator locations = external.getExternalLocations(library);
                while (locations.hasNext() && !monitor.isCancelled()) {
                    ExternalLocation location = locations.next();
                    String label = location.getLabel();
                    if (label == null) continue;
                    String lower = label.toLowerCase();
                    if (!(lower.contains("flip") || lower.contains("registerbuffer") ||
                          lower.contains("bufferattribute") || lower.contains("submit") ||\n                          lower.contains("tile") || lower.contains("surface") ||\n                          lower.contains("address"))) continue;
                    Address externalAddress = location.getExternalSpaceAddress();
                    out.write("\nIMPORT " + library + "!" + label +
                              " external=" + externalAddress + "\n");
                    if (externalAddress == null) continue;
                    ReferenceIterator importRefs = refs.getReferencesTo(externalAddress);
                    while (importRefs.hasNext() && dumped.size() < maxFunctions) {
                        Reference ref = importRefs.next();
                        Address from = ref.getFromAddress();
                        Function fn = currentProgram.getFunctionManager().getFunctionContaining(from);
                        if (fn == null) {
                            DisassembleCommand dis = new DisassembleCommand(from, null, true);
                            dis.applyTo(currentProgram, monitor);
                            CreateFunctionCmd create = new CreateFunctionCmd(from);
                            create.applyTo(currentProgram, monitor);
                            fn = currentProgram.getFunctionManager().getFunctionContaining(from);
                        }
                        out.write("  XREF " + from + " type=" + ref.getReferenceType() +
                                  " function=" + (fn == null ? "<none>" : fn.getEntryPoint()) + "\n");
                        if (fn == null) continue;
                        String key = fn.getEntryPoint().toString();
                        if (!dumped.add(key)) continue;
                        out.write("\n--- CALLER " + key + " " + fn.getName() + " ---\n");
                        DecompileResults result = decomp.decompileFunction(fn, 30, monitor);
                        if (result != null && result.decompileCompleted())
                            out.write(result.getDecompiledFunction().getC());
                        else
                            out.write("DECOMPILE FAILED: " +
                                (result == null ? "null" : result.getErrorMessage()));
                        out.write("\n");
                        out.flush();
                    }
                }
            }
        } finally {
            decomp.dispose();
        }
    }
}
