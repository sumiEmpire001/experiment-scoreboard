# C++11 experiment scoreboard companion

The portable core aggregates bounded variant counts, validates visitor/conversion invariants, computes observed conversion rates and Wilson 95% intervals, and selects the highest observed rate. It is intentionally separate from the Python CSV/JSON CLI.

Build and test with CMake/CTest. Counts use unsigned 64-bit integers with checked aggregation. At most 128 variants and 100,000 input rows are accepted; variant identifiers are 1–64 bytes. The Wilson calculation uses the same fixed z=1.96 approximation as the Python implementation.

Limitations: this core does not parse CSV, perform hypothesis testing, correct for multiple comparisons or repeated peeking, assess randomization, or establish causal significance. The highest observed rate is not necessarily a statistically significant winner. Do not use it alone for rollout or purchasing decisions.
