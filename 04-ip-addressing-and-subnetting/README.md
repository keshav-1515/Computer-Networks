# IP addressing and subnetting

## Programs

| Experiment | Source | Approach |
| --- | --- | --- |
| Classful IPv4 classification | [`classify-ipv4.c`](classify-ipv4.c) | Uses the first octet to report Class A through E |
| Network and host identifiers | [`network-and-host-id.c`](network-and-host-id.c) | Applies the subnet mask and inverse mask with bitwise operations, then reports the network and broadcast boundaries |
| Scenario-based allocation | [`subnet-allocation.c`](subnet-allocation.c) | Rounds each requested block to a power of two, aligns the current address, and reports the first and last subnet per group |

## Build

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic classify-ipv4.c -o build/classify-ipv4
gcc -std=c11 -Wall -Wextra -Wpedantic network-and-host-id.c -o build/network-and-host-id
gcc -std=c11 -Wall -Wextra -Wpedantic subnet-allocation.c -o build/subnet-allocation
```

## Representative use

```text
Enter IP address: 192.0.2.25
Class C
```

```text
Enter IP address: 192.0.2.25
Enter subnet mask: 255.255.255.0
Network ID  = 192.0.2.0
Host ID     = 0.0.0.25
First Address = 192.0.2.0
Last Address  = 192.0.2.255
```

The allocation program expects a base network, prefix length, and up to the assessment's intended group inputs. The supplied scenario uses variable block sizes of 512, 256, 128, and 1024 addresses.

## Complexity

Classification and mask operations are constant time. Allocation is `O(g)` for `g` groups because the program reports only each group's first and last subnet rather than enumerating every subnet.

## Limitations

The programs do not fully validate IPv4 text, mask contiguity, prefix bounds, or group-array bounds. The extracted allocation program also overstates remaining addresses when alignment gaps exist. The behavior is preserved and the proposed correction is listed in [`docs/known-limitations.md`](../docs/known-limitations.md).
