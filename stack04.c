#include<stdio.h>
#include<string.h>
#define SIZE 100

int main(){
    char stack[SIZE];
    char expr[100];
    int top = -1;
    
    printf("Enter expression: ");
    scanf("%s", expr);
    
    for(int i = 0; i < strlen(expr); i++){  // ✅ FIXED: < not <=
        char ch = expr[i];
        
        // Opening bracket - PUSH
        if(ch == '(' || ch == '{' || ch == '['){
            top++;
            stack[top] = ch;
        }
        // Closing bracket - CHECK
        else if(ch == ')' || ch == '}' || ch == ']'){
            if(top == -1){
                printf("Not balanced (too many closing)\n");
                return 0;
            }
            
            char last = stack[top];
            top--;
            
            // Check if they match
            if((last == '(' && ch != ')') ||
               (last == '{' && ch != '}') ||  // ✅ FIXED: compare { with }
               (last == '[' && ch != ']')) {  // ✅ FIXED: compare [ with ]
                printf("Not balanced (mismatch)\n");
                return 0;
            }
        }
        // Ignore other characters
    }
    
    // Check after processing ALL characters
    if(top == -1){
        printf("Balanced!\n");
    }
    else{
        printf("Not balanced (too many opening)\n");
    }
    
    return 0;
}
