# Test Plan

Directed tests:
- small block (1k words), medium (64k words), large (1M words) - validate correctness & throughput.

Random tests:
- multiple bursts with random payloads.

Stress tests:
- loop N operations measuring throughput & stability.

Error injection:
- invalid length, truncated transfer, FIFO overflow simulation (inject by server returning errors).
