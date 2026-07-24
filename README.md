# Search Autocomplete & Ranking Service

A C++ autocomplete index that returns ranked product-search suggestions using
a prefix tree, frequency scoring and an LRU query cache.

## Features

- Case-insensitive prefix lookup
- Whitespace normalisation
- Frequency-based ranking
- Deterministic tie-breaking
- Bounded candidates stored at trie nodes
- Runtime frequency updates
- LRU caching
- Thread-safe reads and writes
- Interactive command-line service
- CSV product loading
- Latency and approximate-memory benchmark
- Tests for invalid queries, ties, cache invalidation and ranking
- CMake and GitHub Actions CI

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Run

```bash
./build/search_service data/products.csv
./build/search_service data/products.csv "apple" 5
```

## Benchmark

```bash
./build/search_benchmark 100000 20000
```

See [`docs/design.md`](docs/design.md) for the trie, ranking, cache and concurrency trade-offs.
