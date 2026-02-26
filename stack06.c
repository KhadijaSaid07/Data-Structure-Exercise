#include <stdio.h>
#define SIZE 100

int main() {
    int stack[SIZE];
    int top = -1;
    int num, remainder;
    
    printf("Enter a decimal number: ");
    scanf("%d", &num);
    
    printf("\nConverting %d to binary...\n\n", num);
    
    // Step 1: Push remainders onto stack
    while(num > 0) {
        remainder = num % 2;     // Get remainder (0 or 1)
        top++;
        stack[top] = remainder;
        printf("%d ÷ 2 = %d remainder %d → Pushed %d\n", 
               num, num/2, remainder, remainder);
        num = num / 2;            // Divide number by 2
    }
    
    // Step 2: Pop to get binary number
    printf("\nBinary: ");
    while(top >= 0) {
        printf("%d", stack[top]);
        top--;
    }
    printf("\n");
    
    return 0;
}
