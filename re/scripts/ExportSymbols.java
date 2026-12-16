// Ghidra headless post-script: dump every symbol in .data/.bss as "addr name".
// @category HotlinePabianitze
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.MemoryBlock;
import java.io.*;

public class ExportSymbols extends GhidraScript {
    @Override
    public void run() throws Exception {
        try (PrintWriter w = new PrintWriter(new File(getScriptArgs()[0]))) {
            for (Symbol s : currentProgram.getSymbolTable().getAllSymbols(true)) {
                MemoryBlock b = currentProgram.getMemory().getBlock(s.getAddress());
                if (b == null) continue;
                w.println(s.getAddress() + " " + b.getName() + " " + s.getName());
            }
        }
    }
}
