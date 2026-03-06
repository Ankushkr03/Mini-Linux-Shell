# 🐧 Mini Linux Shell

A lightweight Unix shell written in C that demonstrates core Operating System concepts — **process management**, **system calls**, **inter-process communication**, and **command parsing**.

## ✨ Features

| Feature | Description |
|---------|-------------|
| **Shell Loop** | Continuous prompt → read → parse → execute cycle |
| **Built-in Commands** | `cd`, `exit`, `history`, `help` |
| **External Commands** | Runs any program via `fork()` + `execvp()` |
| **Pipes** | `cmd1 \| cmd2 \| cmd3` — multi-stage pipelines |
| **Background Jobs** | `command &` — non-blocking execution |
| **Command History** | Stores last 100 commands |
| **Signal Handling** | `Ctrl+C` won't kill the shell; `Ctrl+D` exits gracefully |
| **Colored Prompt** | Shows current working directory |

## 🔧 System Calls Used

```
fork()    →  Create child process
execvp()  →  Execute program
waitpid() →  Wait for process / reap zombies
pipe()    →  Create inter-process pipe
dup2()    →  Redirect stdin/stdout
chdir()   →  Change directory
signal()  →  Register signal handlers
```

## 📁 Project Structure

```
Mini-Linux-Shell/
├── shell.c       # Main shell loop, prompt, signal handling
├── parser.c      # Tokenisation, pipe & background detection
├── parser.h      # Parser data structures
├── builtins.c    # cd, exit, history, help
├── builtins.h    # Builtins interface
├── executor.c    # fork/exec/wait, pipes, background jobs
├── executor.h    # Executor interface
├── Makefile      # Build system
└── README.md     # This file
```

## 🚀 Build & Run

```bash
# Compile
make

# Run the shell
./mini-shell

# Clean build artifacts
make clean
```

## 💡 Usage Examples

```bash
# Basic commands
mini-shell> ls -la
mini-shell> pwd
mini-shell> echo Hello World

# Change directory
mini-shell> cd Documents
mini-shell> cd          # goes to $HOME

# Pipes
mini-shell> ls | grep .c
mini-shell> cat shell.c | head -10
mini-shell> ps aux | grep bash | wc -l

# Background processes
mini-shell> sleep 5 &

# History
mini-shell> history

# Help
mini-shell> help

# Exit
mini-shell> exit
```

## 🧠 Concepts Demonstrated

- **Process Creation & Execution** — `fork()` + `exec()` model
- **Process Synchronisation** — parent waiting for child with `waitpid()`
- **Inter-Process Communication** — pipes connecting stdout → stdin
- **Zombie Prevention** — `WNOHANG` reaping of background processes
- **Signal Handling** — graceful handling of `SIGINT` / `SIGTSTP`
- **File System Navigation** — `chdir()` for directory changes
