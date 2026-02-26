#include <stdio.h>
#include <string.h>
#include <ctype.h>  // for isdigit()
#define SIZE 100

int stack[SIZE];
int top = -1;

void push(int val) {
    if(top < SIZE - 1)
        stack[++top] = val;
}

int pop() {
    if(top >= 0)
        return stack[top--];
    return 0;
}

int main() {
    char postfix[SIZE];
    int i, a, b, result;
    
    printf("Enter postfix expression: ");
    scanf("%s", postfix);
    
    for(i = 0; i < strlen(postfix); i++) {
        char ch = postfix[i];
        
        // If character is a digit (0-9)
        if(isdigit(ch)) {
            push(ch - '0');  // Convert char to int
            printf("Pushed: %c\n", ch);
        }
        // If character is an operator
        else {
            // POP two numbers
            b = pop();  // Second operand
            a = pop();  // First operand
            
            printf("Popped: %d and %d, ", a, b);
            
            // Apply operator
            switch(ch) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                default: result = 0;
            }
            
            push(result);
            printf("pushed: %d\n", result);
        }
    }
    
    result = pop();
    printf("\nFinal Result: %d\n", result);
    
    return 0;
}
