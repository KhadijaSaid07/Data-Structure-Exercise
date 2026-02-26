#include <stdio.h>
#include <string.h>
#define SIZE 100

int main() {
    char stack[SIZE];
    int top = -1;
    char in[SIZE], out[SIZE];
    int i, j = 0;
    
    printf("Enter: ");
    scanf("%s", in);
    
    for(i = 0; i < strlen(in); i++) {
        char c = in[i];
        
        // CASE 1: Operand (A,B,C...) → OUTPUT
        if(c >= 'A' && c <= 'Z') {
            out[j++] = c;
        }
        
        // CASE 2: Opening bracket → PUSH
        else if(c == '(') {
            stack[++top] = c;
        }
        
        // CASE 3: Closing bracket → POP until '('
        else if(c == ')') {
            while(top >= 0 && stack[top] != '(') {
                out[j++] = stack[top--];
            }
            top--; // Remove '('
        }
        
        // CASE 4: Operator (+,-,*,/)
        else {
            // * and / have higher precedence than + and -
            if(c == '*' || c == '/') {
                // If top is * or /, pop it first
                while(top >= 0 && (stack[top] == '*' || stack[top] == '/')) {
                    out[j++] = stack[top--];
                }
            }
            else { // + or -
                // Pop any +, -, *, / from stack
                while(top >= 0 && stack[top] != '(') {
                    out[j++] = stack[top--];
                }
            }
            stack[++top] = c;
        }
    }
    
    // Pop everything left
    while(top >= 0) {
        out[j++] = stack[top--];
    }
    
    out[j] = '\0';
    printf("Postfix: %s\n", out);
    
    return 0;
}
