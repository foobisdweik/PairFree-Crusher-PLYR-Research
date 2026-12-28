import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Path;

// Args: <output .c path> <addr> <addr> ...
// For each addr: use the containing function. If none, walk back in 2-byte steps
// (at most 0x400 bytes) to the first halfword that is a Thumb PUSH with LR:
// 16-bit 0xB5xx, or 32-bit 0xE92D followed by a halfword with bit 14 set.
// Then disassemble there, create the function, and decompile it.
public class ExportContaining extends GhidraScript {
 private int hw(Address a) throws Exception {
  return getShort(a) & 0xFFFF;
 }
 public void run() throws Exception {
  if (currentProgram.getListing().getNumInstructions() == 0)
   currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"), currentProgram.getMinAddress(), currentProgram.getMaxAddress(), BigInteger.ONE);
  String[] args = getScriptArgs();
  DecompInterface d = new DecompInterface();
  d.openProgram(currentProgram);
  StringBuilder o = new StringBuilder("/* Functions containing given addresses. */\n");
  try {
   for (int i = 1; i < args.length; i++) {
    Address in = toAddr(Long.decode(args[i]));
    Function f = getFunctionContaining(in);
    String how = "existing";
    if (f == null) {
     Address found = null;
     for (long back = 0; back <= 0x400; back += 2) {
      Address c = in.subtract(back);
      int h;
      try { h = hw(c); } catch (Exception e) { break; }
      boolean push16 = (h & 0xFF00) == 0xB500;
      boolean push32 = false;
      if (h == 0xE92D) {
       try { push32 = (hw(c.add(2)) & 0x4000) != 0; } catch (Exception e) {}
      }
      if (push16 || push32) { found = c; break; }
     }
     if (found == null) {
      o.append("\n/* input " + in + " : no PUSH {..,LR} found within 0x400 bytes */\n");
      println("input " + in + " entry NONE");
      continue;
     }
     disassemble(found);
     f = getFunctionAt(found);
     if (f == null) f = createFunction(found, "aux_" + found);
     how = "created";
    }
    if (f == null) {
     o.append("\n/* input " + in + " : function creation failed */\n");
     println("input " + in + " entry NONE");
     continue;
    }
    o.append("\n/* input " + in + " function entry " + f.getEntryPoint() + " (" + how + ") */\n");
    println("input " + in + " entry " + f.getEntryPoint() + " (" + how + ")");
    var r = d.decompileFunction(f, 45, monitor);
    if (r.decompileCompleted()) o.append(r.getDecompiledFunction().getC());
    else o.append(r.getErrorMessage());
   }
   Files.writeString(Path.of(args[0]), o.toString());
  } finally { d.dispose(); }
 }
}
