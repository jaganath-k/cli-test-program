# CLI Test Program

A simple command-line interface program written in C with comprehensive test suite.

## Features
- `ls` - List directory contents
- `cd` - Change directory  
- `pwd` - Print working directory
- `cat` - Display file contents
- `help` - Show help menu
- `exit` - Exit program

## Files
- `test.c` - Main CLI program
- `standalone_test.c` - Complete test suite
- `.gitignore` - Git ignore rules

## Compilation
```bash
gcc test.c -o cli_program
gcc standalone_test.c -o standalone_test
