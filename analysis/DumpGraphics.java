import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.ExternalLocation;
import ghidra.program.model.symbol.ExternalLocationIterator;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.ExternalManager;
import ghidra.program.model.symbol.ReferenceManager;
import java.io.FileWriter;

public class DumpGraphics extends ghidra.app.script.GhidraScript {
    @Override
    public void run() throws Exception {
        if (getScriptArgs().length < 1) {
            println("Usage: DumpGraphics.java <output-file>");
            return;
        }
        ExternalManager external = currentProgram.getExternalManager();
        ReferenceManager refs = currentProgram.getReferenceManager();
        int matches = 0;
        int libraries = 0;
        try (FileWriter out = new FileWriter(getScriptArgs()[0])) {
            String[] names = external.getExternalLibraryNames();
            out.write("PROGRAM=" + currentProgram.getName() + "\n");
            out.write("LANGUAGE=" + currentProgram.getLanguageID() + "\n");
            out.write("EXTERNAL_LIBRARY_COUNT=" + names.length + "\n");
            for (String library : names) {
                if (library == null) continue;
                libraries++;
                out.write("\n===== EXTERNAL LIBRARY: " + library + " =====\n");
                ExternalLocationIterator locations = external.getExternalLocations(library);
                while (locations.hasNext() && !monitor.isCancelled()) {
                    ExternalLocation location = locations.next();
                    String label = location.getLabel();
                    if (label == null) continue;
                    String lower = label.toLowerCase();
                    if (!(lower.contains("flip") || lower.contains("videoout") ||
                          lower.contains("gnm") || lower.contains("registerbuffer") ||
                          lower.contains("submit") || lower.contains("buffer"))) continue;
                    matches++;
                    Address externalAddress = location.getExternalSpaceAddress();
                    out.write("IMPORT " + library + "!" + label +
                              " external=" + externalAddress + "\n");
                    if (externalAddress == null) continue;
                    ReferenceIterator importRefs = refs.getReferencesTo(externalAddress);
                    while (importRefs.hasNext()) {
                        Reference ref = importRefs.next();
                        out.write("  XREF " + ref.getFromAddress() +
                                  " type=" + ref.getReferenceType() + "\n");
                    }
                }
                out.flush();
            }
            out.write("\nTOTAL_EXTERNAL_LIBRARIES=" + libraries + "\n");
            out.write("TOTAL_MATCHING_GRAPHICS_IMPORTS=" + matches + "\n");
        }
    }
}
