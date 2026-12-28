import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.*;

// Args: <output .txt path> <addr inside function>
// Lists every bl/blx/b.w instruction in the function that has a fixed target.
public class ListCalls extends GhidraScript {
 public void run() throws Exception {
  String[] args = getScriptArgs();
  Function f = getFunctionContaining(toAddr(Long.decode(args[1])));
  StringBuilder o = new StringBuilder();
  if (f == null) { o.append("no function\n"); Files.writeString(Path.of(args[0]), o.toString()); return; }
  o.append("# function " + f.getEntryPoint() + " " + f.getName() + "\n# call_site | mnemonic | target | target_in_function\n");
  for (Instruction i : currentProgram.getListing().getInstructions(f.getBody(), true)) {
   String m = i.getMnemonicString().toLowerCase();
   if (!(m.equals("bl") || m.equals("blx") || m.equals("b.w"))) continue;
   Address t = null;
   for (Address fl : i.getFlows()) { t = fl; break; }
   if (t == null) { o.append(i.getAddress() + " | " + m + " | (no fixed target) | -\n"); continue; }
   o.append(i.getAddress() + " | " + m + " | " + t + " | " + (f.getBody().contains(t) ? "yes" : "no") + "\n");
  }
  Files.writeString(Path.of(args[0]), o.toString());
 }
}
