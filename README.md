# AI Shell - Enhanced CLI Program

A comprehensive command-line interface program written in C with full filesystem manipulation capabilities and test suite.
## Features

### Core Commands
- `help` - Display help menu
- `exit` - Exit the shell

### Filesystem Navigation
- `ls [dir] [-l] [-a]` - List directory contents with options for long format and hidden files
- `cd [dir]` - Change directory
- `pwd` - Print current working directory

### File Operations
- `cat <file>` - Display file contents
- `cp <src> <dst> [-r] [-i]` - Copy files and directories (recursive, interactive)
- `mv <src> <dst> [-i]` - Move/rename files (interactive)
- `rm <file> [-r] [-i]` - Remove files and directories (recursive, interactive)

### Directory Operations
- `mkdir <dir> [-p]` - Create directories (with parent creation)
- `rmdir <dir>` - Remove empty directories

### File Information & Manipulation
- `touch <file>` - Create empty file or update timestamp
- `stat <file>` - Show detailed file information
- `fd <pattern> [dir]` - Find files matching pattern (recursive search)
## Files

### Source Code
- `aishell.c` - Original CLI program with basic commands (ls, cd, pwd, cat, help, exit)
- `aishell_complete.c` - Enhanced CLI program with all filesystem manipulation commands
- `standalone_test.c` - Test suite for basic CLI commands

### Test Files
- `test_aishell_complete.sh` - Bash test script for complete aishell program

### Executables
- `aishell` - Compiled from aishell.c or aishell_complete.c
- `standalone_test` - Compiled from standalone_test.c
## Compilation
- `gcc aishell.c -o aishell`
- `gcc aishell_complete.c -o aishell`
### Basic Version (aishell.c)

