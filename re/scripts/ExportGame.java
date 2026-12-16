// Ghidra headless post-script: decompile the game's own functions (main.cc and
// helpers, which come before the Allegro/libc code in .text) into re/decomp/.
//
// Before decompiling it:
//  - marks exit() & co. noreturn,
//  - marks .data/.bss volatile (keyboard/timer globals are written from IRQ
//    handlers; otherwise busy-wait loops look infinite and code is pruned),
//  - applies cdecl prototypes to game, Allegro and libc functions so call
//    sites keep their arguments.
// @category HotlinePabianitze
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.app.util.cparser.C.CParserUtils;
import ghidra.program.model.data.FunctionDefinitionDataType;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.util.*;

public class ExportGame extends GhidraScript {
    static final String[] GAME = {
        "_main", "_ray_cast__Fv", "_sort_sprites__FPi", "_draw_sprite__FPiP7Tsprite",
        "_draw_monster__FPiP8Tmonster", "_loadmap__FPc", "_loadmap2__FPc",
        "_move_fire_ball__FP7Tsprite", "_check_bullet_collison_with_monster__FP7Tsprite",
        "_monster_move__FP8Tmonster", "_map__Fv", "_allocate_mem__Fv", "_load_gfx_data__Fv",
        "_setmode__Fs", "_load_pcx__FPcPUcs", "_write_pcx__FPUcPc", "_set_pal__FPA3_Uci",
        "_build_tables__Fv", "_keyboard_handler__Fv"
    };

    static final String[] SIGS = {
        "int _main(void)",
        "void _ray_cast__Fv(void)",
        "void _sort_sprites__FPi(int *buf)",
        "void _draw_sprite__FPiP7Tsprite(int *buf, void *spr)",
        "void _draw_monster__FPiP8Tmonster(int *buf, void *mon)",
        "void _loadmap__FPc(char *name)",
        "void _loadmap2__FPc(char *name)",
        "void _move_fire_ball__FP7Tsprite(void *spr)",
        "void _check_bullet_collison_with_monster__FP7Tsprite(void *spr)",
        "void _monster_move__FP8Tmonster(void *mon)",
        "void _map__Fv(void)",
        "void _allocate_mem__Fv(void)",
        "void _load_gfx_data__Fv(void)",
        "void _setmode__Fs(short mode)",
        "void _load_pcx__FPcPUcs(char *name, unsigned char *dst, short pitch)",
        "void _write_pcx__FPUcPc(unsigned char *src, char *name)",
        "void _set_pal__FPA3_Uci(unsigned char *pal, int add)",
        "void _build_tables__Fv(void)",
        "void _keyboard_handler__Fv(void)",
        "void *_load_sample(char *name)",
        "int _play_sample(void *spl, int vol, int pan, int freq, int loop)",
        "void _stop_sample(void *spl)",
        "void _destroy_sample(void *spl)",
        "int _install_sound(int digi, int midi, char *cfg)",
        "int _set_gfx_mode(int card, int w, int h, int vw, int vh)",
        "void *_load_bitmap(char *name, void *pal)",
        "void _set_pallete(void *pal)",
        "void _blit(void *src, void *dst, int sx, int sy, int dx, int dy, int w, int h)",
        "void _destroy_bitmap(void *bmp)",
        "int _play_fli(char *name, void *bmp, int loop, void *callback)",
        "void _textcolor(int c)",
        "void _textbackground(int c)",
        "int _cprintf(char *fmt, ...)",
        "int _printf(char *fmt, ...)",
        "void _clrscr(void)",
        "void *_fopen(char *name, char *mode)",
        "int _fclose(void *f)",
        "int _fscanf(void *f, char *fmt, ...)",
        "int _fread(void *p, int sz, int n, void *f)",
        "int _fwrite(void *p, int sz, int n, void *f)",
        "int _fseek(void *f, int off, int whence)",
        "int _putc(int c, void *f)",
        "void *_malloc(int n)",
        "void *_memset(void *p, int c, int n)",
        "int _random(void)",
        "int _clock(void)",
        "void _delay(int ms)",
        "void _sound(int hz)",
        "int _abs(int v)",
        "void _dosmemput(void *src, int n, int addr)",
        "double _sqrt(double v)",
        "double _sin(double v)",
        "double _cos(double v)",
        "double _tan(double v)",
        "double _atan2(double y, double x)",
        "double _fabs(double v)",
    };

    Function findFn(String name) {
        for (Function g : currentProgram.getFunctionManager().getFunctions(true))
            if (g.getName().equals(name)) return g;
        return null;
    }

    @Override
    public void run() throws Exception {
        String outDir = getScriptArgs()[0];
        for (Function g : currentProgram.getFunctionManager().getFunctions(true)) {
            String n = g.getName();
            if (n.equals("_exit") || n.equals("__exit") || n.equals("_abort"))
                g.setNoReturn(true);
        }
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (b.getName().equals(".data") || b.getName().equals(".bss")) b.setVolatile(true);
        }
        for (String sig : SIGS) {
            String name = sig.replaceAll("^.*?\\b(_\\w+)\\(.*$", "$1");
            Function f = findFn(name);
            if (f == null) { println("NOSIG " + name); continue; }
            FunctionDefinitionDataType def = CParserUtils.parseSignature((ghidra.app.services.DataTypeManagerService) null, currentProgram, sig, true);
            if (def == null) { println("BADSIG " + sig); continue; }
            new ApplyFunctionSignatureCmd(f.getEntryPoint(), def, SourceType.USER_DEFINED).applyTo(currentProgram);
            f.setCallingConvention("__cdecl");
        }
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        for (String name : GAME) {
            Function f = findFn(name);
            if (f == null) { println("MISSING " + name); continue; }
            DecompileResults r = d.decompileFunction(f, 600, monitor);
            String c = r.decompileCompleted() ? r.getDecompiledFunction().getC() : ("// FAILED: " + r.getErrorMessage());
            try (PrintWriter w = new PrintWriter(new File(outDir, name.replaceAll("^_", "") + ".c"))) {
                w.println("// " + name + " @ " + f.getEntryPoint());
                w.print(c);
            }
            println("OK " + name);
        }
    }
}
