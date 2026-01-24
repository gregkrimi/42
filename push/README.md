*This project has been created as part of the 42 curriculum by <gpelmard>.*

# push_swap

## Description

**push_swap** is a sorting algorithm project from the 42 curriculum.  
The goal is to sort a stack of integers using a limited set of operations and an auxiliary stack.

The program receives a list of integers as arguments and outputs a sequence of operations
that sorts them in ascending order using two stacks:

- **Stack A**: the main stack to sort  
- **Stack B**: an auxiliary stack  

Allowed operations include:

- `sa`, `sb`, `ss` — swap
- `pa`, `pb` — push
- `ra`, `rb`, `rr` — rotate
- `rra`, `rrb`, `rrr` — reverse rotate  

The challenge is to produce a correct sequence of operations while minimizing the number of moves.

This implementation uses:
- a linked list representation of stacks  
- a cost-based algorithm  
- a “cheapest move” strategy  
- dynamic target computation  

---

## Instructions

### 1. Compilation

```bash
make
```

This will compile the push_swap executable and its dependencies (ft_printf).

### To clean object files:
```bash
make clean
```



### To remove all compiled files:
```bash
make fclean
```




### To recompile everything:
```bash
make re
```



## 2. Execution

### Run the program with a list of integers:
```bash
./push_swap 3 2 1


Output example:

sa
rra
```





### 3. Using quoted arguments

You can also pass all numbers as a single quoted string:
```bash
./push_swap "164 175 310 158 396 249 536 138 -28 522 -12 4"
```






## 4. Makefile shortcuts

Makefile provides useful testing helpers:
### Run with predefined arguments
```bash
make run
```
Uses:

ARGS = "164 175 310 158 396 249 536 138 -28 522 -12 4"

### Test with checker (Don t forget to put the checker in the rep, by default it is for linux checker)
```bash
make test
```
This will:

    run push_swap

    pipe the output into checker_linux

    display the number of operations




### Check for memory leaks
```bash
make check
```
Uses Valgrind:

valgrind --leak-check=full --show-leak-kinds=all ./push_swap $(ARGS)

Usage Examples
## Example 1 — Small input
```bash
./push_swap 2 1 3

Output:

sa
```
## Example 2 — Medium input
```bash
./push_swap 5 1 4 2 3

Output:

pb
ra
pb
sa
pa
pa
```
## Example 3 — Random input with checker
```bash
./push_swap 9 3 7 1 5 4
./push_swap 9 3 7 1 5 4 | ./checker_linux 9 3 7 1 5 4

Output:

OK
```
## Technical Choices

    Data structure: singly linked lists

    Algorithm:

        Push elements from A to B until only 3 remain

        Sort the remaining 3 elements in A

        Compute targets and costs

        Move the cheapest node each time

        Push everything back to A in sorted order

    Optimizations:

        Combined rotations (rr, rrr)

        Median-based rotation direction

        Cost minimization using absolute movement costs

## Resources
https://medium.com/@ayogun/push-swap-c1f5d2d41e97

IA Gemini

IA ChatGPT

### Use of AI
```
This project used AI tools during development:

Gemini — general problem-solving and concept explanations

ChatGPT — debugging help, refactoring advice, naming improvements,
comment block generation, algorithm explanations, and README formatting

All algorithmic decisions and final implementations were made and validated by the author.