#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <fcntl.h>
#include <pwd.h>
#include <grp.h>
#include <utime.h>
#include <fnmatch.h>

// Function prototypes
void print_help();
void execute_ls(char **args);
void execute_cd(char **args);
void execute_pwd();
void execute_cat(char **args);
void execute_cp(char **args);
void execute_mv(char **args);
void execute_rm(char **args);
void execute_mkdir(char **args);
void execute_rmdir(char **args);
void execute_touch(char **args);
void execute_stat(char **args);
void execute_fd(char **args);
void print_usage(char *program_name);

#define MAX_INPUT_LENGTH 1024
#define MAX_ARGS 64
#define DELIMITERS " \t\r\n\a"

// Helper function prototypes
int copy_file(const char *src, const char *dst, int interactive);
int copy_directory(const char *src, const char *dst, int interactive, int recursive);
void remove_file_or_dir(const char *path, int recursive, int interactive);
void print_file_info(const char *path);
void find_files(const char *dir, const char *pattern, int depth);

int main(void)
{
    char input[MAX_INPUT_LENGTH];
    char *args[MAX_ARGS];
    char *token;
    int status = 1; // 1 means continue, 0 means exit

    printf("AI Shell - Enhanced CLI\n");
    printf("Type 'help' for available commands, 'exit' to quit\n\n");

    while (status) {
        printf("aishell> ");
        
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
            printf("Exiting AI Shell...\n");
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
        else if (strcmp(args[0], "cp") == 0) {
            execute_cp(args);
        }
        else if (strcmp(args[0], "mv") == 0) {
            execute_mv(args);
        }
        else if (strcmp(args[0], "rm") == 0) {
            execute_rm(args);
        }
        else if (strcmp(args[0], "mkdir") == 0) {
            execute_mkdir(args);
        }
        else if (strcmp(args[0], "rmdir") == 0) {
            execute_rmdir(args);
        }
        else if (strcmp(args[0], "touch") == 0) {
            execute_touch(args);
        }
        else if (strcmp(args[0], "stat") == 0) {
            execute_stat(args);
        }
        else if (strcmp(args[0], "fd") == 0) {
            execute_fd(args);
        }
        else {
            printf("Error: Unknown command '%s'\n", args[0]);
            print_usage("aishell");
        }
    }

    return 0;
}

// Function to display help menu
void print_help() {
    printf("\n=== Available Commands ===\n");
    printf("help                  - Display this help message\n");
    printf("exit                  - Exit the AI Shell\n");
    printf("ls [dir] [-l] [-a]    - List directory contents\n");
    printf("cd [dir]              - Change directory\n");
    printf("pwd                   - Print current working directory\n");
    printf("cat <file>            - Display file contents\n");
    printf("cp <src> <dst> [-r] [-i] - Copy files/directories\n");
    printf("mv <src> <dst> [-i]   - Move/rename files\n");
    printf("rm <file> [-r] [-i]   - Remove files/directories\n");
    printf("mkdir <dir> [-p]      - Create directories\n");
    printf("rmdir <dir>           - Remove empty directories\n");
    printf("touch <file>          - Create empty file / update timestamp\n");
    printf("stat <file>           - Show detailed file info\n");
    printf("fd <pattern> [dir]    - Find files matching pattern\n");
    printf("==========================\n\n");
}

