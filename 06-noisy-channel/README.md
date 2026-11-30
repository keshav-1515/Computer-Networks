# Noisy-channel ARQ simulations

## Programs

| Protocol | Source | Simulated events |
| --- | --- | --- |
| Stop-and-Wait ARQ | [`stop-and-wait-arq.c`](stop-and-wait-arq.c) | Success, frame loss, ACK loss, timeout, duplicate detection, retransmission |
| Go-Back-N ARQ | [`go-back-n-arq.c`](go-back-n-arq.c) | Sliding sender window, base-frame loss/ACK loss, rollback, window retransmission |
| Selective Repeat ARQ | [`selective-repeat-arq.c`](selective-repeat-arq.c) | Per-frame acknowledgement, out-of-order buffering, individual retransmission, window advancement |

The implementation labeled Stop-and-Wait in one earlier assessment version actually used a Go-Back-N window. It is not duplicated here; the complete assessment version's classifications are used.

## Build

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic stop-and-wait-arq.c -o build/stop-and-wait-arq
gcc -std=c11 -Wall -Wextra -Wpedantic go-back-n-arq.c -o build/go-back-n-arq
gcc -std=c11 -Wall -Wextra -Wpedantic selective-repeat-arq.c -o build/selective-repeat-arq
```

## Input model

Enter a positive frame count and, for window protocols, a positive window size. Each prompt uses:

```text
1 - successful frame and ACK delivery
2 - frame loss
3 - ACK loss
```

A representative Stop-and-Wait test for two frames is `3, 2, 1, 1`: lose an ACK, lose the retransmitted frame, then complete both frames. A representative window-protocol test should mix all three statuses before acknowledging every outstanding frame.

## Complexity and limitations

Without losses, each simulation processes `O(f)` frame decisions. User-selected losses can make the run unbounded until successful choices are entered. The programs model state transitions with console messages; they do not use real timers, sequence-number wraparound, threads, sockets, or packets.
