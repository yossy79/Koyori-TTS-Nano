const {chromium}=require('../.build/node_modules/playwright-core'),fs=require('fs');
(async()=>{
const b=await chromium.launch({channel:'chrome',headless:true,args:['--mute-audio']});
try{
const p=await b.newPage({viewport:{width:390,height:850}});
p.on('console',m=>console.log(m.text()));p.on('pageerror',console.error);
p.on('request',r=>{if(/^https?:/.test(r.url()))throw Error(r.url())});
await p.goto(require('url').pathToFileURL(require('path').resolve('docs/index.html')).href);
const terms=p.locator('#terms');
if(!await terms.isVisible() || !(await terms.innerText()).includes('夢前黎') ||
   !await p.evaluate(()=>document.querySelector('#terms').getBoundingClientRect().bottom<=document.querySelector('#play').getBoundingClientRect().top))
 throw Error('Missing visible voice terms before playback');
const policy=await b.newPage({viewport:{width:390,height:850}})
await policy.goto(await p.locator('#terms a[href="licenses.html"]').evaluate(a=>a.href))
for(const key of ['voice','model','dictionary','wasm','apache']){
 if(!await policy.locator('#'+key).isVisible())throw Error('Missing license section '+key)
}
if(await policy.evaluate(()=>document.documentElement.scrollWidth>innerWidth))throw Error('License page overflow')
await policy.close()
for(let x of [0,1,2,3,4,5,6,'今日はいい天気ですね。','こんにちは、せかい。','か'.repeat(45),'あいうえお']){
 if(typeof x==='number')await p.locator('#choices button').nth(x).click();
 else await p.fill('textarea',x);
 await p.click('#play');
 await p.waitForFunction(()=>!document.querySelector('#result').hidden||document.querySelector('#message').textContent,null,{timeout:5000});
 console.log(x,await p.locator('#message').innerText(),await p.locator('#metrics').innerText(),await p.locator('#reading').innerText());
 if(x.length===45){if(!(await p.locator('#message').innerText()))throw Error('limit');continue}
 if(!await p.isVisible('#result'))throw Error('no result');
 await p.waitForFunction(()=>document.querySelector('audio').currentTime>0,null,{timeout:3000});
 let wav=await p.evaluate(async()=>Array.from(new Uint8Array(await (await fetch(document.querySelector('#save').href)).arrayBuffer())));
 fs.writeFileSync('.build/check-'+(typeof x==='number'?x:'custom'+x.length)+'.wav',Buffer.from(wav));
 if(typeof x==='number' && wav.length!==44+2*[23040,62720,92800,47104,61824,59520,55552][x])throw Error('duration');
 if(!wav.slice(44).some(v=>v!==0))throw Error('silent');
 if(x===6)await p.setViewportSize({width:1280,height:850});
 if(await p.evaluate(()=>document.documentElement.scrollWidth>innerWidth))throw Error('overflow')
}
await p.fill('textarea','今日は晴れです。');
await p.click('#play');
await p.click('#edit');
if(!/カ|キ|ハ|テ/.test(await p.inputValue('textarea')))throw Error('reading');
await p.click('#play');
await p.waitForSelector('#save');
const download=p.waitForEvent('download');
await p.click('#save');
if((await download).suggestedFilename()!=='koyori.wav')throw Error('download');
console.log('PASS');
}finally{await b.close()}
})().catch(e=>{console.error(e);process.exit(1)})
