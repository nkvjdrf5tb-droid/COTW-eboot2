import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.util.task.TaskMonitor;
import ghidra.app.plugin.core.analysis.AutoAnalysisManager;
import java.io.ByteArrayInputStream;
import java.io.File;
import java.io.RandomAccessFile;
import java.io.FileWriter;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.*;

public class DumpGraphics extends ghidra.app.script.GhidraScript {
    static long u32(RandomAccessFile f) throws Exception { return Integer.toUnsignedLong(Integer.reverseBytes(f.readInt())); }
    static long u64(RandomAccessFile f) throws Exception { return Long.reverseBytes(f.readLong()); }
    static long readU32(byte[] b,int p){return Integer.toUnsignedLong(ByteBuffer.wrap(b,p,4).order(ByteOrder.LITTLE_ENDIAN).getInt());}
    static long readU64(byte[] b,int p){return ByteBuffer.wrap(b,p,8).order(ByteOrder.LITTLE_ENDIAN).getLong();}
    static String cstr(RandomAccessFile f,long off) throws Exception {
        f.seek(off); StringBuilder s=new StringBuilder(); int x;
        while((x=f.read())>0 && s.length()<512)s.append((char)x);
        return s.toString();
    }
    @Override public void run() throws Exception {
        if(getScriptArgs().length<2){println("Usage: DumpGraphics.java <eboot-file> <output-file>");return;}
        File eboot=new File(getScriptArgs()[0]); File outFile=new File(getScriptArgs()[1]);
        RandomAccessFile f=new RandomAccessFile(eboot,"r");
        long phoff; int phentsize,phnum;
        f.seek(32); phoff=u64(f); f.seek(54); phentsize=f.readUnsignedByte() | (f.readUnsignedByte()<<8); phnum=f.readUnsignedByte() | (f.readUnsignedByte()<<8);
        long dynOff=-1,dynSize=0,dlOff=-1,dlSize=0,relroOff=-1,relroVa=0,relroSize=0;
        for(int i=0;i<phnum;i++){
            f.seek(phoff+(long)i*phentsize);
            long type=u32(f); u32(f); long off=u64(f); long va=u64(f); u64(f);
            long fs=u64(f); u64(f); u64(f);
            if(type==2){dynOff=off;dynSize=fs;}
            if(type==0x61000000L){dlOff=off;dlSize=fs;}
            if(type==0x61000010L){relroOff=off;relroVa=va;relroSize=fs;}
        }
        if(dynOff<0||dlOff<0)throw new Exception("Missing dynamic or dynlibdata segment");
        Map<Long,List<Long>> tags=new HashMap<Long,List<Long>>();
        for(long p=dynOff;p+16<=dynOff+dynSize;p+=16){
            f.seek(p); long tag=u64(f),val=u64(f); if(tag==0)break;
            tags.computeIfAbsent(tag,k->new ArrayList<Long>()).add(val);
        }
        long strtab=tags.get(0x61000035L).get(0), symtab=tags.get(0x61000039L).get(0);
        long symsz=tags.get(0x6100003fL).get(0), jmprel=tags.get(0x61000029L).get(0), jmpSize=tags.get(0x6100002dL).get(0);
        Map<Long,String> libs=new HashMap<Long,String>();
        for(long v:tags.get(0x61000015L)){
            long idx=v&0xfffL, lid=(v>>>48)&0xffffL;
            libs.put(lid,cstr(f,dlOff+strtab+idx));
        }
        String[] names=new String[(int)(symsz/24)];
        for(int i=0;i<names.length;i++){
            f.seek(dlOff+symtab+(long)i*24); long name=u32(f);
            names[i]=name==0?"":cstr(f,dlOff+strtab+name);
        }
        Map<String,String> known=new HashMap<String,String>();
        known.put("xbxNatawohc","sceGnmSubmitAndFlipCommandBuffers");
        known.put("Ga6r7H6Y0RI","sceGnmSubmitAndFlipCommandBuffersForWorkload");
        known.put("w3BY+tAEiQY","sceVideoOutRegisterBuffers");
        known.put("i6-sR91Wt-4","sceVideoOutSetBufferAttribute");
        known.put("U46NwOiJpys","sceVideoOutSubmitFlip");
        known.put("","unknown");
        Map<String,Long> gotByName=new LinkedHashMap<String,Long>();
        try(FileWriter out=new FileWriter(outFile)){
            out.write("ELF graphics import map\n");
            for(long p=dlOff+jmprel;p+24<=dlOff+jmprel+jmpSize;p+=24){
                f.seek(p); long ro=u64(f),info=u64(f); u64(f);
                long si=info>>>32; if(si>=names.length)continue;
                String nid=names[(int)si]; if(nid.length()<15)continue;
                String hash=nid.substring(0,11);
                String libId=String.valueOf("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-".indexOf(nid.charAt(12)));
                String lib=libs.getOrDefault(Long.parseLong(libId),"?");
                String name=known.get(hash);
                if(name!=null){
                    gotByName.put(name,ro);
                    out.write(name+" | "+lib+" | NID="+nid+" | GOT_VA=0x"+Long.toHexString(ro)+"\n");
                }
            }
            out.write("\nGOT xrefs / callers:\n");
            if(relroOff>=0 && currentProgram.getMemory().getBlock(toAddr(relroVa))==null){
                byte[] bytes=new byte[(int)relroSize]; f.seek(relroOff); f.readFully(bytes);
                currentProgram.getMemory().createInitializedBlock("SCE_RELRO_analysis",toAddr(relroVa),new ByteArrayInputStream(bytes),relroSize,monitor,false);
                out.write("Loaded RELRO at 0x"+Long.toHexString(relroVa)+" size=0x"+Long.toHexString(relroSize)+"\n");
            }
            AutoAnalysisManager mgr=AutoAnalysisManager.getAnalysisManager(currentProgram);
            mgr.reAnalyzeAll(currentProgram.getMemory().getAllInitializedAddressSet()); mgr.startAnalysis(monitor);
            DecompInterface decomp=new DecompInterface(); decomp.openProgram(currentProgram);
            Set<String> dumped=new HashSet<String>();
            for(Map.Entry<String,Long> e:gotByName.entrySet()){
                Address target=toAddr(e.getValue());
                out.write("\n"+e.getKey()+" GOT "+target+"\n");
                ReferenceIterator it=currentProgram.getReferenceManager().getReferencesTo(target);
                int count=0;
                while(it.hasNext() && count<80){
                    Reference ref=it.next(); Address from=ref.getFromAddress();
                    Function fn=currentProgram.getFunctionManager().getFunctionContaining(from);
                    out.write("  XREF "+from+" type="+ref.getReferenceType()+" fn="+(fn==null?"<none>":fn.getEntryPoint())+"\n");
                    if(fn!=null && dumped.add(fn.getEntryPoint().toString())){
                        DecompileResults dr=decomp.decompileFunction(fn,30,monitor);
                        if(dr!=null && dr.decompileCompleted())out.write(dr.getDecompiledFunction().getC()+"\n");
                        else out.write("DECOMPILE FAILED "+(dr==null?"null":dr.getErrorMessage())+"\n");
                    }
                    count++;
                }
                out.write("  XREF_COUNT="+count+"\n");
            }
            decomp.dispose();
        } finally { f.close(); }
    }
}
