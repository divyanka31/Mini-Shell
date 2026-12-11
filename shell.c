
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>

#define MAX_INPUT 1024
#define MAX_ARGS  100

int main() {

    char input[MAX_INPUT];
    char *args[MAX_ARGS];
    char cwd[PATH_MAX];

    printf("================================\n");
    printf("         MINI SHELL\n");
    printf("================================\n");

    while (1) {

        // Display current directory
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("\n%s $ ", cwd);
        } else {
            printf("mini-shell $ ");
        }

        // Read user command
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nExiting shell...\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        // Split command into arguments
        int count = 0;
        char *token = strtok(input, " \t");

        while (token != NULL && count < MAX_ARGS - 1) {
            args[count++] = token;
            token = strtok(NULL, " \t");
        }

        args[count] = NULL;

        // Ignore empty commands
        if (count == 0) {
            continue;
        }

        // Exit command
        if (strcmp(args[0], "exit") == 0) {
            printf("Thank you for using Mini Shell!\n");
            break;
        }

        // Change directory command
        if (strcmp(args[0], "cd") == 0) {

            char *path = args[1];

            if (path == NULL) {
                path = getenv("HOME");
            }

            if (path == NULL || chdir(path) != 0) {
                perror("cd");
            }

            continue;
        }

        // Print working directory
        if (strcmp(args[0], "pwd") == 0) {

            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                printf("%s\n", cwd);
            } else {
                perror("pwd");
            }

            continue;
        }

        // Create child process
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
        }

        else if (pid == 0) {

            // Execute system command
            execvp(args[0], args);

            perror("Command execution failed");
            exit(EXIT_FAILURE);
        }

        else {

            // Parent waits for child process
            waitpid(pid, NULL, 0);
        }
    }

    return 0;
}
