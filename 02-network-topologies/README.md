# Network topologies and Packet Tracer

## Purpose

These practicals reproduce only the Cisco Packet Tracer work visible in Assessment 1: mesh, star, ring, and bus layouts plus a small end-to-end network with IP, DNS, web, and wireless-router configuration.

## Topology exercises

| Topology | End devices | Intermediate devices | Verification |
| --- | --- | --- | --- |
| Mesh | PCs | Switches | Confirm redundant switch paths and test configured endpoints |
| Star | PCs | One central switch | Confirm each PC connects to the central switch |
| Ring | PCs | Switches | Confirm the switches form a closed loop |
| Bus | PCs | Hubs | Confirm the hubs and PCs form the demonstrated shared layout |

Packet Tracer may warn about loops in the mesh or ring. These files demonstrate physical/logical layouts; they are not routing-protocol experiments.

## Simple network procedure

1. Place a PC, laptop, wireless router, cable modem, cloud, and server as shown by the assessment topology.
2. Connect the wired devices with suitable Packet Tracer links and associate the laptop with the wireless router.
3. Configure sanitized WAN and LAN values on the wireless router. Do not copy private addresses or credentials from a real device.
4. Assign endpoint IP settings and verify direct Layer-3 reachability with `ping`.
5. Enable DNS on the server and add the required hostname-to-address record.
6. Verify hostname resolution with a domain ping.
7. Open the PC web browser and verify application-layer access to the configured server.
8. Observe the topology in Simulation mode when packet-flow confirmation is needed.

## Expected behavior

- A successful IP ping demonstrates Layer-3 reachability.
- A successful hostname ping additionally demonstrates name resolution.
- A loaded page in the Packet Tracer browser demonstrates application-layer connectivity.
- Wireless clients require matching radio/security settings and valid LAN addressing.

## Missing artifacts and limitations

The assessments include screenshots but no original `.pkt` files. The screenshots are intentionally excluded because they contain academic and device details. No Packet Tracer result is claimed as re-executed in this repository.
