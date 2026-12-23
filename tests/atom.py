import serial,time
with serial.Serial("COM3",115200,timeout=.35) as s:
 for _ in range(20):
  s.write(b"?\n")
  line=s.readline()
  if line.startswith(b"READY 1 1"):break
 else:raise RuntimeError(line)
 print(line.decode(),flush=True)
 sid=0
 s.reset_input_buffer()
 for text in ["コヨリです。","おはようございます。","これは、ほんです。","おげんきですか？","ESP32は3.3Vです。","こんにちは、オンセーゴーセーのデモです。","{あめが:1}ふる。","{あめが:2}ふる。"]:
  print(text,flush=True)
  s.write((text+"\n").encode())
  end=time.time()+10
  while time.time()<end:
   line=s.readline().decode(errors='replace').strip()
   if line: print(line,flush=True)
   if line.startswith("RESULT "):n=int(line.split()[1])
   if line=='DONE 1':break
   if line.startswith(('ERR','DONE 0')):raise RuntimeError(line)
  else:raise TimeoutError()
  s.timeout=4
  s.write(b"PCM\n")
  pcm=s.read(n*2)
  if len(pcm)!=n*2: raise IOError("incomplete PCM transfer")
  open("atom"+str(sid)+".pcm","wb").write(pcm)
  sid+=1
  s.timeout=.35
  time.sleep(.25)
