// Focused internal dispatch recovery. Never modifies the input binary.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.nio.file.*;
public class RuneParticleFunctions extends GhidraScript {
 public void run() throws Exception {
  String[] names={"ParticleEmitterInit","ParticleEmitterTick","ParticleEmitterSpawn","ParticleEmitterUpdate","ParticleBeamInit","ParticleBeamUpdate"};
  long[] entries={0x103a2070L,0x103a2150L,0x103a2300L,0x103a32b0L,0x103a2f70L,0x103a3730L};
  DecompInterface d=new DecompInterface(); d.openProgram(currentProgram);
  for(int i=0;i<entries.length;i++){
   Address a=toAddr(entries[i]); disassemble(a); Function f=getFunctionAt(a); if(f==null)f=createFunction(a,names[i]);
   if(f==null)throw new Exception("Could not define "+names[i]);
   DecompileResults r=d.decompileFunction(f,90,monitor);
   String text="// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.\n// Original Engine.dll SHA-256: "+currentProgram.getExecutableSHA256()+"\n// Entry: "+a+"\n";
   if(r.getDecompiledFunction()!=null)text+=r.getDecompiledFunction().getC(); else text+=r.getErrorMessage();
   Files.writeString(Path.of(getScriptArgs()[0],"Engine."+names[i]+".cpp"),text);
   println(names[i]+" "+a+" complete="+r.decompileCompleted());
  }
  d.dispose();
 }
}
