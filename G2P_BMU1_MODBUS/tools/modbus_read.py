import csv
import time
import socket
import struct
import tkinter as tk
from tkinter import messagebox

try:
    import openpyxl  # type: ignore
except Exception:
    openpyxl = None

IP = "169.254.102.100"
PORT = 502
UNIT_ID = 1
START_ADDR = 0x0405
MAX_QTY = 125
MODBUS_REG_STRIDE = 4
VALUE_COLS = 4
END_ID = 0x0529
TOTAL_QTY = (END_ID - START_ADDR + 1) * MODBUS_REG_STRIDE

RACK1_VOL_START = 0x0405
RACK1_VOL_END = 0x0420
RACK2_VOL_START = 0x0421
RACK2_VOL_END = 0x043C
RACK1_TEMP_START = 0x043D
RACK1_TEMP_END = 0x044A
RACK2_TEMP_START = 0x044B
RACK2_TEMP_END = 0x0458
BMU2_VOL_START = 0x0500
BMU2_VOL_END = 0x051B
BMU2_TEMP_START = 0x051C
BMU2_TEMP_END = 0x0529

def word_count_for_id(std_id):
    if (RACK1_VOL_START <= std_id <= RACK1_VOL_END or
        RACK2_VOL_START <= std_id <= RACK2_VOL_END):
        return 4 if (std_id % 2) == 1 else 3
    if BMU2_VOL_START <= std_id <= BMU2_VOL_END:
        return 4 if (std_id % 2) == 0 else 3
    if (RACK1_TEMP_START <= std_id <= RACK1_TEMP_END or
        RACK2_TEMP_START <= std_id <= RACK2_TEMP_END or
        BMU2_TEMP_START <= std_id <= BMU2_TEMP_END):
        return 4
    return 4

def build_req(tx_id, start, qty):
    pdu = struct.pack(">BHH", 0x03, start, qty)
    mbap = struct.pack(">HHHB", tx_id, 0, len(pdu) + 1, UNIT_ID)
    return mbap + pdu

def main():
    tx_id = 1
    regs = []
    with socket.create_connection((IP, PORT), timeout=2) as s:
        start = START_ADDR
        remaining = TOTAL_QTY
        while remaining > 0:
            qty = min(remaining, MAX_QTY)
            req = build_req(tx_id, start, qty)
            s.sendall(req)
            resp = s.recv(512)
            if len(resp) < 9:
                print("Response too short:", resp.hex())
                return
            fc = resp[7]
            if fc & 0x80:
                print(f"Exception: {resp.hex()}")
                return
            byte_count = resp[8]
            data = resp[9:9 + byte_count]
            regs.extend(
                [struct.unpack(">H", data[i:i + 2])[0] for i in range(0, len(data), 2)]
            )
            start += qty
            remaining -= qty
            tx_id = (tx_id + 1) & 0xFFFF
    count = len(regs)
    print("Count:", count)
    print("Regs (first 16):", regs[:16])
    print("Regs (last 16):", regs[-16:])

    # Build rows: ID in column A, word values in columns B~E
    rows = []
    id_count = len(regs) // MODBUS_REG_STRIDE
    for i in range(id_count):
        std_id = START_ADDR + i
        offset = i * MODBUS_REG_STRIDE
        frame = regs[offset:offset + MODBUS_REG_STRIDE]
        word_count = word_count_for_id(std_id)
        values = frame[:word_count]
        if len(values) < VALUE_COLS:
            values = values + [""] * (VALUE_COLS - len(values))
        rows.append([f"0x{std_id:03X}"] + values[:VALUE_COLS])

    # CSV output
    ts = time.strftime("%Y%m%d_%H%M%S")
    csv_path = f"modbus_read_{ts}.csv"
    with open(csv_path, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["ID"] + [f"Value{i}" for i in range(VALUE_COLS)])
        for row in rows:
            writer.writerow(row)

    # XLSX output (optional)
    xlsx_path = None
    if openpyxl is not None:
        wb = openpyxl.Workbook()
        ws = wb.active
        ws.title = "Modbus"
        ws.cell(row=1, column=1, value="ID")
        for c_idx in range(VALUE_COLS):
            ws.cell(row=1, column=2 + c_idx, value=f"Value{c_idx}")
        for r_idx, row in enumerate(rows, start=2):
            ws.cell(row=r_idx, column=1, value=row[0])
            for c_idx, value in enumerate(row[1:], start=2):
                ws.cell(row=r_idx, column=c_idx, value=value)
        xlsx_path = f"modbus_read_{ts}.xlsx"
        wb.save(xlsx_path)

    root = tk.Tk()
    root.withdraw()
    messagebox.showinfo(
        "Modbus Read Result",
        f"Count: {count}\n"
        f"CSV: {csv_path}\nXLSX: {xlsx_path or 'not available'}"
    )
    root.destroy()

if __name__ == "__main__":
    main()
