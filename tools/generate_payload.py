#!/usr/bin/env python3
import sys, struct, random
out = sys.argv[1] if len(sys.argv)>1 else 'examples/payloads/test.bin'
words = int(sys.argv[2]) if len(sys.argv)>2 else 1024
with open(out,'wb') as f:
    for i in range(words):
        f.write(struct.pack('<I', random.getrandbits(32)))
print('Wrote', out)
