function nanoWorker() {
  const decoder = new TextDecoder(), encoder = new TextEncoder();
  let engine;
  async function init() {
    const bytes = Uint8Array.from(atob(nanoWasm), c => c.charCodeAt(0));
    const wasi = {proc_exit(){throw Error('合成処理が停止しました。')},
      fd_close:()=>8,fd_seek:()=>8,fd_write:()=>8,fd_fdstat_get:()=>8};
    const {instance} = await WebAssembly.instantiate(bytes,{wasi_snapshot_preview1:wasi});
    instance.exports._initialize();
    return instance.exports;
  }
  self.onmessage = async ({data:{index,text,id}}) => {
    try {
      const e=await (engine ||= init());
      const start=performance.now();
      const kanji=index<0 && /\p{Script=Han}/u.test(text);
      let reading=text;
      if(kanji){
        reading=text.split(/([、。？！?!,，\n]+)/).map(s=>{
          if(!/\p{Script=Han}/u.test(s))return s;
          const r=self.toKana(s);
          if(!r || r.includes('?'))throw Error('読みを推定できません。かなで入力してください。');
          return r;
        }).join('');
      }
      const input=encoder.encode(reading+'\0');
      if(input.length>1025)throw Error('文を短くしてください。');
      new Uint8Array(e.memory.buffer,e.text(),input.length).set(input);
      const n=e.render(index);
      const bytes=new Uint8Array(e.memory.buffer,e.detail(),Math.min(2048,e.memory.buffer.byteLength-e.detail()));
      const detail=decoder.decode(bytes.subarray(0,bytes.indexOf(0)));
      if(n===-2 || /exceeds|too long/.test(detail))throw Error('64音素を超えました。文を短くしてお試しください。');
      if(n<=0)throw Error('合成できません。記号や長音を確認し、かなで入力してください。');
      const pcm=new Int16Array(e.memory.buffer,e.pcm(),n).slice();
      self.postMessage({id,pcm,detail,reading,kanji,phones:e.phones(),ms:performance.now()-start},[pcm.buffer]);
    } catch(error){
      engine=null;
      self.postMessage({id,error:error.message});
    }
  };
}
