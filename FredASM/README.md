# FredASM

FredASM is a custom assembly language with its own registers, memory, instruction set, and control flow. Programs written in FredASM are executed using a C++ interpreter that simulates a simple processor.

FredASM uses eight general-purpose registers named F0 through F7.

## Architecture

FredASM has 8 general-purpose registers:

- F0
- F1
- F2
- F3
- F4
- F5
- F6
- F7

Each register stores a signed integer.

FredASM also has 256 memory locations with addresses from 0 to 255. Each memory location stores one signed integer.

The interpreter uses a program counter to keep track of the current instruction and an equality flag for conditional jumps.

## Instruction Set

| Instruction | Example | Description |
| --- | --- | --- |
| SET | `SET F1 10` | Sets a register to a value |
| COPY | `COPY F1 F2` | Copies F2 into F1 |
| ADD | `ADD F1 F2` | Adds F2 to F1 |
| SUB | `SUB F1 F2` | Subtracts F2 from F1 |
| MUL | `MUL F1 F2` | Multiplies F1 by F2 |
| DIV | `DIV F1 F2` | Divides F1 by F2 |
| MOD | `MOD F1 F2` | Stores the remainder of F1 divided by F2 in F1 |
| INC | `INC F1` | Increases F1 by 1 |
| DEC | `DEC F1` | Decreases F1 by 1 |
| SWAP | `SWAP F1 F2` | Swaps the values of two registers |
| LOAD | `LOAD F1 20` | Loads memory address 20 into F1 |
| STORE | `STORE F1 20` | Stores F1 at memory address 20 |
| CMP | `CMP F1 F2` | Compares two values |
| JMP | `JMP loop` | Jumps to a label |
| JE | `JE done` | Jumps if the previous comparison was equal |
| SHOW | `SHOW F1` | Displays a number or register value |
| TEXT | `TEXT "Hello"` | Displays text |
| END | `END` | Ends the program |

## Instruction Categories

The instruction set is divided into four categories based on the name FRED:

- **F - Fetch:** LOAD and STORE access memory.
- **R - Register:** SET, COPY, INC, DEC, and SWAP manipulate registers.
- **E - Execute:** ADD, SUB, MUL, DIV, and MOD perform arithmetic.
- **D - Direct:** CMP, JMP, JE, SHOW, TEXT, and END handle control flow and output.

## Binary Encoding

FredASM uses 5-bit opcodes so that it can support more than 16 instructions.

Each register has a 3-bit binary identifier:

| Register | Binary |
| --- | --- |
| F0 | `000` |
| F1 | `001` |
| F2 | `010` |
| F3 | `011` |
| F4 | `100` |
| F5 | `101` |
| F6 | `110` |
| F7 | `111` |

Each instruction also has its own opcode:

| Instruction | Opcode |
| --- | --- |
| SET | `00000` |
| COPY | `00001` |
| ADD | `00010` |
| SUB | `00011` |
| MUL | `00100` |
| DIV | `00101` |
| MOD | `00110` |
| INC | `00111` |
| DEC | `01000` |
| SWAP | `01001` |
| LOAD | `01010` |
| STORE | `01011` |
| CMP | `01100` |
| JMP | `01101` |
| JE | `01110` |
| SHOW | `01111` |
| TEXT | `10000` |
| END | `10001` |

The binary encoding defines how FredASM instructions could be represented at a lower level. The current interpreter executes the text form of FredASM instructions directly instead of converting them to binary first.

## How FredASM Works

The C++ interpreter reads a `.fred` source file and stores its instructions.

It also records the locations of labels so that jump instructions can change the flow of the program.

A program counter keeps track of which instruction is currently being executed.

The interpreter reads each instruction and performs the corresponding operation on FredASM's registers, memory, comparison flag, or program counter.

This allows FredASM programs to perform arithmetic, use memory, create loops, make conditional jumps, and display output.

## How to Compile

FredASM requires a C++ compiler such as g++.

From the FredASM project folder, run:

```bash
g++ interpreter.cpp -o fredasm
```

On Windows, this creates:

```text
fredasm.exe
```

## How to Run

Run the interpreter and provide the path to a `.fred` program.

