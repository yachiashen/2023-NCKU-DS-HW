#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 150

char stack[MAX];
char input[MAX]={}, output[MAX]={};
int top = -1;

void push(char *ch ,int i){
    top++;
    strncpy(stack+top, ch, i);
}

char pop(void){
    return stack[top--];
}

int isOperator(char ch){
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/');
}

char *catenation(char *ch1, char *ch2, char *ch3){
    strncat(output, ch1, 1);
    strncat(output, ch2, strlen(ch2));
    strncat(output, ch3, strlen(ch3));
    return output;
}


int main(int argc, const char * argv[]){
	scanf("%s",input);
    int length = strlen(input);
    //fgets(input, MAX, stdin);
    //int length = strlen(input)-1;
    int count[MAX]={};     //stack's num
    count[1] = 1;
    count[2] = 2;
    
    int i=0, k=0;
    for (i=0 ; i<length ; i++){
        count[0] = 0;
        char operand1[MAX]={}, operand2[MAX]={};
        int temp = strlen(output);
        
        if(input[i] == ' ' || input[i] == '\t'){
            continue; // Ignore white spaces
        }
        else if(isOperator(input[i])){
            strncpy(operand2, stack+count[k-1], temp);
            strncpy(operand1, stack+count[k-2], count[k-1]-count[k-2]);
            
            memset(output, 0, MAX);
            
            catenation(input+i, operand1, operand2);
            top = top-temp-(count[k-1]-count[k-2]);
            push(output, strlen(output));
            count[k-2] = top;
            top = top+temp+count[k-1]-count[k-2];
            k = k-2;
            k++;
        }
        else if(isalnum(input[i])){
            push(input+i, 1);
            memset(output, 0, MAX);
            strncpy(output, input+i, 1);
            if(i>0){
                count[k] = top;
            }
            k++;
        }
    }
    
    stack[i+1] = '\0';
    printf("%s\n", stack);
    return 0;
}

