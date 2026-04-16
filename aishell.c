#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>

// Function prototypes
void print_help();
void execute_ls(char **args);
void execute_cd(char **args);
void execute_pwd();
void execute_cat(char **args);
void print_usage(char *program_name);

#define MAX_INPUT_LENGTH 1024
#define MAX_ARGS 64
#define DELIMITERS " \t\r\n\a"

int main(void)
{
    char input[MAX_INPUT_LENGTH];
    char *args[MAX_ARGS];
    char *token;
    int status = 1; // 1 means continue, 0 means exit

    printf("Simple CLI Shell\n");
    printf("Type 'help' for available commands, 'exit' to quit\n\n");

    while (status) {
        printf("cli> ");
        
        // Get user input
        if (fgets(input, MAX_INPUT_LENGTH, stdin) == NULL) {
            printf("\n");
            break; // EOF (Ctrl+D)
        }

        // Parse input into tokens
        int arg_count = 0;
        token = strtok(input, DELIMITERS);
        
        while (token != NULL && arg_count < MAX_ARGS - 1) {
            args[arg_count++] = token;
            token = strtok(NULL, DELIMITERS);
        }
        args[arg_count] = NULL; // Null-terminate the argument array

        // Skip empty lines
        if (arg_count == 0) {
            continue;
        }

        // Check for built-in commands
        if (strcmp(args[0], "exit") == 0) {
            status = 0;
            printf("Exiting CLI shell...\n");
        } 
        else if (strcmp(args[0], "help") == 0) {
            print_help();
        }
        else if (strcmp(args[0], "ls") == 0) {
            execute_ls(args);
        }
        else if (strcmp(args[0], "cd") == 0) {
            execute_cd(args);
        }
        else if (strcmp(args[0], "pwd") == 0) {
            execute_pwd();
        }
        else if (strcmp(args[0], "cat") == 0) {
            execute_cat(args);
        }
        else {
            printf("Error: Unknown command '%s'\n", args[0]);
            print_usage("cli");
        }
    }

    return 0;
}

// Function to display help menu
void print_help() {
    printf("\n=== Available Commands ===\n");
    printf("help                  - Display this help message\n");
    printf("exit                  - Exit the CLI shell\n");
    printf("ls [directory]        - List files in current or specified directory\n");
    printf("cd [directory]        - Change to specified directory\n");
    printf("pwd                   - Print current working directory\n");
    printf("cat [file1] [file2]   - Display contents of one or more files\n");
    printf("==========================\n\n");
}

// Function to execute ls command
void execute_ls(char **args) {
    char *directory = ".";
    DIR *dir;
    struct dirent *entry;
    int show_all = 0;
    int arg_index = 1;

    // Parse arguments
    while (args[arg_index] != NULL) {
        if (strcmp(args[arg_index], "-a") == 0) {
            show_all = 1;
        } else if (strcmp(args[arg_index], "-h") == 0) {
            printf("Usage: ls [directory] [-a]\n");
            printf("  -a: Show all files including hidden ones\n");
            return;
        } else {
            // Assume this is a directory path
            directory = args[arg_index];
        }
        arg_index++;
    }

    dir = opendir(directory);
    if (dir == NULL) {
        fprintf(stderr, "Error: Cannot open directory '%s' - %s\n", 
                directory, strerror(errno));
        return;
    }

    printf("Contents of '%s':\n", directory);
    printf("===================\n");
    int count = 0;
    errno = 0; // Clear errno before readdir loop
    while ((entry = readdir(dir)) != NULL) {
        // Skip hidden files unless -a flag is set
        if (!show_all && entry->d_name[0] == '.') {
            continue;
        }

        printf("%s\n", entry->d_name);
        count++;
    }
    
    // Check if readdir encountered an error
    if (errno != 0) {
        fprintf(stderr, "Error reading directory '%s' - %s\n",
                directory, strerror(errno));
    }

    printf("===================\n");
    printf("Total: %d items\n\n", count);
    
    closedir(dir);
}

// Function to execute cd command
void execute_cd(char **args) {
    char *directory;
    
    if (args[1] == NULL) {
        // No directory specified, go to home directory
        directory = getenv("HOME");
        if (directory == NULL) {
            directory = ".";
        }
        printf("Changing to home directory: %s\n", directory);
    } 
    else if (strcmp(args[1], "~") == 0) {
        // Go to home directory
        directory = getenv("HOME");
        if (directory == NULL) {
            directory = ".";
        }
        printf("Changing to home directory: %s\n", directory);
    }
    else {
        directory = args[1];
    }

    if (chdir(directory) != 0) {
        fprintf(stderr, "Error: Cannot change to directory '%s' - %s\n", 
                directory, strerror(errno));
    } 
    else {
        printf("Successfully changed to directory: %s\n", directory);
    }
}

// Function to execute pwd command
void execute_pwd() {
    char cwd[1024];
    
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("Current directory: %s\n", cwd);
    } 
    else {
        fprintf(stderr, "Error: Cannot get current directory - %s\n", 
                strerror(errno));
    }
}

// Function to execute cat command
void execute_cat(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: cat requires at least one filename\n");
        printf("Usage: cat <filename1> [filename2] ...\n");
        return;
    }

    int i = 1;
    while (args[i] != NULL) {
        FILE *file = fopen(args[i], "r");
        
        if (file == NULL) {
            fprintf(stderr, "Error: Cannot open file '%s' - %s\n", 
                    args[i], strerror(errno));
            i++;
            continue;
        }

        printf("\n=== Contents of '%s' ===\n", args[i]);
        
        char buffer[1024];
        int line_num = 1;
        
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%4d: %s", line_num, buffer);
            line_num++;
        }
        
        printf("=== End of file '%s' ===\n\n", args[i]);
        
        fclose(file);
        i++;
    }
}

// Function to display usage for wrong commands
void print_usage(char *program_name) {
    printf("\nUsage: Enter one of the following commands:\n");
    printf("  help                 - Show help menu\n");
    printf("  ls [dir]             - List directory contents\n");
    printf("  cd [dir]             - Change directory\n");
    printf("  pwd                  - Print working directory\n");
    printf("  cat <file>           - Display file contents\n");
    printf("  exit                 - Exit the program\n");
    printf("\nType 'help' for more detailed information.\n\n");
}

