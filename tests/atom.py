"""Run with an Atom S3R + Echo Base or an original Atom Echo flashed with example 04. Plays audio."""
import sys
import time
import serial

with serial.Serial(sys.argv[1], 115200, timeout=.25) as port:
    def send(s):
        port.write((s+'\n').encode('utf8'))

    def expect(prefix, timeout=6):
        deadline=time.monotonic()+timeout
        while time.monotonic()<deadline:
            s=port.readline().decode('utf8','replace').strip()
            if not s:
                continue
            print(s,flush=True)
            if s.startswith(prefix):
                return s
            if s.startswith(('ERR','Guru','abort','panic')):
                raise RuntimeError(s)
        raise TimeoutError(prefix)

    time.sleep(1)
    port.reset_input_buffer()
    send('?')
    expect('READY 1 BUSY 0')
    send('こんにちは、こよりです。')
    expect('START')
    expect('DONE コンニチワ↓、コヨリデス↓')
    send('このちいさなマイコンでつくっています。')
    expect('START')
    time.sleep(.45)
    send('?')
    expect('READY 1 BUSY 1')
    send('!')
    expect('ERR stopped')
    send('マイコンです。')
    expect('START')
    expect('DONE マイコンデス↓')
    send('か'*45)
    expect('START')
    expect('ERR over 64')
    send('ESP32は3.3Vです。')
    expect('START')
    expect('DONE ')
    send('?')
    expect('READY 1 BUSY 0')
    print('PASS')
