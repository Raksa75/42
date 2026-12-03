# 42 Paris

My projects from the **42 common core**, written in C following the 42 Norm, with exam
training and a few personal projects made to practise.

The 42 projects are in [`Projets_42/`](./Projets_42), numbered in the order of the
curriculum. Everything else (my testers, the exam training and the games) is in
[`Autre/`](./Autre). Each project has its own folder and its own `README.md` with a full
description, compilation instructions and resources.

## Projects

| Project | Description | Status |
|---|---|---|
| [Libft](./Projets_42/01_Libft) | My own C library: libc functions, string utilities and linked lists | ✅ Done |
| [ft_printf](./Projets_42/02_Printf) | Recode of the `printf()` function, using variadic functions | ✅ Done |
| [get_next_line](./Projets_42/03_GetNextLine) | Read a file line by line from a file descriptor | ✅ Done |
| [push_swap](./Projets_42/04_PushSwap) | Sort a stack of numbers with a limited set of operations, with several strategies | 🚧 In progress |
| [Testers](./Autre/Testers) | My own testers for these projects, with the `raksa` menu | ✅ Done |

## Training

Exercises to train for the 42 exams, each with its own tests.
See the [Training README](./Autre/Training/README.md).

| Exercise | Description | Status |
|---|---|---|
| [sort_list](./Autre/Training/SortList) | Sort a linked list with a comparison function | ✅ Done |

## Games

Small personal projects, outside the 42 curriculum, to practise what I learned.

| Game | Description | Status |
|---|---|---|
| [Pierre Feuille Ciseaux](./Autre/Games/PFC) | Rock-paper-scissors in the terminal against the computer, with a menu and a score | ✅ Done |
| [Morpion](./Autre/Games/Morpion) | Tic-tac-toe in the terminal, for two players or against the computer | 🚧 In progress |

## Repository structure

```
.
├── README.md                    # this file
├── Projets_42/                  # the 42 common core projects, in the order of the curriculum
│   ├── 01_Libft/                # each project in its own folder, with its README.md
│   ├── 02_Printf/
│   ├── 03_GetNextLine/
│   └── 04_PushSwap/             # with its own copy of Libft and ft_printf
└── Autre/                       # everything else ("autre" is French for "other")
    ├── Testers/                 # testers for the projects, with the "raksa" menu
    │   ├── README.md
    │   ├── raksa.sh
    │   ├── install.sh
    │   └── libft/  printf/  gnl/  push_swap/
    ├── Training/                # exam training
    │   ├── README.md
    │   └── SortList/
    └── Games/                   # personal projects
        ├── PFC/                 # rock-paper-scissors (uses ft_printf)
        └── Morpion/             # tic-tac-toe (in progress)
```

## Usage

Clone the repository:

```bash
git clone https://github.com/Raksa75/42.git
cd 42
```

**Libft** and **ft_printf** are libraries built with `make`:

```bash
cd Projets_42/01_Libft
make
```

Their Makefiles provide the `all`, `clean`, `fclean` and `re` rules.

**get_next_line** has no Makefile: its files are compiled directly with your own program,
choosing the buffer size with `-D BUFFER_SIZE=n`:

```bash
cd Projets_42/03_GetNextLine
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

**The games and the training exercises** have their own Makefile:

```bash
cd Autre/Games/PFC
make
./pfc
```

Every project compiles with `cc -Wall -Wextra -Werror`. See each project's README for details.

## Testing

The [Testers](./Autre/Testers) folder checks each project: submission files and README, Makefile,
Norm, allowed functions, results compared with the original functions, and memory leaks
with `valgrind`. They also work on someone else's project, for example during a
peer-evaluation.

Install the `raksa` command once:

```bash
./Autre/Testers/install.sh
```

Then type `raksa` from any folder: a menu opens, to choose with the arrow keys and Enter
which project and which folder to test. It works on Linux and on Windows with WSL.

```bash
raksa                 # opens the menu
raksa ici             # tests the project of the current folder
raksa libft ft_split  # runs only the tests of one function
raksa eval ici        # simulates a peer-evaluation, with an estimated grade
raksa all             # tests all the projects of this repo
raksa exam            # exam simulator: 3 hours, random exercises, grademe
raksa recup           # gets a file downloaded on Windows into WSL
```

See the [Testers README](./Autre/Testers/README.md) for all the options.

## About 42

[42](https://42.fr) is a peer-to-peer programming school with no teachers and no
classes: students learn by doing projects, which are then evaluated by other students.
