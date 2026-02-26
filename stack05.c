#include <stdio.h>
#include <string.h>
#define SIZE 100

int main() {
    char stack[SIZE];
    char str[SIZE];
    int top = -1;
    
    printf("Enter string: ");
    scanf("%s", str);
    
    // PUSH with trace
    printf("\nPUSHING:\n");
    for(int i = 0; i < strlen(str); i++) {
        top++;
        stack[top] = str[i];
        printf("Pushed '%c', Stack: ", str[i]);
        for(int j = top; j >= 0; j--)
            printf("%c ", stack[j]);
        printf("\n");
    }
    
    // POP with trace
    printf("\nPOPPING:\nResult: ");
    while(top >= 0) {
        printf("%c", stack[top]);
        top--;
    }
    printf("\n");
    
    return 0;
}
