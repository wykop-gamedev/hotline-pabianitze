# Read typed values from start.coff by virtual address (file offset = vma - 0x1000).
# usage: peek.py <coff> <type:d|i|s|b|f> <hexaddr> [count]
import struct, sys
d = open(sys.argv[1], 'rb').read()
t, a = sys.argv[2], int(sys.argv[3], 16)
n = int(sys.argv[4]) if len(sys.argv) > 4 else 1
o = a - 0x1000
if t == 's':
    print(d[o:d.index(b'\0', o)].decode('latin1'))
else:
    fmt, sz = {'d': ('<d', 8), 'f': ('<f', 4), 'i': ('<i', 4), 'h': ('<h', 2), 'b': ('<B', 1)}[t]
    print(' '.join(str(struct.unpack(fmt, d[o+i*sz:o+(i+1)*sz])[0]) for i in range(n)))
