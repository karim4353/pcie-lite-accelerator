#!/usr/bin/env python3
import subprocess,sys,os
payloads = [1024, 4096, 16384, 65536]
out = []
for w in payloads:
    size = w*4
    p = subprocess.run(["../software/build/main","-h","127.0.0.1","-p","9000","-q"], cwd="verilator_fallback", capture_output=True, text=True)
    print(p.stdout)
    out.append(p.stdout)
