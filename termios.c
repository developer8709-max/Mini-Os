#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define MAX 1024
#define MAX_ARGS 100
#define OWNER_PASS "Murari1"

// Log user activity
void log_user(char *username) {
    FILE *fp = fopen("users.log", "a");
    if (fp != NULL) {
        time_t now = time(NULL);
        fprintf(fp, "%s - %s", username, ctime(&now));
        fclose(fp);
    }
}

// Show users
void show_users() {
    FILE *fp = fopen("users.log", "r");
    if (fp == NULL) {
        printf("No users found.\n");
        return;
    }

    char line[256];
    printf("\n===== USER LOG =====\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    printf("====================\n");

    fclose(fp);
}

// Parse input
void parse_input(char *input, char **args) {
    int i = 0;
    char *token = strtok(input, " ");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

// Built-in commands
int handle_builtin(char **args, int isOwner) {
    if (args[0] == NULL) return 1;

    // exit
    if (strcmp(args[0], "exit") == 0) {
        printf("Exiting Mini OS...\n");
        exit(0);
    }

    // cd
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL) {
            printf("cd: missing argument\n");
        } else if (chdir(args[1]) != 0) {
            perror("cd failed");
        }
        return 1;
    }

    // pwd
    if (strcmp(args[0], "pwd") == 0) {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("%s\n", cwd);
        return 1;
    }

    // show users (only owner)
    if (strcmp(args[0], "showusers") == 0) {
        if (isOwner) {
            show_users();
        } else {
            printf("Access Denied! Only owner can view users.\n");
        }
        return 1;
    }

    return 0;
}

int main() {
    char input[MAX], *args[MAX_ARGS];
    char choice[10], password[50], username[50];
    int isOwner = 0;

    printf("\n=== 🔷 Welcome to Mini OS Shell 🔷 ===\n");

    // Owner login
    printf("Are you Owner? (yes/no): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0;

    if (strcmp(choice, "yes") == 0) {
        printf("Enter Password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = 0;

        if (strcmp(password, OWNER_PASS) == 0) {
            printf("✅ Access Granted (Owner Mode)\n");
            isOwner = 1;
            show_users();
        } else {
            printf("❌ Wrong Password! Switching to User Mode...\n");
        }
    }

    // Username input
    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    log_user(username);

    // Shell loop
    while (1) {
        printf("%s@mini-os> ", username);
        fflush(stdout);

        if (!fgets(input, MAX, stdin)) break;
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0) continue;

        parse_input(input, args);

        if (handle_builtin(args, isOwner)) continue;

        // Background process check
        int background = 0;
        int i = 0;
        while (args[i] != NULL) i++;

        if (i > 0 && strcmp(args[i - 1], "&") == 0) {
            background = 1;
            args[i - 1] = NULL;
        }

        pid_t pid = fork();

        if (pid == 0) {
            if (execvp(args[0], args) < 0) {
                perror("Command failed");
            }
            exit(1);
        } 
        else if (pid > 0) {
            if (!background) {
                waitpid(pid, NULL, 0);
            } else {
                printf("[Running in background | PID: %d]\n", pid);
            }
        } 
        else {
            perror("Fork failed");
        }
    }

    return 0;
}
