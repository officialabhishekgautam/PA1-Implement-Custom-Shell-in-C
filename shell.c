#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

const char *supportedCMDS[] = {"ls","cd","help","exit",NULL};
char shellPRE[4] = ":) ";

void processTREE(const char *cmd) {
    char cwd[1024];
    pid_t pid=getpid();
    pid_t ppid=getppid();
    
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("\nProcess info for '%s':\n", cmd);
        printf("Child PID: %d\n", pid);
        printf("Parent PID: %d\n", ppid);
        printf("Current working DIR: %s\n\n", cwd);
    }
}

int onlySupported(const char *cmd){
    if (cmd[0] == '.' && cmd[1] == '/') {
        return 1;
    }
    for(int i=0; supportedCMDS[i]!=NULL; i++){
        if(strcmp(cmd, supportedCMDS[i]) == 0){
            return 1;
        }
    }
    return 0;
}

void lsCMD(){
    pid_t pid=fork();

    if (pid==0){
        processTREE("ls");
        execlp("ls","ls",NULL);
        perror("'ls can't be executed");
        exit(EXIT_FAILURE);
    }
    else if (pid>0){
        int check;
        waitpid(pid, &check, 0);
        if (WIFEXITED(check) && WEXITSTATUS(check) == 0) {
            strcpy(shellPRE, ":) ");
        } else {
            strcpy(shellPRE, ":( ");
        }
    }
    else {
        perror("Fork Failed! process not created for some reason");
        strcpy(shellPRE,":( ");
    }
}

void cdCMD(const char *callPATH) {
    if(callPATH==NULL || strcmp(callPATH, "")==0){
        printf("Error: Please specify the directory [ cd path ]\n");
        strcpy(shellPRE, ":( ");
        return;
    }
    if(chdir(callPATH)==0){
        printf("DIR changed to: %s\n", callPATH);
        strcpy(shellPRE, ":)");
        char cwd[1024];
        if(getcwd(cwd, sizeof(cwd))!=NULL) {
            printf("Current DIR is: %s\n", cwd);
        } else {
            perror("Error getting current DIR");
            strcpy(shellPRE, ":( ");
        }  
    }
}

void help() {
    printf("Supported commands:\n");
    printf("  ls      : list all stuff in current DIR\n");
    printf("  cd      : Change directory [ cd <path> ]\n");
    printf("  help    : help in commands\n");
    printf("  exit    : Exit from shell\n");
    printf("  ./<program> <args> : Run custom c executable file\n");
    printf("  Input redirection:  ./<program> < input.txt\n");
    printf("  Output redirection: ./<program> > output.txt\n");
    processTREE("help");
    strcpy(shellPRE, ":)");
}

void exitfun() {
    printf("Sayonara!\n");
    exit(0);
}

void executePROG(char *args[], char *inFILE, char *outFILE) {
    pid_t pid=fork();

    if (pid == 0) {
        processTREE(args[0]);

        if (inFILE!=NULL) {
            int fd=open(inFILE, O_RDONLY);
            if (fd==-1) {
                perror("Input file error!");
                exit(EXIT_FAILURE);
            }
            
            char buffer[256];
            ssize_t bytesREAD=read(fd, buffer, sizeof(buffer) - 1);
            if (bytesREAD>0) {
                buffer[bytesREAD]='\0';
                buffer[strcspn(buffer, "\n")] = '\0';
                args[1] = strdup(buffer);
            }
            close(fd);
        }

        if (outFILE!=NULL) {
            int fd=open(outFILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd==-1) {
                perror("Output file error!");
                exit(EXIT_FAILURE);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        execvp(args[0], args);
        perror("Error in executing program :(");
        exit(EXIT_FAILURE);
    } else if (pid>0) {
        int status;
        waitpid(pid, &status, 0);
        strcpy(shellPRE, WIFEXITED(status) && WEXITSTATUS(status) == 0 ? ":) " : ":( ");
    } else {
        perror("Fork failed!");
        strcpy(shellPRE, ":( ");
    }
}

int main() {
    char input[1024];
    help();

    while (1) {
        printf("%s", shellPRE);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nError reading input. Exiting.\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) continue;

        char *cmdArgs[100] = {NULL};
        char *inFILE = NULL;
        char *outFILE = NULL;
        int argCount = 0;
        
        char *part = strtok(input, " ");
        while (part != NULL && argCount < 63) {
            if (strcmp(part, "<")==0) {
                part=strtok(NULL, " ");
                if (part) {
                    inFILE=strdup(part);
                }
            }
            else if (strcmp(part, ">")==0) {
                part=strtok(NULL, " ");
                if (part) {
                    outFILE=strdup(part);
                }
            }
            else {
                cmdArgs[argCount++]=strdup(part);
            }
            part=strtok(NULL, " ");
        }
        cmdArgs[argCount]=NULL;

        if (cmdArgs[0]==NULL) continue;

        if (!onlySupported(cmdArgs[0])) {
            printf("Error: Unsupported command '%s'\n", cmdArgs[0]);
            strcpy(shellPRE, ":( ");
            continue;
        }

        if (strcmp(cmdArgs[0], "exit") == 0) {
            exitfun();
        } else if (strcmp(cmdArgs[0], "ls") == 0) {
            lsCMD();
        } else if (strcmp(cmdArgs[0], "cd") == 0) {
            cdCMD(cmdArgs[1]);
        } else if (strcmp(cmdArgs[0], "help") == 0) {
            help();
        } else if (cmdArgs[0][0] == '.' && cmdArgs[0][1] == '/') {
            if (inFILE && argCount == 1) {
                cmdArgs[1] = NULL;
            }
            executePROG(cmdArgs, inFILE, outFILE);
        }

        for (int i = 0; i < argCount; i++) {
            free(cmdArgs[i]);
        }
        if (inFILE) free(inFILE);
        if (outFILE) free(outFILE);
    }

    return 0;
}