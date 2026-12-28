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
            0x1d43f60L, 0x1d44510L, 0x1d44520L, 0x1d44530L, 0x1d44560L, 0x1d44570L, 0x1d44590L, 0x1d445a0L, 0x1d44620L, 0x1a3bbf0L, 0x18fd860L, 0x1aebea0L, 0x1aeaef0L, 0x1dbef50L, 0xd985c0L, 0xda1ca0L, 0xda10c0L, 0xda26c0L, 0xd7c6eaL, 0xd7c76aL, 0xda0b0fL, 0xa8b4b0L, 0x1c4e454L, 0x1c4f140L, 0x1c4f090L, 0x1db6930L, 0x1df9b80L, 0x1e60cb0L,
            0x1eae1a0L, 0x1daf550L, 0x1dfc600L, 0xa88330L,
            0x1dcd3f0L, 0x1dc9d30L, 0x1e4e4d0L, 0x1dc8310L,
            0x1c1ef30L, 0x1c1ef40L, 0x1c1ef60L, 0x1c20ab0L, 0x1c20b10L, 0x1c20b90L,
            0x1c21a90L, 0x1c23510L, 0x1c235a0L, 0x1c235f0L, 0x1c23640L, 0x1c237a0L,
            0x1c23d40L, 0x1c23d80L, 0x1c24210L, 0x1c24240L, 0x1c24260L, 0x1c24350L,
            0x1c24490L, 0x1c244a0L, 0x1c24590L, 0x1c24670L, 0x1c24680L, 0x1c246b0L,
            0x1c24710L, 0x1c24790L, 0x1c247a0L, 0x1c247b0L, 0x1c24880L, 0x1c24900L,
            0x1c24950L, 0x1c24990L, 0x1c249a0L, 0x1c249b0L, 0x1c249e0L, 0x1c24a00L,
            0x1c24a30L, 0x1c24a50L, 0x1c24a60L, 0x1c24a70L, 0x1c24a80L,
            0x18fc7a0L, 0x18fd860L, 0x1cc78c0L, 0x1a348a0L, 0x10b7910L,
            0x19d76f0L, 0x19d7df0L, 0x19daf80L, 0x19dbeb0L,
            0x1c56010L, 0x1c56f20L, 0x1c56f50L,
            0x1dcf070L, 0x1e1f0d0L, 0x1aeaef0L, 0x1aebea0L, 0x1341770L, 0x13aa910L,
            0x1891010L, 0x1891520L, 0x1891540L, 0x1899b10L, 0x1899c10L, 0x1899d10L,
            0x1972960L, 0x1898270L,
            0x19274e0L, 0x1927dd0L, 0x1927df0L, 0x19284a0L, 0x1928770L, 0x1928830L,
            0x14c1750L, 0x14c18e0L, 0x14c1900L, 0x14c1960L, 0x14c1a30L,
            0x14c1ae0L, 0x14c1af0L, 0x14c1b00L, 0x14c1b10L, 0x14c1b20L,
            0x14c1c70L, 0x14c2110L, 0x14c2120L, 0x14c2140L, 0x14c2150L, 0x14c2300L,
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
