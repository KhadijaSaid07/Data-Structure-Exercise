#include <stdio.h>
#include <string.h>
#define SIZE 100

int main() {
    char stack[SIZE];
    int top = -1;
    char infix[SIZE], postfix[SIZE];
    int i, j = 0;
    
    printf("Enter infix: ");
    scanf("%s", infix);
    
    for(i = 0; i < strlen(infix); i++) {
        char ch = infix[i];
        
        // 1. If operand (A-Z) → add to output
        if(ch >= 'A' && ch <= 'Z') {
            postfix[j++] = ch;
        }
        // 2. If '(' → push to stack
        else if(ch == '(') {
            stack[++top] = ch;
        }
        // 3. If ')' → pop until '('
        else if(ch == ')') {
            while(top >= 0 && stack[top] != '(') {
                postfix[j++] = stack[top--];
            }
            top--; // Remove '('
        }
        // 4. If operator (+, -, *, /)
        else {
            // While stack has higher precedence operator
            while(top >= 0 && 
                  ((stack[top] == '*' || stack[top] == '/') && (ch == '+' || ch == '-') ||
                   (stack[top] == '+' || stack[top] == '-') && (ch == '+' || ch == '-'))) {
                postfix[j++] = stack[top--];
            }
            stack[++top] = ch;
        }
    }
    
    // Pop remaining operators
    while(top >= 0) {
        postfix[j++] = stack[top--];
    }
    
    postfix[j] = '\0';
    printf("Postfix: %s\n", postfix);
    
    return 0;
}
