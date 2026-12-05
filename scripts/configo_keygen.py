#!/usr/bin/env python3
"""Configo key generator.

Computes the key that the TCS Configo Software expects for a given device
serial number. Ported from the Configo Software's own check.

    key[i] = "ahrensburg"[ digit i of (serial * 4194988117) ]   for i in 0..9

Usage:
    python configo_keygen.py 0x12345
    python configo_keygen.py 74565
    python configo_keygen.py            # prompts for the serial number
"""

import sys

ALPHABET = "ahrensburg"  # index 0..9
FACTOR = 4194988117


def generate_key(serial: int) -> str:
    """Return the 10 character key for a serial number (0x00000 - 0xFFFFF)."""
    if not 0 <= serial <= 0xFFFFF:
        raise ValueError("Serial number must be between 0x00000 and 0xFFFFF")

    digits = str(serial * FACTOR)
    if len(digits) < 10:
        # The original implementation reads 10 digits and would throw otherwise
        raise ValueError("Serial number is too small to derive a key")

    return "".join(ALPHABET[int(d)] for d in digits[:10])


def parse_serial(text: str) -> int:
    text = text.strip()
    # Accepts decimal (74565) and hex (0x12345 or 12345h style not supported)
    return int(text, 16) if text.lower().startswith("0x") else int(text)


def main(argv: list[str]) -> int:
    arg = argv[1] if len(argv) > 1 else input("Serial number (e.g. 0x12345): ")

    try:
        serial = parse_serial(arg)
        key = generate_key(serial)
    except ValueError as err:
        print(f"Error: {err}", file=sys.stderr)
        return 1

    print(f"Serial number: {serial} (0x{serial:05X})")
    print(f"Key:           {key}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
