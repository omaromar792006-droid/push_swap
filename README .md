*This project has been created as part of the 42 curriculum by
ojamleh, oaljausi.*

# Push_swap

**Because Swap_push doesn't feel as natural.**

## Description

Push_swap is an algorithmic sorting project from the 42 curriculum,
written in C.

The objective is to sort a stack of unique integers in ascending order
using two stacks (`a` and `b`) and a limited set of operations.

Unlike traditional sorting algorithms, Push_swap does not directly
rearrange elements in memory. Instead, it calculates a sequence of stack
operations that sorts the input while minimizing the total number of
operations.

This project explores algorithmic complexity, optimization, data
structures, and adaptive algorithm selection.

### The Goal

-   Sort all integers in ascending order in stack `a`.
-   Use the smallest possible number of operations.
-   Keep stack `b` empty after sorting.
-   Implement four distinct sorting strategies with different complexity
    classes.
-   Adapt the sorting strategy according to the initial disorder of the
    input.

## Algorithms

This project implements four sorting strategies, each designed for a
different complexity class.

  -----------------------------------------------------------------------
  Algorithm               Complexity              Description
  ----------------------- ----------------------- -----------------------
  Simple                  O(n²)                   Baseline sorting
                                                  strategy

  Medium                  O(n√n)                  Intermediate sorting
                                                  strategy

  Complex                 O(n log n)              Optimized sorting
                                                  strategy

  Adaptive                Depends on disorder     Selects a strategy
                                                  based on input disorder
  -----------------------------------------------------------------------

### 1. Simple Algorithm --- O(n²)

The simple algorithm provides a baseline sorting approach. It
prioritizes straightforward logic and predictable behavior over
operation efficiency.

### 2. Medium Algorithm --- O(n√n)

The medium algorithm is designed to provide a balance between
implementation complexity and sorting performance. It aims to reduce
unnecessary stack operations compared with the simple strategy.

### 3. Complex Algorithm --- O(n log n)

The complex algorithm is designed to handle larger inputs efficiently.
It uses an optimized sorting strategy to reduce the number of operations
required as the input size increases.

### 4. Adaptive Algorithm

The adaptive algorithm evaluates the initial disorder of stack `a`
before performing any operations.

The disorder is calculated using inversions. An inversion occurs
whenever a larger number appears before a smaller number.

`disorder = inversions / total_pairs`

The adaptive algorithm uses the following thresholds:

  Disorder               Selected strategy
  ---------------------- -------------------
  Less than 0.2          Simple
  0.2 to less than 0.5   Medium
  0.5 or greater         Complex

These thresholds allow the program to choose a strategy according to how
ordered the input already is.

> Update this section if your final implementation uses different
> thresholds or maps the disorder ranges to different strategies. Add a
> detailed explanation of why these thresholds and algorithms were
> chosen, and justify their complexity.

## Available Operations

  Operation   Description
  ----------- ----------------------------------------
  `sa`        Swap the first two elements of stack A
  `sb`        Swap the first two elements of stack B
  `ss`        Perform `sa` and `sb` simultaneously
  `pa`        Push the top element of B onto A
  `pb`        Push the top element of A onto B
  `ra`        Rotate stack A upwards
  `rb`        Rotate stack B upwards
  `rr`        Perform `ra` and `rb` simultaneously
  `rra`       Reverse rotate stack A
  `rrb`       Reverse rotate stack B
  `rrr`       Perform `rra` and `rrb` simultaneously

## Instructions

### Compilation

Clone the repository:

``` bash
git clone <REPOSITORY_URL>
cd push_swap
```

Compile the project:

``` bash
make
```

Other Makefile commands:

``` bash
make clean
make fclean
make re
```

### Execution

Run the program with a list of integers:

``` bash
./push_swap 4 67 3 87 23
```

The program prints the sequence of operations required to sort the
input.

### Selecting an Algorithm

**Simple:**

``` bash
./push_swap --simple 4 67 3 87 23
```

**Medium:**

``` bash
./push_swap --medium 4 67 3 87 23
```

**Complex:**

``` bash
./push_swap --complex 4 67 3 87 23
```

**Adaptive:**

``` bash
./push_swap --adaptive 4 67 3 87 23
```

The adaptive strategy is selected by default when no strategy flag is
provided:

``` bash
./push_swap 4 67 3 87 23
```

### Benchmark Mode

The `--bench` flag displays performance information after sorting.

Example:

``` bash
./push_swap --bench --simple 4 67 3 87 23
```

Benchmark information may include:

-   Initial disorder.
-   Selected algorithm and its complexity class.
-   Total number of operations.
-   Counts of individual operation types.

Benchmark information is expected on standard error so that the
operation sequence remains on standard output.

To display only benchmark information:

``` bash
./push_swap --bench --simple 4 67 3 87 23 > /dev/null
```

To count the generated operations:

``` bash
./push_swap --simple 4 67 3 87 23 | wc -l
```

## Error Handling

The program validates its input and handles invalid arguments,
including:

-   Non-numeric arguments.
-   Integers outside the valid `int` range.
-   Duplicate numbers.
-   Invalid strategy selectors.

In case of an error, the program prints `Error` to standard error.

## Performance Targets

The subject defines the following performance benchmarks:

  -----------------------------------------------------------------------
  Input size                Minimum   Good performance          Excellent
                        requirement                           performance
  -------------- ------------------ ------------------ ------------------
  100 numbers           Below 2,000        Below 1,500          Below 700

  500 numbers          Below 12,000        Below 8,000        Below 5,500
  -----------------------------------------------------------------------

These are the subject's targets, not measured results from this
implementation. Add your own benchmark results after testing.

## Project Structure

The project is organized into separate source files and modules. Its
main components include:

-   **Argument parsing:** Validates and processes input arguments.
-   **Stack management:** Handles stack creation, manipulation, and
    memory management.
-   **Stack operations:** Implements the allowed Push_swap instructions.
-   **Disorder calculation:** Measures the initial disorder of stack A.
-   **Sorting algorithms:** Implements the four sorting strategies.
-   **Benchmarking:** Tracks operation counts and performance
    information.

Adjust this overview to match the final files and functions in the
repository.

## Resources

-   The 42 Push_swap subject provided with the project.
-   [Big-O notation and algorithm
    analysis](https://www.geeksforgeeks.org/analysis-of-algorithms-big-o-analysis/)
-   [Data structures and
    algorithms](https://www.geeksforgeeks.org/data-structures/)

### AI Usage

AI tools were used as learning and development assistance throughout
this project. They were used to:

-   Understand algorithmic concepts and complexity.
-   Explore sorting strategies and possible optimizations.
-   Understand C programming concepts.
-   Discuss debugging approaches.
-   Improve project documentation.

Suggestions were reviewed, tested, and adapted during development. The
contributors are responsible for understanding and being able to explain
the submitted implementation.

## Contributors

-   **\[42_LOGIN_1\]** --- \[Describe your contributions\].
-   **\[42_LOGIN_2\]** --- \[Describe your partner's contributions\].

Both contributors should be able to explain and defend the project
during evaluation.

## License

This project was created for educational purposes as part of the 42
curriculum.
