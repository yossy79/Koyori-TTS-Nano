import subprocess,ctypes,ctypes.wintypes as w,sys
class Counters(ctypes.Structure):
    _fields_=[('cb',w.DWORD),('faults',w.DWORD),('peak',ctypes.c_size_t),('other',ctypes.c_size_t*7)]
get=ctypes.windll.psapi.GetProcessMemoryInfo
get.argtypes=[w.HANDLE,ctypes.POINTER(Counters),w.DWORD]
with open(sys.argv[1],'wb') as f:
    p=subprocess.Popen(['.build/host.exe'],stdout=f)
    ram=Counters()
    peak=0
    while p.poll() is None:
        if get(int(p._handle),ctypes.byref(ram),ctypes.sizeof(ram)): peak=ram.peak
        try:p.wait(timeout=.005)
        except subprocess.TimeoutExpired:pass
    assert p.returncode==0 and peak>0
    print('Peak working set KiB',peak/1024)
