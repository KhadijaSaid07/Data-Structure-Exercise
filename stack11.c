#include <stdio.h>
#define SIZE 100

int main() {
    int arr[SIZE], nge[SIZE];
    int stack[SIZE];
    int top = -1;
    int n;
    
    printf("Enter number of elements: ");
    scanf("%d", &n);
    
    printf("Enter %d elements: ", n);
    for(int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    // Process from right to left
    for(int i = n-1; i >= 0; i--) {
        // Pop smaller elements from stack
        while(top >= 0 && stack[top] <= arr[i]) {
            top--;
        }
        
        // If stack empty, no greater element
        if(top == -1) {
            nge[i] = -1;
        }
        else {
            nge[i] = stack[top];
        }
        
        // Push current element
        stack[++top] = arr[i];
    }
    
    // Print result
    printf("\nArray:    ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    
    printf("\nNext Greater: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", nge[i]);
    }
    printf("\n");
    
    return 0;
}
