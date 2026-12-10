#!/usr/bin/env python3
"""Fetch the captured waveform from a Rigol DHO800 oscilloscope and save it as CSV.

The CSV has a time column and one voltage column per channel, so it can be
imported into PulseView for protocol decoding.

Requirements:
    pip install pyvisa pyvisa-py

Usage:
    python rigol_capture.py 192.168.1.50                 # network, channel 1
    python rigol_capture.py 192.168.1.50 -c 1 2          # two channels
    python rigol_capture.py "USB0::0x1AB1::...::INSTR"   # USB, needs a VISA driver
    python rigol_capture.py --list                       # show devices VISA can see

Take the capture on the scope first (single trigger), then run the script.
"""

import argparse
import csv
import sys

import pyvisa

# Points per request. Larger blocks are faster, smaller ones are safer.
CHUNK_POINTS = 250_000


def open_scope(address: str):
    # A bare IP address or hostname means network
    if "::" not in address:
        address = f"TCPIP::{address}::INSTR"

    try:
        rm = pyvisa.ResourceManager()
    except Exception:
        # No system VISA library installed, fall back to the pure Python backend
        rm = pyvisa.ResourceManager("@py")

    scope = rm.open_resource(address)
    scope.timeout = 20_000
    scope.chunk_size = 1024 * 1024
    return scope


def read_channel(scope, channel: int, screen_only: bool):
    scope.write(f":WAV:SOUR CHAN{channel}")
    scope.write(f":WAV:MODE {'NORM' if screen_only else 'RAW'}")
    scope.write(":WAV:FORM WORD")

    # format, type, points, count, xincrement, xorigin, xreference,
    # yincrement, yorigin, yreference
    preamble = [float(v) for v in scope.query(":WAV:PRE?").strip().split(",")]
    points = int(preamble[2])
    x_increment, x_origin = preamble[4], preamble[5]
    y_increment, y_origin, y_reference = preamble[7], preamble[8], preamble[9]

    raw = []
    start = 1
    while start <= points:
        stop = min(start + CHUNK_POINTS - 1, points)
        scope.write(f":WAV:STAR {start}")
        scope.write(f":WAV:STOP {stop}")
        raw.extend(scope.query_binary_values(":WAV:DATA?", datatype="H", is_big_endian=False))
        print(f"\r  CH{channel}: {stop}/{points} points", end="", file=sys.stderr)
        start = stop + 1
    print(file=sys.stderr)

    volts = [(value - y_origin - y_reference) * y_increment for value in raw]
    return volts, x_increment, x_origin


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("address", nargs="?", help="IP address, hostname or full VISA address")
    parser.add_argument("-c", "--channels", nargs="+", type=int, default=[1], help="channels to read (default: 1)")
    parser.add_argument("-o", "--output", default="capture.csv", help="output file (default: capture.csv)")
    parser.add_argument("--screen", action="store_true", help="only read the points shown on screen instead of the whole memory")
    parser.add_argument("--list", action="store_true", help="list the devices VISA can see and exit")
    args = parser.parse_args()

    if args.list:
        for backend in ("", "@py"):
            try:
                print(backend or "default", pyvisa.ResourceManager(backend).list_resources())
            except Exception as error:
                print(backend or "default", "not available:", error)
        return

    if not args.address:
        parser.error("address is required")

    scope = open_scope(args.address)
    print("Connected to", scope.query("*IDN?").strip(), file=sys.stderr)

    # The whole memory can only be read while the acquisition is stopped
    scope.write(":STOP")

    columns = []
    x_increment = x_origin = 0.0
    for channel in args.channels:
        volts, x_increment, x_origin = read_channel(scope, channel, args.screen)
        columns.append(volts)

    scope.close()

    length = min(len(column) for column in columns)
    with open(args.output, "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["time"] + [f"CH{channel}" for channel in args.channels])
        for i in range(length):
            writer.writerow([f"{x_origin + i * x_increment:.9g}"] + [f"{column[i]:.5g}" for column in columns])

    print(f"Saved {length} samples to {args.output}", file=sys.stderr)
    print(f"Sample rate: {1 / x_increment:.0f} Hz (enter this when importing into PulseView)", file=sys.stderr)


if __name__ == "__main__":
    main()
