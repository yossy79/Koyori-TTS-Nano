"""Send one UTF-8 request and wait for the terminal status line."""
import argparse
from pathlib import Path
import sys
import time
import serial

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("port")
    parser.add_argument("text")
    parser.add_argument("--preview", action="store_true")
    args = parser.parse_args()
    text = args.text.encode("utf-8")
    if not text or len(text)>1024 or any(c in text for c in (b"\n",b"\r",b"\0")):
        parser.error("expected one nonempty UTF-8 line (max 1024 bytes)")
    if text not in (b"/info",b"/terms"):
        notice = Path(__file__).resolve().parents[1] / 'NOTICE.md'
        print(notice.read_text('utf8'), file=sys.stderr, flush=True)
    line = text if text in (b"/info", b"/terms") else (b"p " if args.preview else b"t ") + text
    with serial.Serial(args.port, 115200, timeout=0.5, write_timeout=3) as device:
        time.sleep(1)
        device.reset_input_buffer()
        device.write(line+b"\n")
        deadline = time.monotonic()+60
        pending = bytearray()
        while time.monotonic()<deadline:
            pending.extend(device.readline())
            if pending.endswith(b"\n"):
                reply = pending.decode("utf-8", errors="replace").strip()
                pending.clear()
                print(reply)
                if reply.startswith("OK "):
                    return 0
                if reply.startswith("ERR "):
                    return 1
    raise SystemExit("Timed out waiting for SerialEcho")

if __name__ == "__main__":
    raise SystemExit(main())
