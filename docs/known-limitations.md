# Known limitations and proposed fixes

The recovered programs are educational simulations. Extraction damage such as indentation, wrapped statements, and broken string literals was repaired. The behavioral issues below were intentionally not changed because functional fixes require approval.

## Proposed functional fixes

1. **Hamming-code bounds and validation:** the original one-based arrays have 64 elements while index 64 can be addressed, and unbounded `%s` reads can overflow. Validate binary input, limit data length, and size arrays for one-based indexing.
2. **Hamming-code error model:** the syndrome can miscorrect some multiple-bit errors because there is no overall parity bit. State explicitly that only single-bit correction is guaranteed, or add SECDED only with approval.
3. **Subnet remaining-address total:** `subnet-allocation.c` reports `totalAddresses - totalAllocated` but does not subtract alignment gaps. The assessment sample therefore reports 11,776 remaining addresses instead of 11,264.
4. **Subnet input bounds:** validate IPv4 octets, prefix range, positive block requests, and `1..20` groups before writing the fixed group array. Detect integer overflow and base-network misalignment.
5. **Class/mask validation:** the class program checks only the first octet, and the mask program accepts non-contiguous or out-of-range masks. Check all four octets and every `scanf` result.
6. **Stop-and-Wait duplicate reporting:** after an ACK loss, the simulation prints duplicate reception before the user chooses whether the retransmitted frame itself is lost. Move duplicate handling into delivered-frame branches.
7. **Polynomial parser bounds:** reject malformed terms and exponents outside the 256-entry power table instead of silently ignoring text or indexing outside the array.
8. **RPC validation:** reject negative factorial inputs and unsupported argument types with explicit XML-RPC faults. Avoid process-wide `socket.setdefaulttimeout` in a reusable client.
9. **CRC report mismatch:** the assessment's displayed CRC-8 sample says the remainder for data `100100` and generator `100000111` is `11101100`; the recovered modulo-2 implementation actually produces `11111100`. Correct the report sample or confirm the intended generator before changing the algorithm.

## Model limitations

- ARQ programs do not implement real timers, sequence-number wraparound, transmission concurrency, packet formats, or sockets.
- CRC and checksum demonstrations use fixed-size in-memory strings/arrays.
- XML-RPC is bound to localhost and has no encryption or authentication.
- PowerShell network results depend on the current network and may expose local infrastructure; generated outputs remain excluded.
- Packet Tracer and Wireshark procedures cannot be fully replayed without the missing `.pkt` and capture files.
