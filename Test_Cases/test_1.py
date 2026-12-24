import serial
import time

ser = serial.Serial("COM4", 9600, timeout=2)
time.sleep(2)

commands = [
    ("PING", "PONG"),
    ("STATUS", "DEVICE_OK"),
    ("VERSION", "FW_VERSION=1.0"),
    ("LED_ON", "LED_ON_OK"),
    ("LED_OFF", "LED_OFF_OK"),
    ("ECHO:HELLO", "ECHO:HELLO"),
    ("HELP", "COMMAND_LIST"),
    ("ABC", "ERROR:UNKNOWN_COMMAND")
]

for command, expected in commands:

    ser.reset_input_buffer()

    ser.write((command + "\r\n").encode())

    response = ser.readline().decode().strip()

    if expected in response:
        print(command, "PASS", response)
    else:
        print(command, "FAIL", response)

ser.close()
