# Basic Shell

A small experimental shell written in C. It currently demonstrates a simple interactive read loop: display a prompt, read a line from standard input, report its length, and print the entered text.

## Current features

- Interactive `> ` prompt
- Reads user input with POSIX `getline()`
- Displays the number of characters entered
- Echoes the entered line back to the terminal
- Exits when the user enters `exit`
- Handles allocation failure when creating the input buffer

## Requirements

- A C compiler such as GCC or Clang
- A POSIX-compatible environment

> `getline()` is a POSIX function, so the project is intended for Linux and other POSIX systems.

## Build

From the project directory, compile `main.c`:

```bash
gcc main.c -o main
```

For stricter warnings during development:

```bash
gcc -Wall -Wextra -Wpedantic main.c -o main
```

## Run

```bash
./main
```

The shell will start and wait for input:

```text
Bash Shell Script - Small - All rights reserved
> hello
You have written 6 characters
hello

> exit
```

The character count includes the newline produced when Enter is pressed.

## Project structure

```text
main.c  - Source code for the basic shell loop
main    - Compiled executable (if already built)
README.md
```

## How it works

1. `bs_loop()` starts the shell and repeatedly calls `bs_read_lines()`.
2. `bs_read_lines()` allocates a buffer and reads a line using `getline()`.
3. The entered line and its character count are printed.
4. `kill_terminal()` checks whether the input is `exit` (including the trailing newline) and stops the program.
5. `parse_commands()` divides each line into individual commands using `strtok()`.

## Known limitations

This is an early prototype and is not yet a complete shell. It does not currently:

- Execute external commands
- Parse arguments or quoted text
- Support pipes, redirects, environment variables, or shell operators
- Maintain command history
- Implement built-in commands beyond `exit`
- Handle signals such as `Ctrl+C`
- Add or remove newline characters before processing input

## Roadmap

The next stages could include:

- Parsing input into command and arguments
- Using `fork()` and `exec()` to run external programs
- Waiting for child processes
- Adding useful built-in commands
- Supporting command history and line editing
- Adding pipes and file redirection

## Cleaning up

Delete the compiled executable with:

```bash
rm -f main
```

## License

This project currently has no license file. All rights reserved status may be subject to change in a future release.
