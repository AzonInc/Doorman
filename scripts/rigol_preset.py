#!/usr/bin/env python3
"""Apply a measurement preset to a Rigol DHO800 oscilloscope over the network.

Talks SCPI directly on TCP port 5555, so no driver or extra package is needed.

Usage:
    python rigol_preset.py 10.10.0.63                # default preset: tc-bus
    python rigol_preset.py 10.10.0.63 tc-bus --single
    python rigol_preset.py --list
"""

import argparse
import socket
import sys
import time

PORT = 5555

# Each preset is the list of SCPI commands that is sent in order.
PRESETS = {
    # One TC:BUS telegram (idle ~24V, low ~8V, about 130ms long) on channel 1.
    # The trigger sits 1.5 divisions from the left edge, the telegram follows to the right.
    "tc-bus": [
        ":TIM:ROLL 0",
        ":TIM:MAIN:SCAL 0.02",
        ":TIM:MAIN:OFFS 0.07",
        ":CHAN1:DISP 1",
        ":CHAN1:COUP DC",
        ":CHAN1:SCAL 5",
        ":CHAN1:OFFS -15",
        ":TRIG:MODE EDGE",
        ":TRIG:EDGE:SOUR CHAN1",
        ":TRIG:EDGE:SLOP NEG",
        ":TRIG:EDGE:LEV 16",
        ":TRIG:SWE NORM",
        ":ACQ:MDEP 1M",
    ],
}


class Scope:
    def __init__(self, host: str):
        self.socket = socket.create_connection((host, PORT), timeout=5)

    def write(self, command: str):
        self.socket.sendall((command + "\n").encode())
        # The scope needs a moment before it accepts the next setting
        time.sleep(0.2)

    def query(self, command: str) -> str:
        self.socket.sendall((command + "\n").encode())
        response = b""
        while not response.endswith(b"\n"):
            response += self.socket.recv(4096)
        return response.decode().strip()

    def close(self):
        self.socket.close()


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("host", nargs="?", help="IP address or hostname of the oscilloscope")
    parser.add_argument("preset", nargs="?", default="tc-bus", choices=sorted(PRESETS), help="preset to apply (default: tc-bus)")
    parser.add_argument("--single", action="store_true", help="arm a single capture instead of running continuously")
    parser.add_argument("--list", action="store_true", help="list the presets and exit")
    args = parser.parse_args()

    if args.list:
        for name in sorted(PRESETS):
            print(name)
        return

    if not args.host:
        parser.error("host is required")

    scope = Scope(args.host)
    print("Connected to", scope.query("*IDN?"))

    failed = False
    for command in PRESETS[args.preset]:
        scope.write(command)
        error = scope.query(":SYST:ERR?")
        if not error.startswith("0,"):
            print(f"{command} failed: {error}", file=sys.stderr)
            failed = True

    scope.write(":SING" if args.single else ":RUN")

    print(f"Preset {args.preset} applied, sample rate {float(scope.query(':ACQ:SRAT?')):.0f} Sa/s, trigger {scope.query(':TRIG:STAT?')}")
    scope.close()

    if failed:
        sys.exit(1)


if __name__ == "__main__":
    main()
