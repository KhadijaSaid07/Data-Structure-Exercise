#include <stdio.h>
#include <string.h>
#define SIZE 100

int main() {
    char stack[SIZE];
    char str[SIZE];
    int top = -1;
    int len, mid, i;
    
    printf("Enter a string: ");
    scanf("%s", str);
    
    len = strlen(str);
    mid = len / 2;  // Middle index
    
    printf("\nChecking if '%s' is a palindrome...\n\n", str);
    
    // Step 1: Push first half onto stack
    for(i = 0; i < mid; i++) {
        top++;
        stack[top] = str[i];
        printf("Pushed '%c', Stack: ", str[i]);
        for(int j = top; j >= 0; j--) 
            printf("%c ", stack[j]);
        printf("\n");
    }
    
    // Step 2: If odd length, skip middle character
    if(len % 2 == 1) {
        printf("Skipping middle character '%c'\n", str[mid]);
        mid++;  // Start comparing after middle
    }
    
    // Step 3: Compare second half with popped characters
    printf("\nComparing:\n");
    for(i = mid; i < len; i++) {
        char ch = stack[top];
        top--;
        printf("'%c' vs '%c' → ", str[i], ch);
        
        if(str[i] != ch) {
            printf("MISMATCH!\n");
            printf("\n❌ '%s' is NOT a palindrome!\n", str);
            return 0;
        }
        printf("MATCH\n");
    }
    
    printf("\n✅ '%s' is a PALINDROME!\n", str);
    return 0;
}
