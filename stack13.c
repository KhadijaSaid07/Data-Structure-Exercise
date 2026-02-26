#include <stdio.h>
#define SIZE 100

void nextGreater(int arr[], int n, int result[]) {
    int stack[SIZE];
    int top = -1;
    
    // Process from right to left
    for(int i = n-1; i >= 0; i--) {
        // Pop smaller elements
        while(top >= 0 && stack[top] <= arr[i]) {
            top--;
        }
        
        // If stack empty, no greater element
        if(top == -1) {
            result[i] = -1;
        } else {
            result[i] = stack[top];
        }
        
        // Push current element
        stack[++top] = arr[i];
    }
}

int main() {
    // Test Case 1
    int arr1[] = {4, 5, 2, 25};
    int n1 = 4;
    int res1[4];
    
    nextGreater(arr1, n1, res1);
    
    printf("Array:    ");
    for(int i = 0; i < n1; i++) printf("%d ", arr1[i]);
    printf("\nNGE:      ");
    for(int i = 0; i < n1; i++) printf("%d ", res1[i]);
    printf("\n\n");
    
    // Test Case 2
    int arr2[] = {11, 13, 21, 3};
    int n2 = 4;
    int res2[4];
    
    nextGreater(arr2, n2, res2);
    
    printf("Array:    ");
    for(int i = 0; i < n2; i++) printf("%d ", arr2[i]);
    printf("\nNGE:      ");
    for(int i = 0; i < n2; i++) printf("%d ", res2[i]);
    printf("\n");
    
    return 0;
}
