import serial
import time
import csv
from datetime import datetime

# =====================================
# STEP 1: UART CONFIGURATION
# =====================================

COM_PORT = "COM5"       # Change to your COM port
BAUD_RATE = 115200

ser = None

# =====================================
# STEP 2: TEST CASE DEFINITIONS
# =====================================

test_cases = [

    ("TC01", "PING", "PONG"),

    ("TC02", "STATUS", "DEVICE_OK"),

    ("TC03", "VERSION", "FW_VERSION=1.0"),

    ("TC04", "LED_ON", "LED_ON_OK"),

    ("TC05", "LED_OFF", "LED_OFF_OK"),

    ("TC06", "ECHO:HELLO", "ECHO:HELLO"),

    ("TC07", "HELP", "COMMAND_LIST: PING STATUS VERSION LED_ON LED_OFF ECHO HELP"),

    ("TC08", "ABC", "ERROR:UNKNOWN_COMMAND"),

    ("TC09", "ping", "PONG"),

    ("TC10", "status", "DEVICE_OK"),

    ("TC11", "ECHO:PSV_TEST", "ECHO:PSV_TEST"),

    ("TC12", "PING", "PONG"),

    ("TC13", "STATUS", "DEVICE_OK"),

    ("TC14", "A" * 100, "ERROR:COMMAND_TOO_LONG"),

    ("TC15", "", "")
]

# =====================================
# STEP 3: LOG FILES
# =====================================

log_file = open(
    "uart_test_log.txt",
    "w",
    encoding="utf-8"
)

results = []

# =====================================
# STEP 4: TEST EXECUTION
# =====================================

def run_test(test_id, command, expected):

    ser.reset_input_buffer()

    if command:
        ser.write((command + "\n").encode())

    time.sleep(0.1)

    if command == "":
        response = ser.readline().decode(
            errors="replace"
        ).strip()

    else:
        response = ser.readline().decode(
            errors="replace"
        ).strip()

    if response == expected:
        status = "PASS"
    else:
        status = "FAIL"

    timestamp = datetime.now().strftime(
        "%Y-%m-%d %H:%M:%S"
    )

    print("--------------------------------")
    print("Test ID :", test_id)
    print("Command :", command)
    print("Expected:", expected)
    print("Actual  :", response)
    print("Result  :", status)

    log_file.write(
        f"{timestamp},{test_id},"
        f"{command},{response},{status}\n"
    )

    results.append([
        timestamp,
        test_id,
        command,
        expected,
        response,
        status
    ])

# =====================================
# STEP 5: MAIN EXECUTION
# =====================================

try:

    ser = serial.Serial(
        port=COM_PORT,
        baudrate=BAUD_RATE,
        bytesize=serial.EIGHTBITS,
        parity=serial.PARITY_NONE,
        stopbits=serial.STOPBITS_ONE,
        timeout=2
    )

    print("\nUART CONNECTION SUCCESSFUL")

    time.sleep(0.2)

    # Run all test cases
    for test in test_cases:

        run_test(
            test[0],
            test[1],
            test[2]
        )

    # =================================
    # STEP 6: GENERATE CSV REPORT
    # =================================

    with open(
        "uart_results.csv",
        "w",
        newline="",
        encoding="utf-8"
    ) as file:

        writer = csv.writer(file)

        writer.writerow([
            "Timestamp",
            "Test ID",
            "Command",
            "Expected Response",
            "Actual Response",
            "Result"
        ])

        writer.writerows(results)

    # =================================
    # STEP 7: SUMMARY
    # =================================

    passed = sum(
        1 for item in results
        if item[5] == "PASS"
    )

    failed = len(results) - passed

    print("\n========== FINAL REPORT ==========")

    print("Total Tests :", len(results))
    print("Passed      :", passed)
    print("Failed      :", failed)

    if failed == 0:
        print("OVERALL RESULT: PASS")
    else:
        print("OVERALL RESULT: FAIL")

finally:

    if ser is not None and ser.is_open:
        ser.close()

    log_file.close()
