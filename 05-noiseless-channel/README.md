# Noiseless-channel protocols

## Experiments

### Simplest protocol

[`simplest-protocol.c`](simplest-protocol.c) sends numbered frames sequentially and assumes the receiver is always ready. There is no flow control, acknowledgement, loss, or retransmission.

### Stop-and-Wait protocol

[`stop-and-wait.c`](stop-and-wait.c) sends one numbered frame and displays the receiver's next-frame acknowledgement before continuing.

## Build and run

```sh
mkdir -p build
gcc -std=c11 -Wall -Wextra -Wpedantic simplest-protocol.c -o build/simplest-protocol
gcc -std=c11 -Wall -Wextra -Wpedantic stop-and-wait.c -o build/stop-and-wait
./build/simplest-protocol
./build/stop-and-wait
```

Representative input is a positive frame count such as `3`. The simplest program prints three sends; Stop-and-Wait prints a send and acknowledgement for each frame.

## Complexity and limitations

Both programs run in `O(f)` time for `f` frames and use `O(1)` storage. They are console demonstrations, not implementations of timers, links, queues, or real frame transmission.
