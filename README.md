# Mini Shell (C++)

A minimal Unix-like shell written in C++ for learning purposes.
Demonstrates how basic shells work using Unix system calls such as fork, exec, and wait.

## Features
- Built-in commands:
  - cd
  - exit
- Command parsing
- Process creation using fork()
- Program execution using execvp()
- Parent process synchronization using waitpid()


## Example
- myshell> ls
- myshell> pwd
- myshell> cd ..
- myshell> exit


## How it works
1. The shell prints a prompt and waits for user input
2. The input line is split into command and arguments
3. Built in commands (cd, exit) are handled by the shell
4. For other commands:
   - fork() creates a child process
   - the child process runs the program using execvp()
   - the parent process waits using waitpid()


## Future improvements
Possible extensions:
- Pipes (|)
- Input/output redirection (>, <)
- Command history


