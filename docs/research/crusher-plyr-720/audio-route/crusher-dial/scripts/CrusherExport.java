import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.nio.file.*;
import java.util.*;

// args: image(master|slave) outdir(static dir)
public class CrusherExport extends GhidraScript {
 static class T { long a; String n; boolean str; T(long a,String n,boolean s){this.a=a;this.n=n;str=s;} }
 Listing L; Memory M;
 Address A(long v){ return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(v); }
 String h(long v){ return String.format("0x%08X",v); }

 Function funcFor(Address insnAddr, boolean[] guessed) throws Exception {
  Function f=getFunctionContaining(insnAddr);
  if(f!=null) return f;
  // nearest plausible start: scan back for push {..,lr}
  for(long o=insnAddr.getOffset()&~1L; o>insnAddr.getOffset()-0x2000; o-=2){
   int hw=(M.getByte(A(o))&0xff)|((M.getByte(A(o+1))&0xff)<<8);
   boolean push16=(hw&0xFF00)==0xB500;
   boolean push32=false;
   if(hw==0xE92D){ int hw2=(M.getByte(A(o+2))&0xff)|((M.getByte(A(o+3))&0xff)<<8); push32=(hw2&0x4000)!=0; }
   if(push16||push32){
    disassemble(A(o));
    Function g=createFunction(A(o),null);
    if(g!=null){ guessed[0]=true; Function c=getFunctionContaining(insnAddr); if(c!=null) return c; }
    break;
   }
  }
  return null;
 }

