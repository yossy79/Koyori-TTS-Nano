
const samples = [
  "聞こえますか？",
  "こんにちは、オンセーゴーセーのデモです。",
  "この声は、今、この小さなマイコンで作っています。",
  "まだまだ、開発中です。",
  "手のひらサイズの、音声合成です。",
  "今日は、どんな音が聞こえるかな？",
  "一緒にロボットを組み立ててみませんか。"
];
const byId = id => document.getElementById(id);
const number = i => String(i+1).padStart(2,'0');
let current = 0;
function select(index){
  current = (index + samples.length) % samples.length;
  byId('sentence').value = samples[current];
  reset();
  byId('track').textContent = 'SAMPLE ' + number(current) + ' / 07';
  Array.from(byId('choices').children).forEach((button,i) => {
    button.setAttribute('aria-pressed', String(i === current));
  });
}
samples.forEach((sample,i) => {
  const button = document.createElement('button');
  button.textContent = number(i);
  button.setAttribute('aria-label','例文' + (i+1) + ' ' + sample);
  button.onclick = () => select(i);
  byId('choices').append(button);
});
byId('prev').onclick = () => select(current-1);
byId('next').onclick = () => select(current+1);

// Decorative scope illustration, independent of the selected sentence.
for(let i=0;i<60;i++){
  const x = 4 + i*8;
  if(Math.abs(x-240)<82) continue;
  const h = 1 + 44*Math.sin(Math.PI*(x<240?x:480-x)/158)**2*(.25+.75*Math.cos(i*1.27)**2);
  const line = document.createElementNS('http://www.w3.org/2000/svg','path');
  line.setAttribute('d','M'+x+' '+(85-h)+'v'+2*h);
  byId('bars').append(line);
}
const field=byId('sentence'),play=byId('play'),message=byId('message');
const statusLight=document.querySelector('.status');
let worker,context,buffer,source,revision=0,busy=false,reading='';
function state(label,live=false){
  statusLight.textContent=label;
  statusLight.classList.toggle('live',live);
  play.disabled=busy||!field.value.trim();
  play.textContent=busy?'合成中…':!!source?'■　停止':buffer?'▶　もう一度再生':'▶　合成して再生';
  document.querySelector('.screen').classList.toggle('speaking',!!source);
}
function reset(){
  revision++;
  busy=false;
  stopPlayback();
  buffer=null;
  byId('result').hidden=true;
  byId('counter').textContent=[...field.value].length+' / 64 文字';
  message.textContent='';
  state('入力待ち');
}
field.oninput=()=>{
  reset();
  const match=samples.indexOf(field.value.trim());
  byId('track').textContent=match<0?'CUSTOM TEXT':'SAMPLE '+number(match)+' / 07';
  Array.from(byId('choices').children).forEach((btn,i)=>btn.setAttribute('aria-pressed',String(i===match)));
  if(match>=0)current=match;
};
function stopPlayback(){
  if(!source)return;
  source.onended=null;
  source.stop();
  source.disconnect();
  source=null;
}
function start(){
  const node=context.createBufferSource();
  node.buffer=buffer;
  node.connect(context.destination);
  node.onended=()=>{
    node.disconnect();
    if(source!==node)return;
    source=null;
    state('合成完了',true);
  };
  source=node;
  node.start();
  state('再生中',true);
}
function fail(msg){
  busy=false;
  state('入力を確認');
  message.textContent=msg;
}
function init(){
  const ref=URL.createObjectURL(new Blob([nanoSource,'\n(',nanoWorker.toString(),')();'],{type:'text/javascript'}));
  try{worker=new Worker(ref)}finally{URL.revokeObjectURL(ref)}
  worker.onerror=()=>{worker.terminate();worker=null;fail('合成エンジンを読み込めませんでした。ページを再読み込みしてください。')};
  worker.onmessage=({data})=>{
    if(data.id!==revision)return;
    busy=false;
    if(data.error)return fail(data.error);
    // Play PCM directly. Never create a downloadable audio file or URL.
    buffer=context.createBuffer(1,data.pcm.length,24000);
    const channel=buffer.getChannelData(0);
    for(let i=0;i<channel.length;i++)channel[i]=data.pcm[i]/32768;
    byId('metrics').textContent=data.phones+'音素 · '+Math.round(data.ms)+' ms · '+(data.pcm.length/24000).toFixed(2)+'秒';
    byId('reading').textContent=data.detail?'推定アクセント　'+data.detail:'実機と同じ音素データを使用';
    reading=data.reading;
    byId('edit').hidden=!data.kanji;
    byId('result').hidden=false;
    start();
  };
}
byId('edit').onclick=()=>{field.value=reading;field.oninput();field.focus()};
play.onclick=async()=>{
  if(busy)return;
  message.textContent='';
  if(source){stopPlayback();state('停止中');return}
  const id=revision;
  busy=true;
  try{
    context??=new AudioContext();
    await context.resume();
  }catch{
    if(id===revision)fail('音声を再生できません。ブラウザの音声設定を確認してください。');
    return;
  }
  if(id!==revision)return;
  busy=false;
  if(buffer){start();return}
  const text=field.value.normalize('NFKC').trim();
  if(!text||!/[\p{L}\p{N}]/u.test(text))return fail('読み上げる文章を入力してください。');
  busy=true;
  state('合成中');
  try{
    if(!worker)init();
    worker.postMessage({index:samples.findIndex(s=>s.normalize('NFKC')===text),text,id:revision});
  }catch{fail('このブラウザでは合成エンジンを起動できません。')}
};
field.addEventListener('keydown',e=>{if(!e.isComposing&&(e.ctrlKey||e.metaKey)&&e.key==='Enter')play.click()});
select(current);
