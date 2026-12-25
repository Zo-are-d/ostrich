
import serial

# Change this to your STM32 serial port
PORT = "/dev/cu.usbmodem1103"
BAUD_RATE = 115200

ser = serial.Serial(PORT, BAUD_RATE, timeout=1)

print("Listening to STM32 UART...")

try:
    while True:
        data = ser.readline()

        if data:
            print(data.decode("utf-8", errors="replace").rstrip())

except KeyboardInterrupt:
    print("\nStopped.")

finally:
    ser.close()
