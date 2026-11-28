import ghidra.app.script.GhidraScript;
import java.math.BigInteger;
public class SetThumb extends GhidraScript {
 public void run() throws Exception {
  if(currentProgram.getListing().getNumInstructions()==0) currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"),currentProgram.getMinAddress(),currentProgram.getMaxAddress(),BigInteger.ONE);
 }
}
