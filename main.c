#include<stdio.h>
#include<stdlib.h>
#include <stdbool.h>
#include<string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define BUFF_SIZE 1024

char *bs_read_lines();
void bs_loop();
bool kill_terminal(char *buffer, size_t characters);
char **parse_commands(char *buffer);
int launch_command(char **args);

void main(int argc, char *argv[]){
    bs_loop();
}

char *bs_read_lines(){
    char *buffer;
    size_t buffSize = BUFF_SIZE;
    size_t characters;

    buffer = (char *)malloc(buffSize * sizeof(char));

    if (buffer == NULL){
        perror("Unable to allocate buffer");
        exit(1);
    }
    printf("> ");
    characters = getline(&buffer, &buffSize, stdin);

    if(kill_terminal(buffer, characters)){
        exit(1);
    }

    char **args = parse_commands(buffer);
    // launch_command(args);
    free(buffer);
    return buffer;
}

bool kill_terminal(char *buffer, size_t characters){
    if (characters == 5){
        if (buffer[0] == 'e' && buffer[1] == 'x' && buffer[2] == 'i' && buffer[3] == 't'){
            return true;
        }
    }
    return false;
}

char **parse_commands(char *buffer){
    int buffSize = BUFF_SIZE;
    int position = 0;
    char **commands = malloc(buffSize * sizeof(char*));
    char *command;

    if (command == NULL){
        perror("Unable to allocate buffer");
        exit(1);
    }

    command = strtok(buffer, " ");
    while (command != NULL) {
        commands[position] = command;
        position ++;

        if(position >= buffSize){
            buffSize += buffSize;

            commands = realloc(commands, buffSize * sizeof(char*));

            if (!commands) {
                perror("Unable to allocate buffer");
                exit(1);
            }
        }
        
        // Subsequent calls: pass NULL to continue parsing the same string
        command = strtok(NULL, " ");
    }

    commands[position] = NULL;
    return commands;
}

int launch_command(char **args){
    pid_t pid, wpid;
    int status;

    pid = fork();
    if(pid == 0){
        if (execvp(args[0], args) == -1){
            perror("Execvp failed");
        }
    }else if(pid < 0){
        perror("Error forking");
    }else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        }while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

void bs_loop(){
    printf("Bash Shell Script - Small - All rights reserved\n");

    while(1){
        bs_read_lines();
    }
    
}