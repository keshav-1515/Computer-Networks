import socket
from xmlrpc.client import Fault, ServerProxy


proxy = ServerProxy("http://127.0.0.1:8000/")


# Experiment 1: unknown procedure
try:
    print(proxy.divide(1, 2))
except Fault as error:
    print(
        "Exp 1 Fault from server -> code:",
        error.faultCode,
        "| message:",
        error.faultString,
    )


# Experiment 2: wrong argument type
try:
    print(proxy.add("2", 3))
except Fault as error:
    print(
        "Exp 2 Fault from server -> code:",
        error.faultCode,
        "| message:",
        error.faultString,
    )


# Experiment 3: unsupported return type
try:
    print(proxy.give_me_a_set())
except Fault as error:
    print(
        "Exp 3 Fault from server -> code:",
        error.faultCode,
        "| message:",
        error.faultString,
    )


# Experiment 4: wrong port
wrong = ServerProxy("http://127.0.0.1:8001/")

try:
    print(wrong.add(1, 2))
except OSError as error:
    print(
        "Exp 4 Client-side error ->",
        type(error).__name__,
        "|",
        error,
    )


# Experiment 5: server timeout
socket.setdefaulttimeout(2)
slow = ServerProxy("http://127.0.0.1:8000/")

try:
    print(slow.slow_add(1, 2))
except OSError as error:
    print(
        "Exp 5 Client-side error ->",
        type(error).__name__,
        "|",
        error,
    )


# Experiment 6: server-side state
socket.setdefaulttimeout(None)

print("Exp 6 increment() ->", proxy.increment())
print("Exp 6 increment() ->", proxy.increment())
print("Exp 6 increment() ->", proxy.increment())
