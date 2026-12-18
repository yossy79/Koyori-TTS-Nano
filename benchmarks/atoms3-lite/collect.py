import serial,time,sys
with serial.Serial(sys.argv[1],115200,timeout=12) as port, open('capture.txt','w') as f:
 time.sleep(3)
 port.reset_input_buffer()
 port.write(b'g')
 for i in range(65):
  s=port.readline().decode(errors='replace').strip()
  print(s,flush=True)
  print(s,file=f,flush=True)
  if s=='DONE':break
  if s=='ERROR' or (i>4 and not s): raise RuntimeError(s)
