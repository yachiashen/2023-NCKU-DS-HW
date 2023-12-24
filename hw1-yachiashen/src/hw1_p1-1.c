#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 150

char stack[MAX];
int top = -1;

void push(char ch){
    top++;
    stack[top] = ch;
}

char pop(void){
    return stack[top--];
}

int isOperator(char ch){
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/');
}
int getPrecedence(char operator){
    if (operator == '+' || operator == '-')
        return 1;
    if (operator == '*' || operator == '/')
        return 2;
    return 0; // for non-operators
}
int main(int argc, const char * argv[]){
    char input[MAX]={}, output[MAX]={};
    //fgets(input, MAX, stdin);
	//int length = strlen(input)-1;  測資沒有換行符號所以WA
	scanf("%s",input);
	int length = strlen(input);
    
    int i=0, j=0;

    for(i=0 ; i<length ; i++){
        if(input[i] == ' ' || input[i] == '\t'){
            continue;
        }
        else if(isOperator(input[i])){
            while(top >= 0 && stack[top] != '(' && getPrecedence(stack[top]) >= getPrecedence(input[i])) {
                output[j] = pop();
                j++;
            }
            push(input[i]);
        }
        else if(input[i] == '('){
            push(input[i]);
        }
        else if(input[i] == ')'){
            while(top >= 0 && stack[top] != '('){
                output[j] = pop();
                j++;
            }
            if(top >= 0 && stack[top] == '('){
                top--;
            }
        }
        else if(isalnum(input[i])){
            output[j] = input[i];
            j++;
        }
    }
    
    while(top >= 0){
        output[j] = pop();
        j++;
    }
    
    output[j] = '\0';
    
    printf("%s\n", output);
    return 0;
}

