import time
from xmlrpc.server import SimpleXMLRPCServer


def add(a, b):
    """Return the sum of two numbers."""
    return a + b


def multiply(a, b):
    """Return the product of two numbers."""
    return a * b


def reverse_text(s):
    """Return the string s written backwards."""
    return s[::-1]


def is_prime(n):
    """Return True if n is a prime number."""
    if n < 2:
        return False

    for divisor in range(2, int(n**0.5) + 1):
        if n % divisor == 0:
            return False

    return True


def factorial(n):
    """Return n! for a non-negative integer n."""
    result = 1

    for value in range(2, n + 1):
        result *= value

    return result


def greet(name):
    """Return a greeting that proves the text came from the server."""
    return f"Hello, {name}! You are calling from the server."


counter = {"value": 0}


def give_me_a_set():
    """Try to return a type XML-RPC cannot carry."""
    return {1, 2, 3}


def slow_add(a, b):
    """Like add, but takes 4 seconds to demonstrate a timeout."""
    time.sleep(4)
    return a + b


def increment():
    """Increase a counter stored on the server."""
    counter["value"] += 1
    return counter["value"]


server = SimpleXMLRPCServer(("127.0.0.1", 8000), logRequests=True)
server.register_introspection_functions()

server.register_function(add)
server.register_function(multiply)
server.register_function(reverse_text)
server.register_function(is_prime)
server.register_function(factorial)
server.register_function(greet)
server.register_function(give_me_a_set)
server.register_function(slow_add)
server.register_function(increment)

print("RPC server listening on 127.0.0.1:8000 ... press Ctrl+C to stop")
server.serve_forever()
