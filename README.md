# Computer Networking Labs

A clean reconstruction of Computer Networks laboratory assessments covering Linux inspection commands, Packet Tracer topologies, error control, IPv4 addressing, data-link protocol simulations, XML-RPC, and packet-analysis exercises.

Only material verified in the supplied assessments is included. The original PDFs, screenshots, personal identifiers, generated outputs, binaries, and raw captures are excluded.

## Learning objectives

- Inspect host, route, socket, neighbor, interface, and DNS state.
- Build and verify the assessment's Packet Tracer topologies and simple network.
- Implement Hamming code, Internet checksum, and CRC sender/receiver behavior.
- Calculate classful IPv4 information and allocate variable-sized subnet blocks.
- Compare noiseless protocols with Stop-and-Wait, Go-Back-N, and Selective Repeat ARQ simulations.
- Observe XML-RPC faults, timeouts, server state, and local-versus-remote timing.
- Generate DNS, ICMP, and traceroute traffic for Wireshark observation.

## Technologies

C11, GCC, Python 3, XML-RPC, PowerShell, Linux/WSL, Cisco Packet Tracer, and Wireshark.

## Implementations

| Area | Assessment-supported content | Source and guide |
| --- | --- | --- |
| Linux networking | `hostname`, `hostnamectl`, `ip route`, `ss`, `ip neigh`, `nmcli`, `ifconfig`, `nslookup`, `dig` | [Guide](01-linux-networking/README.md) |
| Network topologies | Mesh, star, ring, bus, simple IP/DNS/web network, wireless WAN/LAN | [Guide](02-network-topologies/README.md) |
| Hamming code | Encoding, parity, syndrome, single-bit correction, data extraction | [`hamming-code.c`](03-error-detection-and-correction/hamming-code.c) |
| Internet checksum | Binary/hex input, sender checksum, receiver verification | [`internet-checksum.c`](03-error-detection-and-correction/internet-checksum.c) |
| CRC | Binary/polynomial input; CRC-8, CRC-10, CRC-16, CRC-32 | [`crc.c`](03-error-detection-and-correction/crc.c) |
| IPv4 class | Classful address classification | [`classify-ipv4.c`](04-ip-addressing-and-subnetting/classify-ipv4.c) |
| IPv4 mask operations | Network ID, host ID, first and last address | [`network-and-host-id.c`](04-ip-addressing-and-subnetting/network-and-host-id.c) |
| Subnet allocation | Variable blocks, masks, first/last subnet, allocation summary | [`subnet-allocation.c`](04-ip-addressing-and-subnetting/subnet-allocation.c) |
| Noiseless channel | Simplest and Stop-and-Wait protocols | [`simplest-protocol.c`](05-noiseless-channel/simplest-protocol.c), [`stop-and-wait.c`](05-noiseless-channel/stop-and-wait.c) |
| Noisy channel | Stop-and-Wait ARQ, Go-Back-N ARQ, Selective Repeat ARQ | [`stop-and-wait-arq.c`](06-noisy-channel/stop-and-wait-arq.c), [`go-back-n-arq.c`](06-noisy-channel/go-back-n-arq.c), [`selective-repeat-arq.c`](06-noisy-channel/selective-repeat-arq.c) |
| Remote procedure call | Server registration, intentional errors, timeout, state, timing | [`server.py`](07-remote-procedure-call/server.py), [`client-errors.py`](07-remote-procedure-call/client-errors.py), [`timings.py`](07-remote-procedure-call/timings.py) |
| Packet analysis | DNS/cache, ping/ICMP, traceroute, Wireshark procedure | [`dns-analysis.ps1`](08-network-packet-analysis/dns-analysis.ps1), [`ping-analysis.ps1`](08-network-packet-analysis/ping-analysis.ps1), [`traceroute-analysis.ps1`](08-network-packet-analysis/traceroute-analysis.ps1) |

Each numbered folder contains purpose, concept, usage, representative input/output, expected behavior, and limitations. The repository contains 11 C programs, 3 Python programs, 3 PowerShell scripts, and documentation for 23 distinct assessment-supported practicals.

## Build and run

Compile an individual C program from its folder:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic program.c -o program
./program
```

On Windows, use an `.exe` output name. Python RPC requires the server in one terminal before running either client:

```sh
python 07-remote-procedure-call/server.py
python 07-remote-procedure-call/client-errors.py
python 07-remote-procedure-call/timings.py
```

Run the packet-analysis scripts from an authorized Windows environment:

```powershell
pwsh -File 08-network-packet-analysis/dns-analysis.ps1
pwsh -File 08-network-packet-analysis/ping-analysis.ps1
pwsh -File 08-network-packet-analysis/traceroute-analysis.ps1
```

Generated `outputs/` directories are private working data and are ignored by Git.

## Practical experiments

- [Linux networking commands](01-linux-networking/README.md)
- [Packet Tracer topologies and simple network](02-network-topologies/README.md)
- [Error detection and correction](03-error-detection-and-correction/README.md)
- [IP addressing and subnetting](04-ip-addressing-and-subnetting/README.md)
- [Noiseless-channel protocols](05-noiseless-channel/README.md)
- [Noisy-channel ARQ simulations](06-noisy-channel/README.md)
- [Python XML-RPC](07-remote-procedure-call/README.md)
- [Network packet analysis](08-network-packet-analysis/README.md)

## Verification

All 11 C sources compile as C11 with the requested warning flags. Representative success, corruption, loss, ACK-loss, retransmission, RPC, subnet-allocation, DNS, ping, and traceroute cases were executed. See the [verification record](docs/testing.md) for actual results and unavailable-tool constraints.

## Known limitations

These programs are laboratory simulations, not production networking software. Functional issues found during recovery were not silently changed; they are listed with proposed fixes in [known limitations](docs/known-limitations.md). Packet Tracer projects and Wireshark captures are missing from the source material, so no screenshots or capture results are fabricated.

## Provenance and privacy

The [source-provenance record](docs/source-provenance.md) explains how duplicate versions were reconciled. Repository metadata is prepared in [repository metadata](docs/repository-metadata.md). Private assessment documents and identifiers remain outside the repository.

## Learning philosophy

Start from scratch: understand each observed behavior, reconstruct only what the evidence supports, test it directly, and prefer accurate fundamentals over a larger but artificial project list.
