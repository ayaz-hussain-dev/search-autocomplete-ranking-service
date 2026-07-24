# Data structure and scalability trade-offs

Each trie node stores a bounded list of the highest-ranked product IDs beneath
that prefix. Query time therefore depends mainly on prefix length rather than
the total product count. Results are ordered by frequency, normalised name and
product ID for deterministic ties.

An LRU cache stores completed prefix queries. Inserts and frequency updates
clear the cache to avoid stale rankings. A shared mutex permits concurrent
searches while writes take an exclusive lock. The benchmark reports mean query
latency and an approximate memory estimate for comparing configurations.
