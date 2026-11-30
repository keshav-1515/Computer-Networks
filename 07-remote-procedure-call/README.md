# Python XML-RPC

## Programs

| Source | Purpose |
| --- | --- |
| [`server.py`](server.py) | Registers arithmetic, text, prime, factorial, greeting, intentional-error, delay, and stateful counter procedures on localhost |
| [`client-errors.py`](client-errors.py) | Exercises an unknown procedure, wrong argument type, unsupported return type, connection error, timeout, and server-side state |
| [`timings.py`](timings.py) | Compares 100 local additions with 100 localhost RPC additions |

## Run

Use Python 3.9 or later. In one terminal:

```sh
python server.py
```

In another terminal:

```sh
python client-errors.py
python timings.py
```

The server binds only to `127.0.0.1:8000`. The error client intentionally produces faults and waits for a two-second timeout while the server's `slow_add` sleeps for four seconds.

## Expected behavior

- The unknown method and invalid addition produce XML-RPC faults.
- Returning a Python `set` produces a serialization fault.
- Port 8001 produces a client connection error when no service is listening.
- `slow_add` produces a client timeout.
- Three `increment` calls demonstrate persistent server-side state.
- Local timing is normally much lower than loopback RPC timing; exact values are environment-dependent.

## Limitations

The server is single-threaded, unencrypted, unauthenticated, and intended only for localhost laboratory use. The timing script is a small demonstration rather than a statistically controlled benchmark.
