#include<stdio.h>
#include<stdlib.h>
#include <stdbool.h>
#define BUFF_SIZE 1024

char *bs_read_lines();
void bs_loop();
bool kill_terminal(char *buffer, size_t characters);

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

    printf("You have written %zu characters\n", characters);
    printf("%s\n", buffer);

    return buffer;
}

bool kill_terminal(char *buffer, size_t characters){
    if (characters == 5){
        if (buffer[0] == 'e'){
            if(buffer[1] == 'x'){
                if(buffer[2] == 'i'){
                    if(buffer[3] == 't'){
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void bs_loop(){
    printf("Bash Shell Script - Small - All rights reserved\n");

    while(1){
        bs_read_lines();
    }
    
}