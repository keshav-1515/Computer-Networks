# Verification results

Tests were run locally on 30 November 2026 using MinGW GCC 6.3.0, Python 3.9.13, PowerShell 7.6.9, Windows, and Ubuntu under WSL 2. Generated binaries, logs, command outputs, and network traces are not retained in the repository.

## C compilation

All 11 standalone C programs compiled successfully with:

```text
gcc -std=c11 -Wall -Wextra -Wpedantic
```

Final result: 11 successful builds, 0 failures, and 0 warning lines.

## C execution

| Area | Cases exercised | Result |
| --- | --- | --- |
| Noiseless channel | Valid transmission and invalid frame count | Passed; invalid input returned status 1 as designed |
| Stop-and-Wait ARQ | ACK loss, retransmission, frame loss, recovery | Passed |
| Go-Back-N ARQ | Frame loss, rollback, ACK loss, duplicate handling, completion | Passed |
| Selective Repeat ARQ | Success, frame loss, ACK loss, buffering, individual retransmission | Passed |
| Hamming code | Data `1011`, single-bit corruption at codeword position 5 | Syndrome located the bit, corrected it, and recovered `1011` |
| Internet checksum | Error-free and changed receiver data | Accepted the matching data and rejected the corrupted data |
| CRC | Binary success/error, polynomial input, and clean/corrupted cases for CRC-8, CRC-10, CRC-16, and CRC-32 | All selected generators accepted generated codewords and detected a flipped final bit |
| IPv4 classification | Class C example and reserved first-octet boundary | Passed according to the extracted class rules |
| Network/host ID | `/24` network, host portion, first address, and last address | Passed |
| Scenario subnet allocation | Four assessment groups with alignment gap | Produced the assessment allocations and confirmed the documented remaining-address arithmetic defect |

The recovered CRC code produces `11111100` for data `100100` with generator `100000111`; the assessment's displayed sample says `11101100`. This source/report mismatch is recorded in [`known-limitations.md`](known-limitations.md).

## Python XML-RPC

- All three Python files passed `py_compile`.
- The server started on `127.0.0.1:8000`.
- The client observed three intended server faults: unknown procedure, wrong argument type, and unsupported return type.
- The client observed two intended client-side errors: wrong port and timeout.
- Three counter calls confirmed server-side state.
- The timing experiment completed 100 local and 100 remote calls. On this run, loopback RPC was approximately 20,824 times slower than the very small local function; this ratio is environment-dependent and is not a benchmark claim.

## PowerShell and live network commands

- All three scripts parsed with zero PowerShell AST errors.
- Both configured DNS names resolved during the authorized local test.
- The two DNS-cache comparison pings each received one reply.
- The ping experiment received two replies from `example.com` and four replies from `8.8.8.8`.
- The traceroute command reached `Trace complete`.
- Machine-specific output files were removed after verification and are ignored by Git.

No Wireshark capture was made because Wireshark is not installed. The successful commands verify script execution, not packet-level observations.

## Linux command availability

Under Ubuntu/WSL 2, `hostname`, `hostnamectl`, `ip route`, `ss -tuln`, and `ip neigh` executed successfully. `nmcli`, `ifconfig`, `nslookup`, and `dig` are not installed in that distribution, so those four commands were documented but not executed.

## Unavailable tools and artifacts

- Cisco Packet Tracer is not installed, and no `.pkt` file was supplied.
- Wireshark is not installed, and no `.pcap` or `.pcapng` file was supplied.
- Visual procedures are documented without fabricated captures, screenshots, or results.
