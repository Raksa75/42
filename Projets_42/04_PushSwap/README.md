*This activity has been created as part of the 42 curriculum by nzimmerm, luhartma.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a limited set of 11 operations. The program prints the shortest sequence of operations it can find that sorts stack `a` in ascending order, smallest number on top.

The goal of the project is to discover algorithmic complexity in a concrete way: the binary embeds four strategies (O(n²), O(n√n), O(n log n) and an adaptive one) and picks one depending on the options and on how disordered the input is.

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
- `--simple`, `--medium` and `--complex` force the O(n²), O(n√n) and O(n log n) strategy.
- `--adaptive` chooses the strategy from the measured disorder. It is the default when no strategy is given.
- `--bench` prints statistics on stderr after sorting: disorder, strategy used, total number of operations and the count of each operation.
- With no argument, nothing is printed.
- Invalid input (non-integer, out of `int` range, duplicates, unknown option, option after a number) prints `Error` on stderr.
- An already sorted stack prints nothing.

### Examples

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 5 4 3 2 1
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
ARG="4 67 3 87 23"; ./push_swap --bench $ARG 2> bench.txt | wc -l
```

Example of `--bench` output (stderr):

```
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 13
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 1 rr: 0 rra: 0 rrb: 0 rrr: 0
```

## Algorithms

### Disorder metric

Before any move, the program measures the disorder of stack `a`: it looks at every pair of numbers and counts the pairs where the bigger number comes first. The disorder is `mistakes / total_pairs`, between 0 (already sorted) and 1 (reverse order). Computing it costs O(n²) comparisons but no operation on the stacks.

### Strategy selection

| Option | Strategy used |
|---|---|
| `--simple` | simple, O(n²) |
| `--medium` | medium, O(n√n) |
| `--complex` | complex, O(n log n) |
| `--adaptive` or none | depends on the disorder (see below) |

In adaptive mode, 2 and 3 numbers are sorted with a dedicated routine that uses at most 2 operations. The forced strategies always run their own algorithm, whatever the input size.

### Simple strategy: O(n²)

Method: minimum extraction (a selection sort adapted to two stacks).

1. Find the position of the smallest number in `a`.
2. Bring it to the top with the shortest rotation: `ra` if it is in the upper half of the stack, `rra` otherwise.
3. Push it to `b` with `pb`. Repeat until `a` is empty.
4. Push everything back with `pa`: the biggest number was pushed last, so it comes back first, and the stack ends up sorted.

Why O(n²): for each of the n numbers, bringing the minimum to the top can cost up to half of the remaining stack, so the total number of operations grows like n². Measured: about 1 600 operations for 100 random numbers and about 31 000 for 500. This strategy is only chosen by the adaptive mode on nearly sorted inputs (disorder below 0.2), where the minimum is usually close to the top and the cost stays low (about 9 000 operations for 500 numbers with 12% disorder). On random inputs an O(n²) method cannot reach the 500-number thresholds, which is why the adaptive mode never uses it there.

### Medium strategy: O(n√n)

> TODO: luhartma metod

### Complex strategy: O(n log n)

Method: LSD binary radix sort on the indexes.

1. Every number is replaced by its index (its rank, from 0 to n − 1), so only small non-negative integers are sorted, whatever the original values are.
2. `max_bits` is the number of bits needed to write the biggest index (n − 1).
3. For each bit, from the rightmost one: look at every number of `a` exactly once; if the bit is 0, `pb`, otherwise `ra`. Then `pa` until `b` is empty.
4. Each pass keeps the order of the previous passes (the numbers left in `a` only rotate, and the ones sent to `b` are reversed twice), so after the last bit the stack is fully sorted.

The bit is read with `(index / div) % 2`, where `div` starts at 1 and doubles at each pass.

Why O(n log n): there are log₂(n) passes (7 bits for 100 numbers, 9 bits for 500) and each pass costs about 1.5 × n operations (n `pb`/`ra`, plus one `pa` for each 0 bit). Measured: about 1 080 operations for 100 numbers and about 6 800 for 500.

### Adaptive strategy

| Disorder | Method used | Complexity |
|---|---|---|
| < 0.2 | simple strategy (minimum extraction) | O(n²) |
| 0.2 to 0.5 | medium strategy (TODO) | O(n√n) |
| ≥ 0.5 | complex strategy (radix) | O(n log n) |

> TODO: rationale for the thresholds, time and space complexity argument.

### Performance

| Input size | Target (excellent) | Our result |
|---|---|---|
| 100 random numbers | < 700 | radix: ~1 080, adaptive: TODO |
| 500 random numbers | < 5500 | radix: ~6 800, adaptive: TODO |

Random inputs have a disorder very close to 50% (about 49% to 51% for 500 numbers), so in adaptive mode they are sorted by either the medium or the complex strategy: both have to stay under the thresholds.

## Implementation

- Stacks are singly linked lists (`t_node`: `value`, `index`, `next`), the head being the top.
- `index` is the rank of each value once sorted (0 = smallest), computed after parsing.
- All the program state lives in one structure (`t_ps`): both stacks, their sizes, the operation counters, the chosen strategy, the bench flag and the disorder.
- Every operation is split into a base function working on one stack (`st_swap`, `st_push`, `st_rotate`, `st_rrotate`) and a wrapper (`sa`, `pb`, ...) that prints the operation and updates the counters used by `--bench`.
- `sort_stack` (dispatch) checks if the stack is already sorted, then calls the right strategy.

```
srcs/
├── main.c
├── parsing/      options, number reading, error checks
├── stack/        node creation, free, index, is_sorted
├── operations/   the 11 operations
├── algo/         dispatch, small sorts, disorder, the three strategies
└── bench/        --bench output
```

## Contributions

| Learner | Work |
|---|---|
| nzimmerm | TODO |
| luhartma| TODO |
| Both | TODO: algorithms, tests, README |

## Resources

- [Big O notation (Wikipedia)](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Radix sort (Wikipedia)](https://en.wikipedia.org/wiki/Radix_sort)
- [YouTube video used while working on the algorithms](https://www.youtube.com/watch?v=1RHwovkGLuw)

### AI usage

Claude (Anthropic) was used as a tutor: explaining concepts (linked lists, pointers, complexity), splitting the project into small exercises, and reviewing our code to point out bugs and Norm errors. The parsing, stack, operation, disorder, dispatch, simple and radix functions were written by us from those explanations. The AI also made an animated explanation of the radix sort and a web visualizer that replays the output of push_swap, used to understand and check the algorithms. Some boilerplate was provided by the AI and reviewed before use: the Makefile, parts of the `--bench` display and the test programs.
