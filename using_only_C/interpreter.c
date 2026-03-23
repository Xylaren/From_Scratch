#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h> 

#define INPUT_LENGTH 1000
#define CACHE_MEMORY 1200
#define INT 1
#define OPERATOR 0
#define MAX_TOKENS 100

typedef struct {
    int type;
    char operator_value; 
    int value;
} Token;

Token tokens[MAX_TOKENS]; 

int current_pos = 0; 
int CACHE[CACHE_MEMORY];
int PRIORITY_BIT = 0;
int token_counter = 0;

bool is_sucess = false;

void Tokenize(char *input) {
    char c;
    token_counter = 0;
    
    for (int i = 0; i < (int)strlen(input); i++) {
       
        c = input[i];
        
        if (c == ' ' || c == '\n' || c == '\r'){
            token_counter = token_counter;
            continue;
        }
        if(token_counter < 0) token_counter = 0;

        if (c >= '0' && c <= '9') 
        {
            tokens[token_counter].type = INT;
            tokens[token_counter].value = c - '0';

        } 
        else 
        {
            tokens[token_counter].type = OPERATOR;
            tokens[token_counter].operator_value = c;
        }
        token_counter++;
    }
    is_sucess = true;
}

void parse(int type){
    for(int i = 0; i < token_counter; i++){
        if(tokens[i].type != type && i != 1){
            printf("Syntax Error: Unexpected Token Type Received. Expected type = [%d] at index [%d] of input stream\n", INT, i);
        }
        else if(tokens[1].type != OPERATOR && i == 1){
            printf("Syntax Error: Unexpected Token Type Received. Expected type = [%d] at index [%d] of input stream\n", INT, i);
        }
    }
}

void interpreter(char *input) {
    Tokenize(input); 
    parse(INT);
    for(int i = 0; i < token_counter; i++){
        if(tokens[i].type == INT){
            printf("type = %d   value = %d\n", tokens[i].type, tokens[i].value);
        }
        else if(tokens[i].type == OPERATOR){
            printf("type = %d   value = %c\n", tokens[i].type, tokens[i].operator_value);
        }
        
    }
    
}

int main() 
{
    char input_buffer[INPUT_LENGTH];
    while (true) {
        printf(">>> ");
        if (fgets(input_buffer, INPUT_LENGTH, stdin) == NULL) break;
        
        interpreter(input_buffer); 
        if(is_sucess == false){
            break;
        }
    }

    return 0;
}