 public void run() throws Exception {
  String[] args=getScriptArgs(); String img=args[0]; String od=args[1];
  L=currentProgram.getListing(); M=currentProgram.getMemory();
  List<T> ts=new ArrayList<>();
  if(img.equals("master")){
   long[] a={0x0420F4B0L,0x0420F4B1L,0x0420F4A0L,0x04247C14L,0x04247C3CL,0x04247C50L,0x04247C34L,0x0420F4B4L};
   String[] n={"crusher_level","crusher_target","crusher_gate","crusher_onflag","crusher_gaintbl","crusher_modecache","crusher_preset_word","chip11_descriptor"};
   for(int i=0;i<a.length;i++) ts.add(new T(a[i],n[i],false));
  } else {
   long[] a={0x14235EE4L,0x14235EE8L,0x142028BCL,0x142028BDL,0x142028C0L,0x142028C1L};
   String[] n={"dial_raw","slave_adc2","slave_level_word","slave_level","dial_pos_word","dial_level"};
   for(int i=0;i<a.length;i++) ts.add(new T(a[i],n[i],false));
  }
  // strings containing "crusher" (case-insensitive)
  Set<Long> seen=new HashSet<>();
  for(MemoryBlock b:M.getBlocks()){
   if(!b.isInitialized()) continue;
   byte[] buf=new byte[(int)b.getSize()]; b.getBytes(b.getStart(),buf);
   String low=new String(buf,"ISO-8859-1").toLowerCase();
   int p=0;
   while((p=low.indexOf("crusher",p))>=0){
    int s=p; while(s>0 && buf[s-1]>=0x20 && buf[s-1]<0x7f) s--;
    int e=p; while(e<buf.length && buf[e]>=0x20 && buf[e]<0x7f) e++;
    long addr=b.getStart().getOffset()+s;
    if(seen.add(addr)) ts.add(new T(addr,new String(buf,s,e-s,"ISO-8859-1"),true));
    p=e;
   }
  }
  StringBuilder X=new StringBuilder();
  Set<Long> funcs=new TreeSet<>();
  Map<Long,Set<String>> fnames=new HashMap<>();
  Map<String,Integer> counts=new LinkedHashMap<>();
  for(T t:ts) counts.put(t.n,0);
  // all pool words
  long base=currentProgram.getMinAddress().getOffset(), end=currentProgram.getMaxAddress().getOffset();
  for(long pa=base&~3L; pa+3<=end; pa+=4){
   if(pa<base) continue;
   long w=(M.getInt(A(pa)))&0xFFFFFFFFL;
   for(T t:ts){
    long d=w-t.a;
    if(t.str? d!=0 : (d<-0x10||d>0x10)) continue;
    String name=t.n+(d!=0?("+off"+(d>0?"+":"-")+"0x"+Long.toHexString(Math.abs(d))):"");
    Set<Long> insns=new TreeSet<>();
    for(Reference r:getReferencesTo(A(pa))) insns.add(r.getFromAddress().getOffset());
    // raw scan: ldr Rt,[pc,#imm] 16-bit within 1020 bytes before the pool word
    for(long o=pa-1020; o<pa; o+=2){
     if(o<base) continue;
     int hw=(M.getByte(A(o))&0xff)|((M.getByte(A(o+1))&0xff)<<8);
     if((hw&0xF800)==0x4800){
      long tgt=((o+4)&~3L)+((hw&0xff)*4L);
      if(tgt==pa) insns.add(o);
     }
    }
    for(long io:insns){
     Address ia=A(io);
     Instruction ins=L.getInstructionAt(ia);
     if(ins==null){ if(L.getCodeUnitAt(ia)==null||!(L.getCodeUnitAt(ia) instanceof Data) || ((Data)L.getCodeUnitAt(ia)).getBaseDataType().getName().startsWith("undefined")){ disassemble(ia); ins=L.getInstructionAt(ia);} }
     if(ins==null) continue;
     boolean[] g={false};
     Function f=funcFor(ia,g);
     String fe=f==null?"NONE":h(f.getEntryPoint().getOffset())+(g[0]?"?":"");
     X.append(img+"\t"+h(t.a)+"\t"+name+"\t"+h(pa)+"\t"+h(io)+"\t"+fe+"\n");
     counts.merge(t.n,1,Integer::sum);
     if(f!=null){ long en=f.getEntryPoint().getOffset(); funcs.add(en); fnames.computeIfAbsent(en,k->new TreeSet<>()).add(name); }
    }
   }
  }
  Files.writeString(Path.of(od,"xrefs.tsv"),X.toString(),StandardOpenOption.CREATE,StandardOpenOption.APPEND);
  StringBuilder C=new StringBuilder();
  for(Map.Entry<String,Integer> e:counts.entrySet()) C.append(img+"\t"+e.getKey()+"\t"+e.getValue()+"\n");
  Files.writeString(Path.of(od,"counts-"+img+".txt"),C.toString());
  // extras
  long[] extra=img.equals("master")?new long[]{0x0824CC5CL,0x0824CBE0L,0x0824D104L,0x0824D106L,0x0824CFE0L,0x0824CEE0L,0x0824C864L,0x0824CCBCL,0x0824CF26L}:new long[]{0x0814CE44L};
  for(long e:extra){
   Address a=A(e);
   Function f=getFunctionAt(a);
   if(f==null){ disassemble(a); f=createFunction(a,null); }
   if(f==null){ println("EXTRA function creation failed at "+h(e)); fnames.computeIfAbsent(e,k->new TreeSet<>()).add("(create failed)"); continue; }
   long en=f.getEntryPoint().getOffset(); funcs.add(en); fnames.computeIfAbsent(en,k->new TreeSet<>()).add("(brief)");
  }
  DecompInterface d=new DecompInterface(); d.openProgram(currentProgram);
  StringBuilder D=new StringBuilder(), K=new StringBuilder();
  try{
   for(long en:funcs){
    Function f=getFunctionAt(A(en)); if(f==null) continue;
    D.append("/* "+img+" function at "+h(en)+" (xref targets: "+String.join(", ",fnames.get(en))+") */\n");
    var r=d.decompileFunction(f,60,monitor);
    if(r.decompileCompleted()) D.append(r.getDecompiledFunction().getC()); else D.append("/* DECOMPILE FAILED: "+r.getErrorMessage()+" */\n");
    D.append("\n");
    for(Reference r2:getReferencesTo(f.getEntryPoint())){
     if(!(r2.getReferenceType().isCall()||r2.getReferenceType().isJump())) continue;
     Function cf=getFunctionContaining(r2.getFromAddress());
     K.append(img+"\t"+h(en)+"\t"+h(r2.getFromAddress().getOffset())+"\t"+(cf==null?"NONE":h(cf.getEntryPoint().getOffset()))+"\n");
    }
   }
  } finally { d.dispose(); }
  Files.writeString(Path.of(od,img.equals("master")?"master-crusher.c":"slave-dial.c"),D.toString());
  Files.writeString(Path.of(od,"callers-"+img+".txt"),K.toString());
  if(img.equals("master")){
   disassemble(A(0x0824D0F0L));
   StringBuilder S=new StringBuilder();
   Address s=A(0x0824D0F0L), e=A(0x0824D160L);
   for(CodeUnit cu:L.getCodeUnits(s,true)){
    if(cu.getAddress().compareTo(e)>0) break;
    StringBuilder by=new StringBuilder(); for(byte b:cu.getBytes()) by.append(String.format("%02x",b&0xff));
    String mn=cu.getMnemonicString(); StringBuilder ops=new StringBuilder();
    for(int i=0;i<cu.getNumOperands();i++){ if(i>0) ops.append(", "); ops.append(cu.getDefaultOperandRepresentation(i)); }
    S.append(String.format("%s\t%s\t%s\t%s\n",cu.getAddress(),by,mn,ops));
   }
   Files.writeString(Path.of(od,"master-0824D106.asm"),S.toString());
  }
 }
}
