*This activity has been created as part of the 42 curriculum by nzimmerm, LOGIN2.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a limited set of
11 operations. The program prints the shortest sequence of operations it can find that
sorts stack `a` in ascending order, smallest number on top.

The goal of the project is to discover algorithmic complexity in a concrete way: the
binary embeds four strategies (O(n²), O(n√n), O(n log n) and an adaptive one) and picks
one depending on how disordered the input is.

### Operations

| Operation | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | take the top of `b` and put it on `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | rotate up: the first element becomes the last (`a` / `b` / both) |
| `rra` / `rrb` / `rrr` | rotate down: the last element becomes the first (`a` / `b` / both) |

## Instructions

### Compilation

```bash
make        # builds libft, then push_swap
make clean  # removes object files
make fclean # removes object files, libft.a and push_swap
make re     # fclean + make
```

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- The first number is the top of stack `a`.
- Options must come before the numbers.
- `--adaptive` is the default when no strategy is given.
- `--bench` prints statistics on stderr after sorting (disorder, strategy, operation counts).
- With no argument, nothing is printed.
- Invalid input (non-integer, out of `int` range, duplicates, unknown option) prints `Error` on stderr.

### Examples

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 5 4 3 2 1
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
ARG="4 67 3 87 23"; ./push_swap --bench $ARG 2> bench.txt | wc -l
```

## Algorithms

> TODO: to be written together once the algorithms are implemented.

### Disorder metric

Before any move, the program measures the disorder of stack `a`: it looks at every pair of
numbers and counts the pairs where the bigger number comes first. The disorder is
`mistakes / total_pairs`, between 0 (already sorted) and 1 (reverse order).

### Simple strategy: O(n²)

> TODO: method, why it is O(n²) in number of operations.

### Medium strategy: O(n√n)

> TODO: method, chunk size, why it is O(n√n).

### Complex strategy: O(n log n)

> TODO: method, why it is O(n log n).

### Adaptive strategy

| Disorder | Method used | Complexity |
|---|---|---|
| < 0.2 | TODO | O(n²) |
| 0.2 to 0.5 | TODO | O(n√n) |
| ≥ 0.5 | TODO | O(n log n) |

> TODO: rationale for the thresholds, time and space complexity argument.

Small inputs: in adaptive mode, 2 and 3 numbers are sorted with a dedicated routine
(at most 2 operations).

### Performance

| Input size | Target (excellent) | Our result |
|---|---|---|
| 100 random numbers | < 700 | TODO |
| 500 random numbers | < 5500 | TODO |

## Implementation

- Stacks are singly linked lists (`t_node`: `value`, `index`, `next`), the head being the top.
- `index` is the rank of each value once sorted (0 = smallest), computed after parsing.
- Every operation is split into a base function working on one stack (`st_swap`, `st_push`, `st_rotate`, `st_rrotate`) and a wrapper (`sa`, `pb`, ...) that prints the operation and updates the counters used by `--bench`.

```
srcs/
├── main.c
├── parsing/      options, number reading, error checks
├── stack/        node creation, free, index, is_sorted
├── operations/   the 11 operations
├── algo/         sorting strategies, disorder
└── bench/        --bench output
```

## Contributions

| Learner | Work |
|---|---|
| nzimmerm | operations, parsing and error handling, stack utilities, index, disorder, options, `--bench`, Makefile |
| LOGIN2 | TODO |
| Both | TODO: algorithms, tests, README |

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- TODO: add the articles and tutorials you used

### AI usage

> TODO: adjust to what you really did.

Claude (Anthropic) was used as a tutor: explaining concepts (linked lists, pointers,
complexity), splitting the project into small exercises, and reviewing our code to point
out bugs and Norm errors. The parsing, stack and operation functions were written by us
from those explanations. Some boilerplate was provided by the AI and reviewed before use:
the Makefile, the `--bench` display functions and the test programs.
