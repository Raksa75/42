# Testers

Testers for my 42 projects. Each tester checks what will be submitted (files, README, 42
header), the Makefile and the Norm, runs the tests, then checks for memory leaks with
`valgrind`. It can also simulate a peer-evaluation and give an estimated grade, and
[simulate an exam](#simulating-an-exam) with a timer and a `grademe` command.

| Folder | Project tested | What is checked |
|---|---|---|
| `libft/` | [Libft](../../Projets_42/01_Libft) | Makefile (rules, flags, no relink), Norm, allowed functions only, the 43 functions compared with the libc or with the expected result (about 600 checks: limits like `INT_MIN`, `'\0'`, size 0, empty strings, `SIZE_MAX`, lists of 1000 nodes), leaks |
| `printf/` | [ft_printf](../../Projets_42/02_Printf) | Makefile, Norm, allowed functions only, every conversion (`cspdiuxX%`) compared with the real `printf`, output **and** return value (about 450 checks: all ASCII characters, `INT_MIN`/`INT_MAX`/`UINT_MAX`, `NULL` strings and pointers, mixed conversions), leaks |
| `gnl/` | [get_next_line](../../Projets_42/03_GetNextLine) | Norm, allowed functions only, compilation with and without `BUFFER_SIZE`, `BUFFER_SIZE` from 0 to 1000: empty file, with or without a final `\n`, empty lines, very long lines, lines of `BUFFER_SIZE - 1`, `BUFFER_SIZE` and `BUFFER_SIZE + 1` characters, a 2000-line file, standard input (all at once or slowly, in small pieces), invalid fds, calls after the end of the file, leaks |
| `push_swap/` | [push_swap](../../Projets_42/04_PushSwap) | Group README (2 logins, contributions, algorithms, thresholds, complexities), Makefile (relink, libft compiled with its own Makefile), Norm, allowed functions, no global variable. With its own checker: errors (`Error` on stderr), already sorted input (no operation), every permutation of 2 to 5 numbers, `INT_MIN`/`INT_MAX`, each strategy (`--simple`, `--medium`, `--complex`, `--adaptive`, none) up to 500 numbers, exact `--bench` statistics (disorder, strategy and class, counts), the right method for each disorder level, performance on 100 and 500 numbers with the subject's levels, measured growth of each strategy, `valgrind` on the program (errors included) |

## Preview

| A project with errors | A project that passes |
|---|---|
| ![Libft with errors](assets/screenshots/erreurs.png) | ![get_next_line, all OK](assets/screenshots/gnl.png) |

## Installation

Run once, from the root of the repository:

```bash
./Autre/Testers/install.sh
```

It installs a `raksa` command (a link in `~/.local/bin`), so the testers can be run from any
folder. Open a new terminal after the installation. If the repository is moved, run
`install.sh` again.

## Usage

Type `raksa` to open the menu. Choose with the **arrow keys** (or `j`/`k`, or the number of
the line) and confirm with **Enter**.

![The raksa menu](assets/screenshots/menu.png)

It asks step by step:

1. what to do: test one project, simulate a peer-evaluation, test all the projects of this
   repo, show the last log, or show the help;
2. if a project is found in the current folder, whether to test it;
3. otherwise, which project and which folder: the current folder, the one of this repo, or
   any other path;
4. all the tests or only one function (you type its name, for example `ft_split`);
5. whether to look for memory leaks with `valgrind`;
6. after the test: show the log, run it again, go back to the menu, or quit.

The tests can also be started directly, without the menu:

```bash
raksa ici [function]                # tests the project of the current folder
raksa libft [folder] [function]     # tests a Libft (the one of this repo by default)
raksa printf [folder] [function]    # tests a ft_printf
raksa gnl [folder] [function]       # tests a get_next_line
raksa push_swap [folder] [function] # tests a push_swap
raksa eval [project|ici] [folder]   # simulates a peer-evaluation, with an estimated grade
raksa all                           # tests all the projects of this repo
raksa exam [exercise|liste]         # exam simulator (3 hours, grademe)
raksa recup [name|-l]               # gets a downloaded file into WSL (Windows -> Linux)
raksa log                           # shows the log of the last test
raksa --no-valgrind                 # faster, without the leak check
raksa -h                            # help
```

The project folder can be anywhere, for example a copy of the Libft inside another
project, or the folder of a 42 submission repository.

`[function]` runs only the tests whose name contains it, which is useful to check a fix
quickly: `raksa libft ft_split`, `raksa ici atoi`, `raksa printf %x`, `raksa gnl stdin`.
The `ft_` prefix and the case do not matter. If nothing matches, the list of the tests is
shown.

Without the installation, the scripts can also be run directly:

```bash
./Autre/Testers/run_all.sh
./Autre/Testers/libft/run.sh [--no-valgrind] [--eval] [--only=ft_split]
```

## What is checked

**Submission** (from the "Files to submit" and "Readme Requirements" parts of the subjects):

- the required files are there (and, in a git repository, added to git);
- no file that should not be submitted: `.o`, `.a`, `a.out`, executables,
  `Zone.Identifier`, `.swp`... In a git repository, only the files tracked by git are
  checked, since this is what the evaluator will see;
- files that are not in the subject's list are reported;
- `README.md`: the first line in italics (*This activity has been created as part of the 42
  curriculum by login.*), the Description, Instructions and Resources sections, and how AI
  was used;
- the 42 header in every `.c` and `.h`, with the right file name and the same login
  everywhere (and the same as in the README).

**Makefile**: `$(NAME)`, `all`, `clean`, `fclean` and `re` rules, `-Wall -Wextra -Werror`,
`cc`, no relink, no wildcard (`*.c`).

**Code**: Norm, every requested function present, only allowed functions, no global
variable (get_next_line), then the tests and `valgrind`.

## push_swap

The tester runs `push_swap` and checks its output with its own checker (the `checker_linux`
of the evaluation is not needed). For a failed sort, the full input is saved in
`Autre/Testers/logs/push_swap_echec_*.txt`, to replay it: `./push_swap $(cat that_file)`.

- Some behaviours are not fixed by the subject (an empty argument, `"3 2 1"` in a single
  argument, an option after the numbers...): they only give a warning `!`, but the program
  must not crash.
- "Performance" shows the average, best and worst number of operations, and the level
  reached (excellent, good, valid). The worst case must be under the "valid" limit.
- "Measured complexity" runs each strategy on 100 and 400 numbers and shows how fast the
  number of operations grows: about n² for `--simple`, n√n for `--medium`, n log n for
  `--complex`. A warning is shown if a strategy grows faster than its class.
- The project folder is `Projets_42/04_PushSwap/` in this repo by default: change `REPO_DIR` in
  `push_swap/project.conf` if yours has another name, and `DETECT` if your header is not
  `push_swap.h`.

## Testing someone else's project

The testers work on any folder, for example the repository of a student you evaluate:

```bash
git clone <their repository> ~/correction
cd ~/correction
raksa ici            # or: raksa eval ici
```

- The project is recognised by its header, even in a sub-folder (`include/`, `inc/`...),
  and the headers are found wherever they are.
- If a function is missing, the rest is still tested: only the tests of that function fail,
  with "fonction absente de la bibliotheque".
- For an older Libft subject (linked lists in the bonus part), `make bonus` is run when
  functions are missing after `make`.
- Projects written for an older version of a subject are reported clearly, for example a
  `get_next_line(int fd, char **line)` prototype, or a push_swap without `--simple` or
  `--bench`.
- Nothing is left in their folder: `make fclean` is run at the end if the program or the
  library did not exist before the test.

## Simulating a peer-evaluation

`raksa eval` (or "Simuler une correction" in the menu) checks everything, with `valgrind`,
and ends with an evaluation sheet and an estimated grade:

- an error in the preliminary part (files, README, header, Norm, Makefile, compilation,
  forbidden function) gives 0, as in a real evaluation;
- a crash, an infinite loop or a memory leak gives 0;
- a failed test also gives 0: one function that does not work is usually enough for that.

It is only an estimation: the evaluator can test other cases, ask you to explain your code,
or ask for a small modification.

## Simulating an exam

`raksa exam` (or "Simuler un examen" in the menu) recreates the exam of the C basics
(rank 02): 55 exercises in 4 levels, 3 hours, and an `examshell` terminal with a timer.

```bash
raksa exam            # starts an exam, or reopens the console of the one in progress
raksa exam ft_split   # practice on one exercise, without a timer
raksa exam liste      # the exercises of each level
raksa exam grademe    # grades the current exercise from any terminal (also: status, consigne)
```

The menu also offers to practise on one level, with random exercises and no timer.

**How it works.** The exam takes place in `~/exam/`. Each exercise gets its own folder,
created when the previous one is passed:

```
~/exam/
├── ex0/
│   ├── consigne/consigne.txt   # the subject
│   └── rendu/                  # write your files here (for example first_word.c)
├── ex1/  ...
└── traces/                     # the details of each failed grademe
```

When the exam starts, **the exam console opens**: a real terminal (`ls`, `vim`, `cc`...)
already in the `rendu/` folder of the exercise, with the time left in the prompt
(`examshell [2h41] ex0 first_word ~/exam/ex0/rendu $`). Write your code there (or in VS
Code), then type `grademe`. These commands find the exam in progress by themselves, from
any folder:

| Command | What it does |
|---|---|
| `grademe` | grades the exercise; if it passes, the next exercise starts and the console goes to its `rendu/` folder |
| `status` | time left, grade, current exercise |
| `consigne` | shows the subject again |
| `aide` | the list of these commands |
| `finish` | ends the exam and shows the grade |
| `exit` | closes the console: the exam is saved, `raksa exam` reopens it (the timer keeps running) |

The console closes by itself when the exam is over: `finish`, last level passed, or time
up. Your usual `~/.bashrc` (aliases...) is loaded in it.

Passing level 0 gives 25/100, level 1 50/100, and so on up to 100/100. A failed exercise
can be tried again, as many times as needed, until the 3 hours are over.

**What `grademe` checks**, like the real grading (the Norm is not checked):

1. the expected files are in `rendu/`;
2. they compile with `cc -Wall -Wextra -Werror`;
3. only the functions allowed by the subject are used;
4. the program (or, for a function, a test `main` that calls it) gives exactly the same
   output as the reference solution, on about 10 to 20 tests per exercise: the examples of
   the subject, no argument, too many arguments, empty strings, tabs, `INT_MIN`/`INT_MAX`...
   A crash or a program still running after 5 seconds fails.

When a test fails, `grademe` shows the command, the expected output and yours, with
`cat -A` (`$` marks the end of a line, `^I` a tab). All the failed tests are written in
`~/exam/traces/`.

**Where the exercises come from.** The subjects and most reference solutions come from
[terminal-42s/42_examshell](https://github.com/terminal-42s/42_examshell), downloaded the
first time into `exam/banque/` (not pushed, a fixed version). The tests, the test `main`
files and the corrected solutions are mine, in `exam/exercices/<exercise>/`:

- `tests.txt`: one test per line, the arguments written as in a terminal (`-` = no
  argument);
- `main.c`: for the exercises that ask for a function, the `main` that calls it;
- `solution.c`: replaces the reference solution of that repository when it is wrong
  (`ft_atoi` did not skip the spaces, `last_word` did not handle tabs, `ft_rrange` did not
  compile alone).

To add a test, add a line to the `tests.txt` of the exercise.

## Getting a downloaded file into WSL

On Windows with WSL, the files downloaded with the browser or the Claude app are in the
Windows `Downloads` folder, not in Linux. `raksa recup` gets them:

```bash
raksa recup             # choose one of the last downloads
raksa recup raksa_exam  # the last download whose name starts with "raksa_exam"
raksa recup -l          # the list of the last downloads
```

- It finds the `Downloads` folder by itself: the one of the Windows account
  (`C:\Users\<account>\Downloads`, seen as `/mnt/c/Users/<account>/Downloads` in WSL), or
  `~/Downloads` on Linux (at 42 for example). To force it:
  `export RAKSA_DOWNLOADS=/path/to/the/folder`, or `export WIN_USER=<account>`.
- An archive (`.tar.gz`, `.tgz`, `.tar`, `.zip`) is extracted. If it comes from this repo
  (its top folders already exist at the root of the repo), it is extracted at the root of
  the repo, from any sub-folder; otherwise in the current folder. An archive with paths
  that go out of the folder (`/` or `..`) is refused.
- Another file is copied in the current folder.
- Before writing anything, it shows what is new and what will be replaced, and asks.
- Text files written on Windows get Linux line endings (Windows adds a `\r` at the end of
  each line, which breaks shell scripts and some compilations).

Files copied with the Windows Explorer get a `:Zone.Identifier` file next to them: copied
with `raksa recup`, they don't.

## Comparing with the last run

Each run is compared with the previous one on the same folder. The testers show what
**does not pass anymore** (a change broke something) and what has been **fixed**. The results
are kept in `Autre/Testers/logs/etat/`.

## Logs

Each run writes a log file in `Autre/Testers/logs/`, named after the project and the date
(for example `libft_2026-11-19_14-30-00.log`). `Autre/Testers/logs/dernier.log` always points to
the last one.

On screen, each group of tests has one line (✔ or ✘, with the number of checks that
passed), followed by the errors when it fails, and a final box says whether everything is OK
or lists what has to be fixed. For get_next_line, there is one line per `BUFFER_SIZE` with a
progress bar.

The log shows **every check**, with the values used, in colour:

![A log file](assets/screenshots/log.png)

For a failed check, it gives the value tested, the expected result and the obtained result.
For a crash, a timeout or a leak, it says after which check it happened. The log also
contains the output of `make`, `norminette`, the compiler and the full output of `valgrind`
(on screen, only the tests concerned and the first error, in your own functions).

The log keeps the colours, so read it with `raksa log`, the "Voir le log" line of the menu,
or `less -R Autre/Testers/logs/dernier.log` (`q` to quit, `/` to search, for example `/✘`).
Opened in vim or another editor, the colour codes show as `^[[32m`.
The `logs/` folder is in `.gitignore`, so the logs are not pushed.

## How it works

- Each test runs in its own process: a crash (`[CRASH]`) or an infinite loop (`[TIMEOUT]`)
  does not stop the other tests.
- When a test fails, the first errors are shown under it (expected value and obtained
  value); all of them are in the log.
- The leak check is skipped if `valgrind` is not installed, and the Norm check if
  `norminette` is not installed.
- If `libft.a` or `libftprintf.a` did not exist before the test, `make fclean` is run at the
  end, so no `.o` or `.a` file is left in the project folder.

## Adding a tester for a new project

The menu and `raksa all` find the projects by themselves: each folder with a `project.conf`
is a project. For a project that builds a library with a Makefile:

1. copy `Autre/Testers/_modele/` to a new folder, for example `Autre/Testers/pipex/`
   (folders starting with `_` are ignored);
2. fill in `project.conf`: name, folder in the repo (from its root, for example
   `Projets_42/05_Pipex`), header used to recognise the project,
   name of the library, files to submit, allowed functions, requested functions;
3. write the tests in the `.c` file, with `run_test("name", function)` and
   `CHECK(condition, "message with the values", ...)`;
4. run `raksa`: the new project is in the menu.

`run.sh` uses `common/run_lib.sh`, which already does the submission, Makefile, Norm,
functions, tests and `valgrind` parts. For a project that is not a library (like
get_next_line, or a program), write your own `run.sh` using the functions of
`common/common.sh`, as in `gnl/run.sh`.

## Files

```
Testers/
├── raksa.sh            # the "raksa" command: menu, project detection
├── install.sh          # installs the "raksa" command
├── assets/raksa.ans    # the picture shown in the menu (coloured terminal art)
├── assets/screenshots/ # the pictures of this README
├── run_all.sh          # runs the three testers
├── common/tester.h     # shared C code: runs each test in a child process, writes the log
├── common/common.sh    # shared shell code: submission, Makefile, Norm, valgrind, log, eval
├── common/run_lib.sh   # the whole test of a project that builds a library
├── logs/               # the log files and the results of the last runs (not pushed)
├── libft/              # project.conf + run.sh + test_libft.c
├── printf/             # project.conf + run.sh + test_printf.c
├── gnl/                # project.conf + run.sh + test_gnl.c
├── push_swap/          # project.conf + run.sh + test_push_swap.c (with its own checker)
├── common/recup.sh     # raksa recup: gets a downloaded file into WSL
├── exam/exam.sh        # the exam simulator (raksa exam)
├── exam/console.rc     # the exam console: grademe, status, consigne, finish
├── exam/exercices/     # tests.txt, main.c and corrected solutions of the 55 exercises
├── exam/banque/        # the subjects, downloaded the first time (not pushed)
└── _modele/            # template to add a new project
```

These testers were written with the help of AI (Claude).
