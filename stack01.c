#include<stdio.h>
#define SIZE 5

int stack[SIZE];
int top = -1;

int isFull(){
return top == SIZE - 1;
}

int isEmpty(){
return top == -1;
}

void push(int value){
if(isFull()){
printf("The stack is Fully ..cnnot push %d\n " , value);
return;
}
else{
top++;
stack[top]= value;
printf(" You pushed %d  successfully\n" ,value);
}
}

int pop(){
if(isEmpty()){
printf("The stack is empty.. cannot pop\n");
return -1;
}
else{
int value = stack[top];
top--;
return value;
}
}

int peek(){
if(isEmpty()){
printf("The stack is Empty\n");
return -1;
}
else{
return stack[top];
}
}
void display(){
if(isEmpty()){
printf("The stack is empty\n");
return;
}
else{
printf("The stack element is: ");
for(int i = top; i>=0; i--){
printf("%d " , stack[i]);
}
printf("\n");
}
}

int main(){
int choice;
int value;
printf("Enter your choice:\n 1.Push\n 2.Pop\n 3.Peek\n 4.Display\n 5.Exit\n");
scanf("%d" ,&choice);
while(choice != 5){
switch(choice){
case 1:
	printf("Enter value to push: ");
	scanf("%d" ,&value);
	push(value);
	break;
case 2:
	int popped = pop();
	if(popped != -1){
	printf("The popped item is: %d\n" , popped);
	}
	break;
case 3:
	int topValue = peek();
	if(topValue != -1){
	printf("The peek/top value is: %d\n" ,topValue);
	}
	break;
case 4:
	display();
	break;
case 5:
	printf("Exiting...\n");
	break;
default:
	printf("Invalid input try again..\n");
}
printf("Do you want to continue enter choice to satisfy your action or enter 5 to exit: ");
scanf("%d" ,&choice);
}
return 0;
}
