# Mini Shell (msh) - Custom Shell Implementation

A lightweight custom shell (Mini Shell) implemented in **C** that mimics core functionalities of a Linux shell like bash. This project demonstrates deep understanding of process management, inter-process communication, signal handling, and job control.

## Features

### Core Shell Features
- **Customizable Prompt**: Change prompt using `PS1=NEW_PROMPT` (no spaces allowed around `=`).
- **Command Execution**:
  - Built-in commands
  - External commands (using `execvp`)
- **Pipe Support**: Full support for multiple pipes (`|`).
  - Example: `ls -l | grep txt | wc -l`

### Special Variables
- `echo $$` → Prints PID of the shell
- `echo $?` → Prints exit status of the last command
- `echo $SHELL` → Prints shell path

### Built-in Commands
- `exit` - Exit the shell
- `cd <directory>` - Change directory
- `pwd` - Print working directory
- `clear` - Clear the terminal screen
- `echo` - Basic echo support with special variables

### Job Control & Background Processes
- Run processes in background using `&` (e.g., `sleep 10 &`)
- `jobs` - List all stopped and running background jobs
- `fg` - Bring the most recent job to foreground
- `bg` - Resume a stopped job in background

### Signal Handling
- **Ctrl + C** (`SIGINT`): Interrupt foreground process
- **Ctrl + Z** (`SIGTSTP`): Stop foreground process and add to job list
- **SIGCHLD**: Handle background process termination


## Files Description

| File                  | Description |
|----------------------|-----------|
| `main.c`             | Entry point of the shell |
| `input_scan.c`       | Handles user input scanning and command dispatching |
| `functions.c`        | Contains command type checking and execution logic |
| `pipes.c`            | Implements piping functionality for multiple commands |
| `signal.c`           | Signal handlers for SIGINT, SIGTSTP, SIGCHLD |
| `linked_list.c`      | Singly Linked List for managing background jobs |
| `header.h`           | Header file with macros, structures, and prototypes |
| `external_commands.txt` | List of supported external commands |

## How to Compile and Run

### Compilation
gcc -o msh main.c input_scan.c functions.c pipes.c signal.c linked_list.c

### Run
./msh

### Technologies Used
Language: C
System Calls: fork(), execvp(), pipe(), dup2(), waitpid(), kill(), signal()
Data Structure: Singly Linked List (for job management)
IPC: Pipes for command chaining

### Learning Outcomes
This project helped me understand:
* Process creation and management
* Inter-Process Communication using pipes
* Signal handling in Unix-like systems
* Job control and background/foreground process management
* File descriptor manipulation (dup2)