// Enhanced ls command with -l and -a options
void execute_ls(char **args) {
    char *directory = ".";
    DIR *dir;
    struct dirent *entry;
    int show_all = 0;
    int long_format = 0;
    int arg_index = 1;

    // Parse arguments
    while (args[arg_index] != NULL) {
        if (strcmp(args[arg_index], "-a") == 0) {
            show_all = 1;
        } else if (strcmp(args[arg_index], "-l") == 0) {
            long_format = 1;
        } else if (strcmp(args[arg_index], "-h") == 0 || strcmp(args[arg_index], "--help") == 0) {
            printf("Usage: ls [directory] [-a] [-l]\n");
            printf("  -a: Show all files including hidden ones\n");
            printf("  -l: Use long listing format\n");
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
    errno = 0;
    
    if (long_format) {
        printf("%-10s %-8s %-8s %-10s %-20s %s\n", 
               "Permissions", "Owner", "Group", "Size", "Modified", "Name");
        printf("----------------------------------------------------------------\n");
    }
    
    while ((entry = readdir(dir)) != NULL) {
        // Skip hidden files unless -a flag is set
        if (!show_all && entry->d_name[0] == '.') {
            continue;
        }
        
        if (long_format) {
            char fullpath[1024];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", directory, entry->d_name);
            print_file_info(fullpath);
        } else {
            printf("%s\n", entry->d_name);
        }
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

// Function to execute cd command (unchanged)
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

// Function to execute pwd command (unchanged)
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

// Function to execute cat command (unchanged)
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

// Copy command implementation
void execute_cp(char **args) {
    if (args[1] == NULL || args[2] == NULL) {
        fprintf(stderr, "Error: cp requires source and destination\n");
        printf("Usage: cp <source> <destination> [-r] [-i]\n");
        return;
    }
    
    int recursive = 0;
    int interactive = 0;
    
    // Parse options
    for (int i = 3; args[i] != NULL; i++) {
        if (strcmp(args[i], "-r") == 0 || strcmp(args[i], "-R") == 0) {
            recursive = 1;
        } else if (strcmp(args[i], "-i") == 0) {
            interactive = 1;
        }
    }
    
    struct stat src_stat;
    if (stat(args[1], &src_stat) != 0) {
        fprintf(stderr, "Error: Cannot access source '%s' - %s\n", 
                args[1], strerror(errno));
        return;
    }
    
    if (S_ISDIR(src_stat.st_mode) && !recursive) {
        fprintf(stderr, "Error: '%s' is a directory (use -r to copy directories)\n", args[1]);
        return;
    }
    
    if (S_ISDIR(src_stat.st_mode)) {
        copy_directory(args[1], args[2], interactive, recursive);
    } else {
        copy_file(args[1], args[2], interactive);
    }
}

// Move command implementation
void execute_mv(char **args) {
    if (args[1] == NULL || args[2] == NULL) {
        fprintf(stderr, "Error: mv requires source and destination\n");
        printf("Usage: mv <source> <destination> [-i]\n");
        return;
    }
    
    int interactive = 0;
    
    // Parse options
    for (int i = 3; args[i] != NULL; i++) {
        if (strcmp(args[i], "-i") == 0) {
            interactive = 1;
        }
    }
    
    if (interactive) {
        printf("Move '%s' to '%s'? (y/n): ", args[1], args[2]);
        char response[10];
        fgets(response, sizeof(response), stdin);
        if (response[0] != 'y' && response[0] != 'Y') {
            printf("Move cancelled.\n");
            return;
        }
    }
    
    if (rename(args[1], args[2]) != 0) {
        fprintf(stderr, "Error: Cannot move '%s' to '%s' - %s\n", 
                args[1], args[2], strerror(errno));
    } else {
        printf("Successfully moved '%s' to '%s'\n", args[1], args[2]);
    }
}

// Remove command implementation
void execute_rm(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: rm requires at least one filename\n");
        printf("Usage: rm <file1> [file2] ... [-r] [-i]\n");
        return;
    }
    
    int recursive = 0;
    int interactive = 0;
    int file_start = 1;
    
    // Parse options
    for (int i = 1; args[i] != NULL; i++) {
        if (strcmp(args[i], "-r") == 0 || strcmp(args[i], "-R") == 0) {
            recursive = 1;
        } else if (strcmp(args[i], "-i") == 0) {
            interactive = 1;
        } else {
            file_start = i;
            break;
        }
    }
    
    // Process each file
    for (int i = file_start; args[i] != NULL; i++) {
        remove_file_or_dir(args[i], recursive, interactive);
    }
}

// Make directory command implementation
void execute_mkdir(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: mkdir requires directory name\n");
        printf("Usage: mkdir <directory> [-p]\n");
        return;
    }
    
    int create_parents = 0;
    
    // Parse options
    for (int i = 2; args[i] != NULL; i++) {
        if (strcmp(args[i], "-p") == 0) {
            create_parents = 1;
        }
    }
    
    if (create_parents) {
        // Simple implementation - in real system use mkdir -p
        char cmd[1024];
        snprintf(cmd, sizeof(cmd), "mkdir -p %s", args[1]);
        if (system(cmd) == 0) {
            printf("Created directory '%s' (with parents if needed)\n", args[1]);
        } else {
            fprintf(stderr, "Error: Failed to create directory '%s'\n", args[1]);
        }
    } else {
        if (mkdir(args[1], 0755) != 0) {
            fprintf(stderr, "Error: Cannot create directory '%s' - %s\n", 
                    args[1], strerror(errno));
        } else {
            printf("Created directory '%s'\n", args[1]);
        }
    }
}

// Remove directory command implementation
void execute_rmdir(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: rmdir requires directory name\n");
        printf("Usage: rmdir <directory>\n");
        return;
    }
    
    if (rmdir(args[1]) != 0) {
        fprintf(stderr, "Error: Cannot remove directory '%s' - %s\n", 
                args[1], strerror(errno));
        printf("Note: Directory must be empty. Use 'rm -r' for non-empty directories.\n");
    } else {
        printf("Removed directory '%s'\n", args[1]);
    }
}

// Touch command implementation
void execute_touch(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: touch requires filename\n");
        printf("Usage: touch <filename1> [filename2] ...\n");
        return;
    }
    
    for (int i = 1; args[i] != NULL; i++) {
        FILE *file = fopen(args[i], "a");
        if (file == NULL) {
            fprintf(stderr, "Error: Cannot touch file '%s' - %s\n", 
                    args[i], strerror(errno));
        } else {
            fclose(file);
            // Update timestamps
            utime(args[i], NULL);
            printf("Touched '%s'\n", args[i]);
        }
    }
}

