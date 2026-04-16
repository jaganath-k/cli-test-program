#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>

// ========== ORIGINAL CLI FUNCTIONS ==========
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

void execute_ls(char **args) {
    char *directory = ".";
    DIR *dir;
    struct dirent *entry;
    int show_all = 0;
    int arg_index = 1;

    while (args[arg_index] != NULL) {
        if (strcmp(args[arg_index], "-a") == 0) {
            show_all = 1;
        } else if (strcmp(args[arg_index], "-h") == 0) {
            printf("Usage: ls [directory] [-a]\n");
            printf("  -a: Show all files including hidden ones\n");
            return;
        } else {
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
    errno = 0;
    while ((entry = readdir(dir)) != NULL) {
        if (!show_all && entry->d_name[0] == '.') {
            continue;
        }
        printf("%s\n", entry->d_name);
        count++;
    }
    
    if (errno != 0) {
        fprintf(stderr, "Error reading directory '%s' - %s\n",
                directory, strerror(errno));
    }

    printf("===================\n");
    printf("Total: %d items\n\n", count);
    
    closedir(dir);
}

void execute_cd(char **args) {
    char *directory;
    
    if (args[1] == NULL) {
        directory = getenv("HOME");
        if (directory == NULL) {
            directory = ".";
        }
        printf("Changing to home directory: %s\n", directory);
    } 
    else if (strcmp(args[1], "~") == 0) {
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

// ========== TEST FUNCTIONS ==========
char original_cwd[1024];
char test_dir[1024] = "./test_cli_temp";

void create_test_files() {
    printf("Creating test environment...\n");
    
    if (mkdir(test_dir, 0755) != 0 && errno != EEXIST) {
        perror("Failed to create test directory");
        exit(1);
    }
    
    FILE *file1 = fopen("./test_cli_temp/test_file1.txt", "w");
    if (file1) {
        fprintf(file1, "This is test file 1.\n");
        fprintf(file1, "Line 2 of test file 1.\n");
        fclose(file1);
    }
    
    FILE *file2 = fopen("./test_cli_temp/test_file2.txt", "w");
    if (file2) {
        fprintf(file2, "This is test file 2.\n");
        fprintf(file2, "Multiple lines in file 2.\n");
        fprintf(file2, "Third line here.\n");
        fclose(file2);
    }
    
    FILE *hidden = fopen("./test_cli_temp/.hidden_file", "w");
    if (hidden) {
        fprintf(hidden, "This is a hidden file.\n");
        fclose(hidden);
    }
    
    printf("Test environment created.\n");
}

void cleanup_test_files() {
    printf("\nCleaning up test files...\n");
    
    remove("./test_cli_temp/test_file1.txt");
    remove("./test_cli_temp/test_file2.txt");
    remove("./test_cli_temp/.hidden_file");
    
    if (rmdir(test_dir) != 0) {
        printf("Note: Could not remove test directory (may not be empty)\n");
    }
    
    printf("Test files cleaned up.\n");
}

void test_ls_command() {
    char *args_normal[] = {"ls", "./test_cli_temp", NULL};
    char *args_all[] = {"ls", "./test_cli_temp", "-a", NULL};
    char *args_invalid[] = {"ls", "./nonexistent_dir", NULL};
    
    printf("  Testing ls normal (should show non-hidden files):\n");
    execute_ls(args_normal);
    
    printf("\n  Testing ls -a (should show all files including hidden):\n");
    execute_ls(args_all);
    
    printf("\n  Testing ls with invalid directory (should show error):\n");
    execute_ls(args_invalid);
}

void test_cd_command() {
    char *args_testdir[] = {"cd", "./test_cli_temp", NULL};
    char *args_invalid[] = {"cd", "./nonexistent_directory", NULL};
    char *args_noarg[] = {"cd", NULL};
    
    printf("  Current directory before tests: ");
    execute_pwd();
    
    printf("\n  Testing cd to test directory:\n");
    execute_cd(args_testdir);
    printf("  Directory after cd: ");
    execute_pwd();
    
    printf("\n  Testing cd with invalid directory:\n");
    execute_cd(args_invalid);
    
    printf("\n  Testing cd to home directory:\n");
    char *args_home[] = {"cd", "~", NULL};
    execute_cd(args_home);
    
    printf("\n  Testing cd without arguments (should go to home):\n");
    execute_cd(args_noarg);
    
    chdir(original_cwd);
}

void test_pwd_command() {
    printf("  Testing pwd command:\n");
    printf("  Current directory: ");
    execute_pwd();
}

void test_cat_command() {
    char *args_single[] = {"cat", "./test_cli_temp/test_file1.txt", NULL};
    char *args_multiple[] = {"cat", "./test_cli_temp/test_file1.txt", "./test_cli_temp/test_file2.txt", NULL};
    char *args_invalid[] = {"cat", "./test_cli_temp/nonexistent.txt", NULL};
    char *args_noarg[] = {"cat", NULL};
    
    printf("  Testing cat with single file:\n");
    execute_cat(args_single);
    
    printf("\n  Testing cat with multiple files:\n");
    execute_cat(args_multiple);
    
    printf("\n  Testing cat with nonexistent file (should show error):\n");
    execute_cat(args_invalid);
    
    printf("\n  Testing cat without arguments (should show error):\n");
    execute_cat(args_noarg);
}

void test_help_command() {
    printf("  Testing help command:\n");
    print_help();
}

// ========== MAIN TEST FUNCTION ==========
int main() {
    printf("=== CLI Program Test Suite ===\n\n");
    
    if (getcwd(original_cwd, sizeof(original_cwd)) == NULL) {
        perror("Failed to get current directory");
        return 1;
    }
    
    create_test_files();
    
    printf("1. Testing 'ls' command:\n");
    test_ls_command();
    
    printf("\n2. Testing 'cd' command:\n");
    test_cd_command();
    
    printf("\n3. Testing 'pwd' command:\n");
    test_pwd_command();
    
    printf("\n4. Testing 'cat' command:\n");
    test_cat_command();
    
    printf("\n5. Testing 'help' command:\n");
    test_help_command();
    
    cleanup_test_files();
    
    if (chdir(original_cwd) != 0) {
        perror("Failed to return to original directory");
    }
    
    printf("\n=== All Tests Completed ===\n");
    return 0;
}