For example:

```powershell
.\fredasm.exe examples\fizzbuzz.fred
```

To run the Fibonacci example:

```powershell
.\fredasm.exe examples\fibonacci.fred
```

## Example 1 - FizzBuzz

The first example implements FizzBuzz for the numbers 1 through 15.

It demonstrates registers, arithmetic, modulo, comparisons, loops, labels, conditional jumps, numerical output, and text output.

### Input

```asm
SET F1 1
SET F2 16
SET F3 15
SET F4 3
SET F5 5
SET F7 0

loop:
COPY F6 F1
MOD F6 F3
CMP F6 F7
JE fizzbuzz

COPY F6 F1
MOD F6 F4
CMP F6 F7
JE fizz

COPY F6 F1
MOD F6 F5
CMP F6 F7
JE buzz

SHOW F1
JMP next

fizzbuzz:
TEXT "FizzBuzz"
JMP next

fizz:
TEXT "Fizz"
JMP next

buzz:
TEXT "Buzz"

next:
INC F1
CMP F1 F2
JE done
JMP loop

done:
END
```

### Expected Result

```text
1
2
Fizz
4
Buzz
Fizz
7
8
Fizz
Buzz
11
Fizz
13
14
FizzBuzz
```

### Actual Result

```text
1
2
Fizz
4
Buzz
Fizz
7
8
Fizz
Buzz
11
Fizz
13
14
FizzBuzz
```

## Example 2 - Fibonacci

The second example generates the first 10 numbers of the Fibonacci sequence.

It demonstrates registers, arithmetic, copying values, loops, comparisons, jumps, and memory operations.

### Input

```asm
SET F1 0
SET F2 1
SET F3 0
SET F4 10
SET F5 1

loop:
SHOW F1
STORE F1 0

COPY F6 F1
ADD F6 F2

COPY F1 F2
COPY F2 F6

INC F3
CMP F3 F4
JE done
JMP loop

done:
LOAD F7 0
END
```

### Expected Result

```text
0
1
1
2
3
5
8
13
21
34
```

### Actual Result

```text
0
1
1
2
3
5
8
13
21
34
```

## Testing

FredASM was tested using 10 programs covering both normal behavior and edge cases.

| Test | Feature | Expected Result | Actual Result | Status |
| --- | --- | --- | --- | --- |
| 1 | SET / SHOW | `25` | `25` | PASS |
| 2 | ADD | `17` | `17` | PASS |
| 3 | SUB | `12` | `12` | PASS |
| 4 | MUL / DIV | `8` | `8` | PASS |
| 5 | MOD | `2` | `2` | PASS |
| 6 | STORE / LOAD | `42` | `42` | PASS |
| 7 | CMP / JE | `Equal` | `Equal` | PASS |
| 8 | Division by zero | Error | `Error: Division by zero.` | PASS |
| 9 | Invalid memory address | Error | `Error: Invalid memory address.` | PASS |
| 10 | Unknown instruction | Error | `Error: Unknown instruction BANANA` | PASS |

Tests 1 through 7 test normal behavior.

Tests 8 through 10 test edge cases and error handling.

## Project Structure

```text
FredASM/
├── interpreter.cpp
├── README.md
├── examples/
│   ├── fizzbuzz.fred
│   └── fibonacci.fred
└── tests/
    ├── test1.fred
    ├── test2.fred
    ├── test3.fred
    ├── test4.fred
    ├── test5.fred
    ├── test6.fred
    ├── test7.fred
    ├── test8.fred
    ├── test9.fred
    └── test10.fred
```

## Limitations

FredASM is intentionally a small assembly language. It currently has only eight registers and 256 memory locations.

Conditional control flow is limited because JE only checks whether two values are equal.

The interpreter currently executes the text representation of FredASM instructions directly instead of assembling and executing the binary representation.

FredASM also currently supports only integer values in registers and memory.

## Future Improvements

Future versions of FredASM could include:

- Additional conditional jumps such as greater-than and less-than
- More memory
- Additional data types
- Comments inside `.fred` source files
- More arithmetic instructions
- An assembler that converts FredASM source code into its binary representation