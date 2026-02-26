#include <stdio.h>
#define SIZE 10

int stack[SIZE] ,top =-1;
struct stack
{
    int s[SIZE];
    int top;
}st;

//Check if stack is Empty
int stackEmpty(){
    if(st.top == -1){
        return 1;
    }
    else{
        return 0;
    }
}
//Check if stack is Fully
int stackFully(){
    if(st.top == SIZE -1){
        return 1;
    }
    else{
        return 0;
    }
}
//Add items
void push(int item){
    if(stackFully()){
        printf("The stack is Fully\n");
    }
    else{
        st.top++;
        st.s[st.top]=item;
    }
}
//pop
int pop(){
    if(stackEmpty()){
        printf("The stack is Empty\n");
    }
    else{
        int item = st.s[st.top];
        st.top --;
        return item;
    }
}
//peek
void peek(){
    printf("The peeked item is: ");
    int item = st.s[st.top];
}

//display
void display(){
    if (stackEmpty()){
        printf("The stack is Empty\n");
    }
    else{
        printf("The stack element is: ");
        for(int i = 0; i <= st.top; i++){
            printf("%d" ,st.s[i]);
        }
        printf("\n");
    }
}
int main(){
    st.top = -1;
    int result;
    printf("Choose action to do \n 1.Push number\n 2.Pop number\n 3.Peek number\n 4.Display\n 5.Exit\n ");
    scanf("%d" , &result);
    while(result != 5){
        switch (result)
        {
            case 1:
            int x;
                printf("Enter number to push: ");
                scanf("%d" , &x);
                break;
            case 2:
                printf("The poped number is: ");
                printf("%d" ,pop());
                break;
            case 3:
                peek();        
                break;
            case 4:
                display();
                break;    
        default:
            printf("Out of range.. enter 5 to exit");
        }
        printf("Do want to continue ..Enter number according to menu or enter 5 to exit: ");
        scanf("%d" , &result);
    }
return 0;
}