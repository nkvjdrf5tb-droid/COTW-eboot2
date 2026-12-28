import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.io.FileWriter;

public class DumpTargets extends ghidra.app.script.GhidraScript {
    @Override
    public void run() throws Exception {
        long[] entries = {
            0xd985c0L, 0xda1ca0L, 0xda10c0L, 0xda26c0L, 0xd7c6eaL, 0xd7c76aL, 0xda0b0fL, 0xa8b4b0L, 0x1c4e454L, 0x1c4f140L, 0x1c4f090L, 0x1db6930L, 0x1df9b80L, 0x1e60cb0L,
            0x1eae1a0L, 0x1daf550L, 0x1dfc600L, 0xa88330L,
            0x1dcd3f0L, 0x1dc9d30L, 0x1e4e4d0L, 0x1dc8310L
        };
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        try (FileWriter out = new FileWriter(getScriptArgs()[0])) {
            for (long entry : entries) {
                if (monitor.isCancelled()) break;
                Address addr = toAddr(entry);
                out.write("\n===== TARGET " + addr + " =====\n");
                if (getFunctionAt(addr) == null) {
                    DisassembleCommand dis = new DisassembleCommand(addr, null, true);
                    dis.applyTo(currentProgram, monitor);
                    CreateFunctionCmd create = new CreateFunctionCmd(addr);
                    create.applyTo(currentProgram, monitor);
                }
                Function fn = getFunctionAt(addr);
                if (fn == null) {
                    out.write("Could not create function at target.\n");
                    out.flush();
                    continue;
                }
                out.write("FUNCTION " + fn.getEntryPoint() + " " + fn.getName() + "\n");
                DecompileResults result = decomp.decompileFunction(fn, 25, monitor);
                if (result != null && result.decompileCompleted()) {
                    out.write(result.getDecompiledFunction().getC());
                } else {
                    out.write("DECOMPILE FAILED: " + (result == null ? "null" : result.getErrorMessage()));
                }
                out.write("\n");
                out.flush();
            }
        } finally {
            decomp.dispose();
        }
    }
}
