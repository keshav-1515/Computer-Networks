import time
from xmlrpc.client import ServerProxy


def add(a, b):
    """A local copy of the add function."""
    return a + b


proxy = ServerProxy("http://127.0.0.1:8000/")
N = 100

t0 = time.perf_counter()
for _ in range(N):
    add(1, 2)
local_ms = (time.perf_counter() - t0) * 1000

t0 = time.perf_counter()
for _ in range(N):
    proxy.add(1, 2)
remote_ms = (time.perf_counter() - t0) * 1000

print(
    f"{N} local calls : "
    f"{local_ms:8.3f} ms "
    f"({local_ms / N * 1000:.2f} us each)"
)
print(
    f"{N} remote calls: "
    f"{remote_ms:8.3f} ms "
    f"({remote_ms / N:.3f} ms each)"
)
print(f"remote is about {remote_ms / local_ms:,.0f} times slower")
