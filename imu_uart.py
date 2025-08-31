import serial
import struct
import time

ser = serial.Serial('COM3', 9600)

def build_frame(ax, ay, az):
    header = 0x55
    data_type = 0x50
    data = struct.pack('<hhh', ax, ay, az)
    checksum = (header + data_type + sum(data)) & 0xFF
    return bytes([header, data_type]) + data + bytes([checksum])

while True:
    frame = build_frame(1000, -500, 16384)
    ser.write(frame)
    time.sleep(0.1)
