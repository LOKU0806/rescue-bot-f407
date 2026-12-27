#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""monitor.py -- 串口调试终端（命令 + 遥测记录）

用法:
    python tools/monitor.py COM5
    python tools/monitor.py COM5 --log ..\\logs\\1208-test1.csv
    python tools/monitor.py COM5 --baud 115200 --echo

功能:
    - 键盘输入一行即发送（自动补 \\r\\n）
    - 收到的行按原样打印；T, 开头的遥测行同时写入 CSV
    - Ctrl+C 退出
"""
import argparse
import csv
import datetime
import os
import sys
import threading
import time

try:
    import serial
except ImportError:
    print("需要 pyserial: python -m pip install pyserial")
    sys.exit(1)


def reader(ser, log_path, stop_flag):
    csv_file = None
    csv_writer = None
    header_written = False
    if log_path:
        os.makedirs(os.path.dirname(os.path.abspath(log_path)), exist_ok=True)
        csv_file = open(log_path, "w", newline="", encoding="utf-8")
        csv_writer = csv.writer(csv_file)

    while not stop_flag.is_set():
        try:
            raw = ser.readline()
        except serial.SerialException:
            print("\n[串口断开]")
            break
        if not raw:
            continue
        line = raw.decode("utf-8", errors="replace").rstrip("\r\n")
        print(line)

        if csv_writer is not None and line.startswith("T,"):
            if not header_written:
                csv_writer.writerow([
                    "ms", "state", "x", "y", "yaw",
                    "vl", "vr", "el", "er", "adc", "flags",
                ])
                header_written = True
            parts = line.split(",")
            if len(parts) >= 12:
                csv_writer.writerow(parts[1:12])
                csv_file.flush()

    if csv_file:
        csv_file.close()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("port")
    ap.add_argument("--baud", type=int, default=115200)
    ap.add_argument("--log", default=None, help="遥测 CSV 保存路径")
    args = ap.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=0.2)
    time.sleep(0.3)
    ser.reset_input_buffer()

    print(f"[已连接 {args.port} @ {args.baud}]  Ctrl+C 退出")
    if args.log:
        print(f"[遥测记录到 {args.log}]")

    stop_flag = threading.Event()
    t = threading.Thread(target=reader, args=(ser, args.log, stop_flag), daemon=True)
    t.start()

    try:
        while True:
            try:
                line = input()
            except EOFError:
                break
            if line.lower() in ("quit", "exit"):
                break
            ser.write((line + "\r\n").encode("utf-8"))
    except KeyboardInterrupt:
        pass
    finally:
        stop_flag.set()
        time.sleep(0.3)
        ser.close()
        print("\n[已断开]")


if __name__ == "__main__":
    main()
