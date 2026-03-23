#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h> 

#define INPUT_LENGTH 1000
#define CACHE_MEMORY 100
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
int PRIORITY_BIT = 0;
int token_counter = 0;

bool is_success = false;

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
    is_success = true;
}

void parse() {
    for (int i = 0; i < token_counter; i++) {
        if (i % 2 == 0) 
        { 
            if (tokens[i].type != INT) 
            {
                printf("Syntax Error: Expected Number at index [%d]\n", i);
                is_success = false;
                return;
            }
        } 
        else 
        { 
            if (tokens[i].type != OPERATOR) 
            {
                printf("Syntax Error: Expected Operator at index [%d]\n", i);
                is_success = false;
                return;
            }
        }
    }
}

int add(int *a, int *b){

    while (*b != 0){
        int carry = *a & *b;
        *a ^= *b;
        *b = carry << 1;
    }

    return *a;
}

void sub(int *a, int *b){

    printf("%d", *a - *b);
}

void interpreter(char *input) {
    Tokenize(input); 
    parse();
    if (!is_success) return;


    int result = tokens[0].value;

    for (int i = 1; i < token_counter; i += 2) {
        char op = tokens[i].operator_value;
        int next_val = tokens[i+1].value;

        if (op == '+') 
        {
            result = add(&result, &next_val);
        } 
        else if (op == '-') 
        {
            result = result - next_val;
        }
    }

    printf("Result: %d\n", result);
}

int main() 
{
    char input_buffer[INPUT_LENGTH];
    while (true) {
        printf(">>> ");
        if (fgets(input_buffer, INPUT_LENGTH, stdin) == NULL) break;
        
        interpreter(input_buffer); 
        if(is_success == false){
            break;
        }
    }

    return 0;
}