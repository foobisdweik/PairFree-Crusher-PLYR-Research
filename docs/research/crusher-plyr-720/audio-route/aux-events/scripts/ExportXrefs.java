import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.listing.Function;
import java.math.BigInteger;
import java.nio.file.Files;
import java.nio.file.Path;

// Args: <output .txt path> <addr> <addr> ...
// For each target A, lists references to A and A+1 (getReferencesTo)
// and every 4-byte-aligned little-endian word equal to A or A+1 (literal pool scan).
public class ExportXrefs extends GhidraScript {
 private String fn(Address a) {
  Function f = currentProgram.getFunctionManager().getFunctionContaining(a);
  if (f == null) return "none none";
  return f.getEntryPoint() + " " + f.getName();
 }
 public void run() throws Exception {
  if (currentProgram.getListing().getNumInstructions() == 0)
   currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"), currentProgram.getMinAddress(), currentProgram.getMaxAddress(), BigInteger.ONE);
  String[] args = getScriptArgs();
  StringBuilder o = new StringBuilder("# target | from | type | function_entry function_name\n");
  for (int i = 1; i < args.length; i++) {
   long base = Long.decode(args[i]);
   for (long t = base; t <= base + 1; t++) {
    Address ta = toAddr(t);
    o.append("\n## target " + ta + (t == base ? "" : " (Thumb bit)") + "\n");
    for (Reference r : getReferencesTo(ta))
     o.append(ta + " | " + r.getFromAddress() + " | " + r.getReferenceType() + " | " + fn(r.getFromAddress()) + "\n");
    byte[] want = new byte[] {(byte) t, (byte) (t >> 8), (byte) (t >> 16), (byte) (t >> 24)};
    for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
     if (!b.isInitialized()) continue;
     Address s = b.getStart();
     long len = b.getSize();
     byte[] buf = new byte[4];
     for (long off = 0; off + 4 <= len; off++) {
      Address w = s.add(off);
      if ((w.getOffset() & 3) != 0) continue;
      if (b.getBytes(w, buf) != 4) continue;
      if (buf[0] == want[0] && buf[1] == want[1] && buf[2] == want[2] && buf[3] == want[3])
       o.append(ta + " | " + w + " | literal | " + fn(w) + "\n");
     }
    }
   }
  }
  Files.writeString(Path.of(args[0]), o.toString());
 }
}
