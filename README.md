# Simple Password Strength Evaluator

## What the project does
This C program evaluates a password using five criteria:
1. Length is at least 8 characters.
2. Contains an uppercase letter.
3. Contains a lowercase letter.
4. Contains a digit.
5. Contains a special punctuation character.

Each passed criterion adds one point. Scores are classified as:
- 0–2: Weak
- 3–4: Medium
- 5: Strong

The program reports missed rules and stores multiple evaluation results in an array.

## Files
- `main.c` — C source code.
- `README.md` — Project description and run instructions.

## How to compile
Open a terminal in this folder and run:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o password_evaluator
```

## How to run

```bash
./password_evaluator
```

## Sample input
```text
Enter username (maximum 29 characters): Tejaswi
Enter password (maximum 39 characters): Hello123!
```

## Sample output (evaluation result)
```text
Length at least 8:       Passed
Uppercase letter:        Passed
Lowercase letter:        Passed
Digit:                   Passed
Special character:       Passed

Score: 5/5
Strength: Strong
```

The program does not display passwords in the final summary. It stores evaluation records only while the program is running; it does not save them to a permanent file.
