# Linux networking commands

## Purpose

This practical uses the Linux commands shown in Assessment 1 to inspect a host's identity, routing, sockets, neighbor cache, network-manager state, interface configuration, and DNS resolution. Run the commands only on a system you are authorized to inspect.

## Commands

| Command | Assessment-supported observation |
| --- | --- |
| `hostname` | Current system hostname |
| `hostnamectl` | Static hostname and operating-system information |
| `ip route` | Kernel routing table and default route |
| `ss -tuln` | Listening TCP and UDP sockets, without resolving names |
| `ip neigh` | IP-to-link-layer neighbor-cache entries |
| `nmcli device status` | NetworkManager device state |
| `ifconfig` | Interface addressing and counters on systems with `net-tools` |
| `nslookup example.com` | DNS lookup through the configured resolver |
| `dig example.com` | Detailed DNS query and response fields |
| `nmcli device show` | Detailed NetworkManager properties for each device |

## Procedure

1. Open a terminal on Linux or WSL.
2. Run each command separately.
3. Identify the default route, listening sockets, neighbor states, and resolver response.
4. Do not publish real hostnames, MAC addresses, local addresses, DNS search domains, or machine identifiers. Replace them with documentation ranges such as `192.0.2.0/24` when writing a report.

## Expected behavior

The exact output depends on the operating system, active interfaces, permissions, and installed tools. `ifconfig`, `dig`, and `nmcli` may be unavailable on minimal installations. A missing command is an environment limitation, not a networking result.

## Sample sanitized observation

```text
default via 192.0.2.1 dev eth0
192.0.2.0/24 dev eth0 proto kernel scope link src 192.0.2.10
```

This is a documentation-only example; it is not copied from the private assessment screenshots.
