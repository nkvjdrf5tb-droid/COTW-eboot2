// Ghidra headless script: collect decompilation for COTW data/command strings.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.DataIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import java.io.FileWriter;
import java.util.HashSet;
import java.util.Set;

public class DumpCOTW extends ghidra.app.script.GhidraScript {
    @Override
    public void run() throws Exception {
        if (getScriptArgs().length < 1) {
            println("Usage: DumpCOTW.java <output-file>");
            return;
        }
        String[] needles = {
            "set_god_mode_on", "set_god_mode_off", "toggle_god_mode",
            "ply.inventory.give", "ply.unlimitedammo.enable", "ply.unlimitedammo.disable",
            "SetAmmoInfinite", "CConsole", "ConsoleServer", "CommandParser",
            "ExecuteCommand", "m_Cash", "m_Money", "m_Experience",
            "m_SkillPoints", "m_PerkPoints", "m_SkillPointsAvailable",
            "m_PerkPointsAvailable", "m_CashAvailable",
            "m_IsGreatOne", "m_FurType", "m_Weight", "m_Score", "m_Gender",
            "m_SpeciesId", "m_Species", "m_AnimalIdList",
            "fur_rarity", "animal_rarity_rare", "animal_rarity_very_rare",
            "animal1_fur_type", "animal1_score", "trophy_variation_index",
            "variation_index", "is_great_one", "is_great_one_specific",
            "AnimalPopulationManagerTuning", "SAnimalPopulationManagerSaveData",
            "SAnimalPopulationReserveSaveData", "SAnimalPopulationSaveData",
            "SAnimalGroupSaveData", "SAnimalSaveData", "animal_population"
        };
        DecompInterface decomp = new DecompInterface();
        decomp.openProgram(currentProgram);
        Set<String> dumped = new HashSet<String>();
        try (FileWriter out = new FileWriter(getScriptArgs()[0])) {
            DataIterator it = currentProgram.getListing().getDefinedData(true);
            while (it.hasNext() && !monitor.isCancelled() && dumped.size() < 80) {
                Data data = it.next();
                Object raw = data.getValue();
                String value = raw == null ? data.getDefaultValueRepresentation() : raw.toString();
                boolean match = false;
                for (String needle : needles) {
                    if (value != null && value.contains(needle)) {
                        match = true;
                        break;
                    }
                }
                if (!match) continue;
                out.write("\n===== DATA " + data.getAddress() + " : " + value + " =====\n");
                ReferenceIterator refs = currentProgram.getReferenceManager().getReferencesTo(data.getAddress());
                while (refs.hasNext()) {
                    Reference ref = refs.next();
                    Function fn = currentProgram.getFunctionManager().getFunctionContaining(ref.getFromAddress());
                    if (fn == null) continue;
                    if (dumped.size() >= 80) break;
                    String key = fn.getEntryPoint().toString();
                    if (!dumped.add(key)) continue;
                    out.write("\n--- FUNCTION " + key + " " + fn.getName() + " ---\n");
                    out.write("REFERENCED AT " + ref.getFromAddress() + "\n");
                    DecompileResults result = decomp.decompileFunction(fn, 20, monitor);
                    if (result != null && result.decompileCompleted()) {
                        out.write(result.getDecompiledFunction().getC());
                    } else {
                        out.write("DECOMPILE FAILED: " + (result == null ? "null" : result.getErrorMessage()));
                    }
                    out.write("\n");
                    out.flush();
                }
            }
        } finally {
            decomp.dispose();
        }
    }
}
