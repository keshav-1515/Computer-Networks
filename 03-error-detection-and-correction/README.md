# Error detection and correction

## Programs

| Experiment | Source | Concept and approach |
| --- | --- | --- |
| Hamming code | [`hamming-code.c`](hamming-code.c) | Calculates even-parity positions, builds a codeword, derives a receiver syndrome, corrects one indicated bit, and extracts the data positions |
| Internet checksum | [`internet-checksum.c`](internet-checksum.c) | Accepts 4-, 8-, or 16-bit binary/hex words, performs one's-complement addition with end-around carry, and verifies the received checksum |
| CRC | [`crc.c`](crc.c) | Accepts binary or polynomial data, selects CRC-8/10/16/32 generators, performs modulo-2 division, and accepts or discards the received codeword |

## Build and run

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic hamming-code.c -o build/hamming-code
gcc -std=c11 -Wall -Wextra -Wpedantic internet-checksum.c -o build/internet-checksum
gcc -std=c11 -Wall -Wextra -Wpedantic crc.c -o build/crc
```

Run the executable and answer its prompts. On Windows, the output names end in `.exe`.

## Representative inputs

Hamming code:

```text
Data bits: 1011
Generated codeword: 0110011
Received codeword with bit 5 changed: 0110111
```

Internet checksum:

```text
Length: 4
Format: binary
Words: 1001, 1100, 1010
Checksum: 1110
```

CRC-8:

```text
Data word: 100100
Generator: 100000111
Remainder produced by the recovered code: 11111100
Codeword: 10010011111100
```

## Complexity

- Hamming encoding and syndrome calculation each scan the codeword once per parity bit: `O(n log n)` time and `O(n)` storage.
- The checksum processes each fixed-width word once: `O(k)` time and `O(k)` storage for `k` words.
- The string-based CRC division is `O(dg)` in the dividend length `d` and generator length `g`, with `O(d)` temporary storage.

## Limitations

These are educational, interactive simulations. Hamming code implements single-bit correction without a separate overall parity bit. The polynomial parser and fixed arrays assume small, well-formed input. See [`docs/known-limitations.md`](../docs/known-limitations.md) before reusing the code.
