*This project has been created as part of the 42 curriculum by ojamleh, oaljausi.*

## Description

`push_swap` is a C program that sorts a list of unique 32-bit signed integers in ascending order using two stacks (`a` and `b`) and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`). The goal is to output the smallest possible sequence of operations to `stdout` while selecting an appropriate sorting strategy based on input size and initial disorder.

## Instructions

### Compilation

Compile the project with `make` (uses `cc` with `-Wall -Werror -Wextra`):

```
make        # Build push_swap
make clean  # Remove object files
make fclean # Remove object files and push_swap
make re     # Rebuild from scratch

```

### Execution

```
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] <numbers...>

```

* `--simple`: Forces the $O(n^2)$ algorithm.

* `--medium`: Forces the $O(n\sqrt{n})$ algorithm.

* `--complex`: Forces the $O(n \log n)$ algorithm.

* `--adaptive`: Selects the algorithm dynamically based on the initial disorder (default when no selector flag is given).

* `--bench`: Prints benchmark metrics (disorder percentage, selected strategy and complexity, total operations, and per-operation counts) to `stderr`.

Examples:

```
./push_swap 2 1 3 6 5 8
./push_swap --medium 4 67 3 87 23
./push_swap --bench --complex 10 3 7 1 9 2

```

## Algorithms

### Disorder Metric

Before executing any moves, `compute_disorder` (`disorder.c`) computes the inversion ratio of `stack_a`:

```
disorder = mistakes / total_pairs

```

It returns `0.0` for an already sorted stack (or $n < 2$) and `1.0` for a reverse-sorted stack.

### Strategy Selection & Justification

* **Simple (**$O(n^2)$ **— `simple_alg.c`)**: 

*  Selection sort: It firstly searches for the smallest integer and pushes it ot stack b, doing this repeatedly sorts the integers in stack b and all thats left is to push them back to stack a. Ideal for small or nearly sorted inputs where minimal overhead beats divide-and-conquer setup.

* **Medium (**$O(n\sqrt{n})$ **— `medium_alg.c`)**: Rank-based chunk sort. Values are mapped to 0-based ranks and partitioned into $\lceil\sqrt{n}\rceil$ chunks (`get_chunk_count`). Each chunk is pushed to `stack_b`, then elements are extracted in descending order by rotating the maximum in `stack_b` to the top along the shortest path (`rb` or `rrb`) and pushing back (`pa`). For 3 or 5 elements, dedicated minimal routines (`when_3elems`, `when_5elems`) are used.

  * **Complexity**: Pushing $\lceil\sqrt{n}\rceil$ chunks requires $O(n\sqrt{n})$ operations in the Push_swap model, using $O(n)$ space across stacks `a` and `b`.

* **Complex (**$O(n \log n)$ **— `complex_alg.c`)**: Bitwise LSB radix sort (`radix_sort`) on 0-based ranks (`0` to `n - 1`). For each bit from `0` to $\lceil\log_2 n\rceil - 1$, elements with a `0` bit are pushed to `stack_b` (`pb`) and elements with a `1` bit are rotated in `stack_a` (`ra`), then all elements are pushed back to `stack_a` (`pa`). Dedicated routines (`when_3elems`, `when_5elems`) handle 3 and 5 elements.

  * **Complexity**: $\lceil\log_2 n\rceil$ passes with at most $2n$ operations per pass yields $O(n \log n)$ operations in the Push_swap model, using $O(n)$ space across stacks `a` and `b`.

* **Adaptive (`--adaptive`, default)**: Chooses the strategy from the initial disorder:

  * `disorder < 0.2` (Low): Runs the $O(n^2)$ strategy, as few inversions require minimal moves without chunking or radix overhead.

  * `0.2 <= disorder < 0.5` (Medium): Runs the $O(n\sqrt{n})$ chunk sort to balance operation count on partially ordered inputs.

  * `disorder >= 0.5` (High): Runs the $O(n \log n)$ radix sort to guarantee bounded operation growth on heavily disordered and large inputs.

## Contributions

* **`ojamleh`**:

  * Program entry point, `--bench` mode tracking (`push_swap.c`)

  * Input validation, integer overflow checks, duplicate detection, and stack population (`check.c`, `store_in_stack.c`)

  * Linked-list stack management (`list_modif.c`) and disorder metric calculation (`disorder.c`)

  * Strategy selection dispatch (`strat_select.c`) and operation/benchmark output (`write.c`)

  * Stack operations: `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`, `sa`, `sb`, `ss` (`push.c`, `rotate.c`, `reverse_rotate.c`, `swap.c`)

  * Build configuration (`Makefile`) and header definitions (`stacks.h`)

* **`oaljausi`**:

  * Simple $O(n^2)$ sorting algorithm (`simple_alg.c`)

  * Medium $O(n\sqrt{n})$ rank-based chunk sorting algorithm (`medium_alg.c`)

  * Complex $O(n \log n)$ bitwise LSB radix sorting algorithm (`complex_alg.c`)

  * Small-stack sorting routines (`when_3elems`, `when_5elems`)

## Resources

* 42 `push_swap` Subject (v1.2)

* Big-O notation and asymptotic complexity analysis (Donald Knuth)

* Chunk-based sorting and bitwise LSB radix sort references

### AI Usage

AI was used to assist with drafting and structuring this `README.md` from the project source files and subject requirements.
