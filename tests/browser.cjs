const {chromium}=require('playwright-core');
(async()=>{
const b=await chromium.launch({channel:'chrome',headless:true,args:['--mute-audio']});
try{
const p=await b.newPage({viewport:{width:390,height:850}});
p.on('console',m=>console.log(m.text()));p.on('pageerror',console.error);
p.on('request',r=>{if(/^https?:/.test(r.url()))throw Error(r.url())});
await p.goto(require('url').pathToFileURL(require('path').resolve('docs/index.html')).href);
const terms=p.locator('#terms');
for(const width of [1280,390]){
 await p.setViewportSize({width,height:850});
 const compact=await terms.evaluate(el=>el.clientHeight);
 for(const close of ['#voice a[href="#voice"]','#terms .terms-close']){
  await p.click(width===1280?'nav a[href="#terms"]':'#voice a[href="#terms"]');
  if(await terms.evaluate(el=>el.clientHeight)<=compact)throw Error('terms did not expand');
  await p.click(close);
  if(await terms.evaluate(el=>el.clientHeight)!==compact || !await p.isVisible('#voice a[href="#terms"]'))
   throw Error('terms did not collapse');
 }
}
if(!await terms.isVisible() || !(await terms.innerText()).includes('Koyori') ||
   !await p.evaluate(()=>document.querySelector('#terms').getBoundingClientRect().bottom<=document.querySelector('#play').getBoundingClientRect().top))
 throw Error('Missing visible voice terms before playback');
const policy=await b.newPage({viewport:{width:390,height:850}})
await policy.goto(await p.locator('#terms a[href="licenses.html"]').evaluate(a=>a.href))
for(const key of ['voice','model','dictionary','wasm','apache']){
 if(!await policy.locator('#'+key).isVisible())throw Error('Missing license section '+key)
}
if(await policy.evaluate(()=>document.documentElement.scrollWidth>innerWidth))throw Error('License page overflow')
await policy.close()
for(let x of [0,1,2,3,4,5,6,'今日はいい天気ですね。','こんにちは、せかい。','25℃','{あめが:1}ふる。','{あめが:2}ふる。','か'.repeat(45),'あいうえお']){
 if(typeof x==='number')await p.locator('#choices button').nth(x).click();
 else await p.fill('textarea',x);
 await p.click('#play');
 await p.waitForFunction(()=>!document.querySelector('#result').hidden||document.querySelector('#message').textContent,null,{timeout:5000});
 console.log(x,await p.locator('#message').innerText(),await p.locator('#metrics').innerText(),await p.locator('#reading').innerText());
 if(x.length===45){if(!(await p.locator('#message').innerText()))throw Error('limit');continue}
 if(!await p.isVisible('#result'))throw Error('no result');
 await p.waitForFunction(()=>source && context.state==='running');
 await p.evaluate(()=>{
   if(document.querySelector('audio,a[download],#save'))throw Error('download UI');
   const audio=source.buffer;
   if(audio.sampleRate!==24000 || !audio.getChannelData(0).some(v=>v!==0))throw Error('invalid audio');
 });
 const accent=await p.innerText('#reading');
 if(x==='25℃' && !accent.replace(/[↓|]/g,'').endsWith('ド'))throw Error('Celsius');
 if(x==='{あめが:1}ふる。'&&!accent.includes('ア↓メガ'))throw Error('accent 1');
 if(x==='{あめが:2}ふる。'&&!accent.includes('アメ↓ガ'))throw Error('accent 2');
 if(x===2 && !accent.includes('|マイコンデ↓|'))throw Error('flat microcontroller accent');
 if(x===0 && !accent.includes('コンニチワ↓、コヨリデス↓'))throw Error('Koyori accent');
 if(!accent.includes('↓') || (x===1 && !accent.includes('コンニチワ↓')))throw Error('accent');
 if(x===6)await p.setViewportSize({width:1280,height:850});
 if(await p.evaluate(()=>document.documentElement.scrollWidth>innerWidth))throw Error('overflow')
}
await p.fill('textarea','今日は晴れです。');
await p.click('#play');
await p.click('#edit');
if(!/カ|キ|ハ|テ/.test(await p.inputValue('textarea')))throw Error('reading');
await p.click('#play');
await p.waitForFunction(()=>source && !document.querySelector('#result').hidden);
await p.click('#play');
await p.waitForFunction(()=>!source);
await p.evaluate(()=>{
  window.synthesisRequests=0;
  const post=worker.postMessage.bind(worker);
  worker.postMessage=(...args)=>{window.synthesisRequests++;post(...args)};
});
await p.click('#play');
await p.waitForFunction(()=>!!source);
if(await p.evaluate(()=>window.synthesisRequests)!==1)throw Error('replay skipped synthesis');
await p.waitForFunction(()=>!source);
await p.fill('textarea','こんにちは');
if(await p.isVisible('#result'))throw Error('stale result');
await p.click('#play');
await p.waitForFunction(()=>document.querySelector('#reading').textContent.includes('コンニチワ↓'));
await p.click('#how summary');
if(!await p.isVisible('#how article'))throw Error('missing explanation');
if(process.env.CHECK_PCM){
 const fs=require('fs');
 for(const [i,text] of ['コヨリです。','おはようございます。','これは、ほんです。','おげんきですか？','ESP32は3.3Vです。','こんにちは、オンセーゴーセーのデモです。','{あめが:1}ふる。','{あめが:2}ふる。'].entries()){
  const values=await p.evaluate(text=>new Promise((resolve,reject)=>{
   const w=new Worker(URL.createObjectURL(new Blob([nanoSource,'\n(',nanoWorker.toString(),')();'],{type:'text/javascript'})));
   w.onmessage=({data})=>{w.terminate();data.error?reject(Error(data.error)):resolve(Array.from(data.pcm))};
   w.onerror=()=>reject(Error('worker'));
   w.postMessage({text,id:1});
  }),text);
  const reference=fs.readFileSync('Nano'+i+'.pcm');
  if(values.length*2!==reference.length)throw Error('length '+text);
  let mse=0,power=0;
  values.forEach((v,k)=>{const y=reference.readInt16LE(2*k);mse+=(v-y)**2;power+=y*y});
  console.log(text,values.length,Math.sqrt(mse/power));
  if(!(mse/power<1e-4))throw Error('PCM '+text);
 }
}
console.log('PASS');
}finally{await b.close()}
})().catch(e=>{console.error(e);process.exit(1)})