// Stat command implementation
void execute_stat(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "Error: stat requires filename\n");
        printf("Usage: stat <filename>\n");
        return;
    }
    
    for (int i = 1; args[i] != NULL; i++) {
        printf("\n=== File info for '%s' ===\n", args[i]);
        print_file_info(args[i]);
    }
}

// Find (fd) command implementation
void execute_fd(char **args) {
    char *pattern = "*";
    char *directory = ".";
    
    if (args[1] == NULL) {
        printf("Usage: fd <pattern> [directory]\n");
        printf("Example: fd *.txt .\n");
        return;
    }
    
    pattern = args[1];
    
    if (args[2] != NULL) {
        directory = args[2];
    }
    
    printf("Searching for '%s' in '%s':\n", pattern, directory);
    printf("================================\n");
    find_files(directory, pattern, 0);
    printf("================================\n");
}

// Helper function: Copy file
int copy_file(const char *src, const char *dst, int interactive) {
    if (interactive) {
        struct stat dst_stat;
        if (stat(dst, &dst_stat) == 0) {
            printf("Overwrite '%s'? (y/n): ", dst);
            char response[10];
            fgets(response, sizeof(response), stdin);
            if (response[0] != 'y' && response[0] != 'Y') {
                printf("Copy cancelled.\n");
                return 0;
            }
        }
    }
    
    FILE *src_file = fopen(src, "rb");
    if (!src_file) {
        fprintf(stderr, "Error: Cannot open source file '%s' - %s\n", src, strerror(errno));
        return 0;
    }
    
    FILE *dst_file = fopen(dst, "wb");
    if (!dst_file) {
        fprintf(stderr, "Error: Cannot create destination file '%s' - %s\n", dst, strerror(errno));
        fclose(src_file);
        return 0;
    }
    
    char buffer[4096];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src_file)) > 0) {
        if (fwrite(buffer, 1, bytes, dst_file) != bytes) {
            fprintf(stderr, "Error: Write failed to '%s' - %s\n", dst, strerror(errno));
            fclose(src_file);
            fclose(dst_file);
            return 0;
        }
    }
    
    fclose(src_file);
    fclose(dst_file);
    
    // Copy file permissions
    struct stat src_stat;
    if (stat(src, &src_stat) == 0) {
        chmod(dst, src_stat.st_mode);
    }
    
    printf("Copied '%s' to '%s'\n", src, dst);
    return 1;
}

