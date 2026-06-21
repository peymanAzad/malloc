# MALLOC

A simple, from-scratch reimplementation of the C memory allocator (`malloc`) built for educational purposes.

This project explores the core concepts behind dynamic memory management, including heap allocation, virtual memory mappings, block metadata, and allocation strategies.

## How It Works

- Allocations smaller than **4 MB** are served from the process heap using the `sbrk()` system call.
- Allocations of **4 MB or larger** use memory mappings created with `mmap()`.
- Memory blocks are managed using the **first-fit** allocation strategy.

## Goals

This project aims to provide a hands-on understanding of:

- How `malloc()` works internally
- Heap growth and management with `sbrk()`
- Large allocations with `mmap()`
- Memory block splitting and coalescing
- Allocation strategies and their trade-offs

## Disclaimer

This allocator is an educational project and is **not intended for production use**. It prioritizes clarity and learning over performance, scalability, security, and full standards compliance.

Real-world allocators such as those used by modern C libraries are significantly more sophisticated and include advanced optimizations for concurrency, fragmentation reduction, and performance.
