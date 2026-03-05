# interval_tree

Interval tree for fast range queries and overlap detection in modern C++.

`interval_tree` provides a deterministic data structure to efficiently query intervals that contain a point or overlap a range.

Header-only. Zero external dependencies.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/interval_tree

## Why interval_tree?

Interval queries appear in many real-world systems:

- Scheduling systems
- Booking platforms
- Collision detection
- Genomics and bioinformatics
- Timeline analysis
- Game engines
- Monitoring windows
- Network traffic ranges

A naive approach scans all intervals: **O(n)**.

For large datasets this becomes slow.

An interval tree reduces query time to: **O(log n + k)**

Where `k` is the number of matching intervals.

This library provides a small and deterministic implementation of this structure.

## Features

- Immutable interval tree
- Point queries
- Range overlap queries
- Payload storage
- Deterministic behavior
- No dynamic rebalancing
- Header-only simplicity

No external libraries.

No hidden allocations during queries.

## Installation

### Using Vix Registry

```bash
vix add gaspardkirira/interval_tree
vix deps
```

### Manual

```bash
git clone https://github.com/GaspardKirira/interval_tree.git
```

Add the `include/` directory to your project.

## Dependency

Requires C++17 or newer. No external dependencies.

## Quick examples

### Build a tree

```cpp
#include <interval_tree/interval_tree.hpp>

int main()
{
    interval_tree::IntervalTree<int, int> tree;

    tree.build({
        {0, 10, 1},
        {5, 15, 2},
        {20, 30, 3}
    });
}
```

### Point query

Find all intervals containing a value.

```cpp
#include <interval_tree/interval_tree.hpp>
#include <iostream>

int main()
{
    interval_tree::IntervalTree<int, int> tree;

    tree.build({
        {0, 10, 1},
        {5, 15, 2},
        {20, 30, 3}
    });

    auto hits = tree.query_point(7);

    for (const auto* it : hits)
        std::cout << "[" << it->lo << "," << it->hi << "]\n";
}
```

### Range overlap query

Find all intervals overlapping a range.

```cpp
#include <interval_tree/interval_tree.hpp>
#include <iostream>

int main()
{
    interval_tree::IntervalTree<int, int> tree;

    tree.build({
        {0, 10, 1},
        {5, 15, 2},
        {20, 30, 3}
    });

    auto hits = tree.query_overlap(8, 22);

    for (const auto* it : hits)
        std::cout << "[" << it->lo << "," << it->hi << "]\n";
}
```

### Payload example

Intervals can store user-defined data.

```cpp
#include <interval_tree/interval_tree.hpp>
#include <string>

int main()
{
    interval_tree::IntervalTree<int, std::string> bookings;

    bookings.build({
        {9, 11, "Meeting"},
        {13, 14, "Lunch"},
        {15, 17, "Work"}
    });

    auto hits = bookings.query_point(10);
}
```

## API overview

Core types:

- `interval_tree::Interval<T, Payload>`
- `interval_tree::IntervalTree<T, Payload>`

Main operations:

- `build(intervals)`
- `query_point(value)`
- `query_overlap(a, b)`
- `empty()`
- `clear()`

Returned query results are pointers to stored intervals.

## Semantics

Intervals are treated as closed ranges:

- `[lo, hi]`

Meaning:

- `lo <= x <= hi`

Overlap condition:

- `!(hi < a || b < lo)`

The tree is immutable after `build()`.

Queries perform no allocations except result storage.

## Complexity

| Operation      | Time complexity |
|---------------|-----------------|
| Build tree     | O(n log n) |
| Point query    | O(log n + k) |
| Overlap query  | O(log n + k) |

Where `k` is the number of matches.

## Design principles

- Deterministic structure
- Minimal implementation
- No balancing algorithms
- Immutable query structure
- Predictable performance
- Header-only simplicity

This library provides interval indexing primitives only.

If you need:

- dynamic insert/remove
- persistence
- distributed interval queries
- temporal databases
- spatial indexing

Build them on top of this layer.

## Tests

Run:

```bash
vix build
vix test
```

Tests verify:

- point queries
- overlap queries
- empty tree behavior
- interval validation
- correct match counts

## License

MIT License\
Copyright (c) Gaspard Kirira