// Helper function: Copy directory
int copy_directory(const char *src, const char *dst, int interactive, int recursive) {
    // Create destination directory
    if (mkdir(dst, 0755) != 0) {
        if (errno != EEXIST) {
            fprintf(stderr, "Error: Cannot create directory '%s' - %s\n", dst, strerror(errno));
            return 0;
        }
    }
    
    DIR *dir = opendir(src);
    if (!dir) {
        fprintf(stderr, "Error: Cannot open source directory '%s' - %s\n", src, strerror(errno));
        return 0;
    }
    
    struct dirent *entry;
    int success = 1;
    
    while ((entry = readdir(dir)) != NULL) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        char src_path[1024];
        char dst_path[1024];
        snprintf(src_path, sizeof(src_path), "%s/%s", src, entry->d_name);
        snprintf(dst_path, sizeof(dst_path), "%s/%s", dst, entry->d_name);
        
        struct stat stat_buf;
        if (stat(src_path, &stat_buf) != 0) {
            fprintf(stderr, "Warning: Cannot stat '%s' - %s\n", src_path, strerror(errno));
            continue;
        }
        
        if (S_ISDIR(stat_buf.st_mode)) {
            if (recursive) {
                if (!copy_directory(src_path, dst_path, interactive, recursive)) {
                    success = 0;
                }
            }
        } else {
            if (!copy_file(src_path, dst_path, interactive)) {
                success = 0;
            }
        }
    }
    
    closedir(dir);
    
    if (success) {
        printf("Copied directory '%s' to '%s'\n", src, dst);
    }
    
    return success;
}

// Helper function: Remove file or directory
void remove_file_or_dir(const char *path, int recursive, int interactive) {
    struct stat path_stat;
    if (stat(path, &path_stat) != 0) {
        fprintf(stderr, "Error: Cannot access '%s' - %s\n", path, strerror(errno));
        return;
    }
    
    if (interactive) {
        printf("Remove '%s'? (y/n): ", path);
        char response[10];
        fgets(response, sizeof(response), stdin);
        if (response[0] != 'y' && response[0] != 'Y') {
            printf("Removal cancelled.\n");
            return;
        }
    }
    
    if (S_ISDIR(path_stat.st_mode)) {
        if (recursive) {
            // Recursive removal
            DIR *dir = opendir(path);
            if (!dir) {
                fprintf(stderr, "Error: Cannot open directory '%s' - %s\n", path, strerror(errno));
                return;
            }
            
            struct dirent *entry;
            int success = 1;
            
            while ((entry = readdir(dir)) != NULL) {
                if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
                    continue;
                }
                
                char sub_path[1024];
                snprintf(sub_path, sizeof(sub_path), "%s/%s", path, entry->d_name);
                remove_file_or_dir(sub_path, recursive, 0); // Don't ask for each file
            }
            
            closedir(dir);
            
            if (rmdir(path) != 0) {
                fprintf(stderr, "Error: Cannot remove directory '%s' - %s\n", path, strerror(errno));
                success = 0;
            }
            
            if (success) {
                printf("Removed directory '%s'\n", path);
            }
        } else {
            fprintf(stderr, "Error: '%s' is a directory (use -r to remove directories)\n", path);
        }
    } else {
        if (remove(path) != 0) {
            fprintf(stderr, "Error: Cannot remove file '%s' - %s\n", path, strerror(errno));
        } else {
            printf("Removed file '%s'\n", path);
        }
    }
}

