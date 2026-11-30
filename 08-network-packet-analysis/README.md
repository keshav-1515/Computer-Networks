# Network packet analysis

## Scripts

| Experiment | Source | Commands |
| --- | --- | --- |
| DNS and cache comparison | [`dns-analysis.ps1`](dns-analysis.ps1) | `nslookup` and repeated hostname pings |
| ICMP Echo | [`ping-analysis.ps1`](ping-analysis.ps1) | Pings `example.com` and `8.8.8.8` |
| Route discovery | [`traceroute-analysis.ps1`](traceroute-analysis.ps1) | `tracert -d 8.8.8.8` |

## Requirements

- Windows PowerShell 5.1 or PowerShell 7 on Windows
- `nslookup.exe`, `ping.exe`, and `tracert.exe`
- Wireshark for packet observation
- Authorization to generate traffic on the active network

## Procedure

1. Start a Wireshark capture on the active interface.
2. Run the relevant script from PowerShell.
3. Use `dns` to inspect lookup traffic and compare the first and second hostname pings. Record what is actually captured; caching behavior depends on the resolver and operating system.
4. Use `icmp` to inspect Echo Request and Echo Reply type, identifier, sequence number, source, and destination.
5. Run the traceroute script and correlate hop behavior with ICMP observations where visible.
6. Stop the capture before documenting results.

The scripts write machine-specific output under `outputs/`. That directory and raw captures are ignored by Git and must not be published without privacy review.

## Expected behavior and limitations

DNS, ICMP, and traceroute results depend on connectivity, cache state, firewalls, VPNs, and upstream filtering. Timeouts are observations, not proof of host failure. No `.pcap` or `.pcapng` file was supplied, so this repository does not fabricate packet-level results.