// Helper function: Print file info (for ls -l and stat)
void print_file_info(const char *path) {
    struct stat stat_buf;
    if (stat(path, &stat_buf) != 0) {
        fprintf(stderr, "Error: Cannot stat '%s' - %s\n", path, strerror(errno));
        return;
    }
    
    // File type and permissions
    char permissions[11];
    permissions[0] = S_ISDIR(stat_buf.st_mode) ? 'd' : 
                     S_ISLNK(stat_buf.st_mode) ? 'l' : 
                     S_ISREG(stat_buf.st_mode) ? '-' : '?';
    
    permissions[1] = (stat_buf.st_mode & S_IRUSR) ? 'r' : '-';
    permissions[2] = (stat_buf.st_mode & S_IWUSR) ? 'w' : '-';
    permissions[3] = (stat_buf.st_mode & S_IXUSR) ? 'x' : '-';
    permissions[4] = (stat_buf.st_mode & S_IRGRP) ? 'r' : '-';
    permissions[5] = (stat_buf.st_mode & S_IWGRP) ? 'w' : '-';
    permissions[6] = (stat_buf.st_mode & S_IXGRP) ? 'x' : '-';
    permissions[7] = (stat_buf.st_mode & S_IROTH) ? 'r' : '-';
    permissions[8] = (stat_buf.st_mode & S_IWOTH) ? 'w' : '-';
    permissions[9] = (stat_buf.st_mode & S_IXOTH) ? 'x' : '-';
    permissions[10] = '\0';
    
    // Get owner and group names
    struct passwd *pw = getpwuid(stat_buf.st_uid);
    struct group *gr = getgrgid(stat_buf.st_gid);
    
    char owner[32];
    char group[32];
    snprintf(owner, sizeof(owner), "%s", pw ? pw->pw_name : "unknown");
    snprintf(group, sizeof(group), "%s", gr ? gr->gr_name : "unknown");
    
    // Format time
    char time_buf[32];
    struct tm *tm_info = localtime(&stat_buf.st_mtime);
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Get just the filename from path
    const char *filename = strrchr(path, '/');
    if (filename) {
        filename++;
    } else {
        filename = path;
    }
    
    printf("%-10s %-8s %-8s %10ld %-20s %s\n",
           permissions, owner, group, (long)stat_buf.st_size, time_buf, filename);
}

// Helper function: Find files recursively
void find_files(const char *dir, const char *pattern, int depth) {
    DIR *dp = opendir(dir);
    if (!dp) {
        if (errno != EACCES) {
            fprintf(stderr, "Error: Cannot open directory '%s' - %s\n", dir, strerror(errno));
        }
        return;
    }
    
    struct dirent *entry;
    while ((entry = readdir(dp)) != NULL) {
        // Skip . and ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir, entry->d_name);
        
        // Check if file matches pattern
        if (fnmatch(pattern, entry->d_name, 0) == 0) {
            // Indent based on depth
            for (int i = 0; i < depth; i++) {
                printf("  ");
            }
            printf("%s\n", full_path);
        }
        
        // Recursively search subdirectories
        struct stat stat_buf;
        if (stat(full_path, &stat_buf) == 0 && S_ISDIR(stat_buf.st_mode)) {
            find_files(full_path, pattern, depth + 1);
        }
    }
    
    closedir(dp);
}

// Function to display usage for wrong commands
void print_usage(char *program_name) {
    printf("\nUsage: Enter one of the following commands:\n");
    printf("  help                 - Show help menu\n");
    printf("  ls [dir] [-l] [-a]   - List directory contents\n");
    printf("  cd [dir]             - Change directory\n");
    printf("  pwd                  - Print working directory\n");
    printf("  cat <file>           - Display file contents\n");
    printf("  cp <src> <dst> [-r] [-i] - Copy files/directories\n");
    printf("  mv <src> <dst> [-i]  - Move/rename files\n");
    printf("  rm <file> [-r] [-i]  - Remove files/directories\n");
    printf("  mkdir <dir> [-p]     - Create directories\n");
    printf("  rmdir <dir>          - Remove empty directories\n");
    printf("  touch <file>         - Create empty file / update timestamp\n");
    printf("  stat <file>          - Show detailed file info\n");
    printf("  fd <pattern> [dir]   - Find files matching pattern\n");
    printf("  exit                 - Exit the program\n");
    printf("\nType 'help' for more detailed information.\n\n");
}
