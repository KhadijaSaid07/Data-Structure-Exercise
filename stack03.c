#include<stdio.h>
#define SIZE 10

int stack1[SIZE];
int top1 = -1;

int stack2[SIZE];
int top2 = -1;

int stackR[SIZE];
int topR = -1;

void push1(int value){
if(top1 == SIZE -1){
printf("The stack is full\n");
return;
}
else{
top1++;
stack1[top1] = value;
}
}

void push2(int value){
if(top2 == SIZE -1){
printf("The stack is Full\n");
return;
}
else{
top2++;
stack2[top2]=value;
}
}

void pushResult(int value){
if(topR == SIZE - 1){
printf("The stack is full cannot push %d\n " ,value); 
return;
}
else{
topR++;
stackR[topR] = value;
}
}

int pop1(){
if(top1== -1){
printf("The stack is empty\n");
return -1;
}
else{
int value = stack1[top1];
top1--;
return value;
}
}

int pop2(){
if(top2 == -1){
printf("The stack is Empty\n");
return -1;
}
else{
int value = stack2[top2];
top2--;
return value;
}
}

int peek1(){
if(top1 == -1){
printf("The stack is empty\n");
return -1;
}
else{
return  stack1[top1];
}
}
int peek2(){
if(top2 == -1){
printf("The stack is empty\n");
return -1;
}
else{
return stack2[top2];
}
}
void mergeStack(){
topR = -1;
	while(top1 >= 0 && top2 >= 0){
	if(peek1() > peek2()){
	pushResult(pop1());
	}
	else{
	pushResult(pop2());
	}
	}
while(top1>= 0){
	pushResult(pop1());
}
while(top2>=0){
	pushResult(pop2());
}
printf("The stack merged successfully\n");
}

void displayall(){
printf("stack1\n");
if(top1== -1){
printf("The stack is empty\n");
}
else{
for (int i = top1; i >= 0; i--){
printf("%d " , stack1[i]);
}
printf("\n");
}

printf("stack2\n");
if(top2== -1){ 
printf("The stack is empty\n");
}
else{
for(int i =top2; i>=0;i--){
printf("%d " ,stack2[i]);
}
printf("\n");
}

printf("Result\n");
if(topR== -1){ 
printf("The stack is empty\n");
}
else{
for(int i = topR; i>=0;i--){
printf("%d " , stackR[i]);
}
printf("\n");
}
}

int main(){
int choice;
int  value;
printf("Enter choice: \n 1.Push at stack1\n 2.Push at stack2\n 3.DisplayAll\n 4.Merge stack\n 5.Exit\n");
scanf("%d" , &choice);
while(choice != 5){
switch(choice){
case 1:
	printf("Enter value to push: ");
	scanf("%d" ,&value);
	push1(value);
	break;
case 2:
	printf("Enter value to push: ");
        scanf("%d" ,&value);
        push2(value);
        break;
case 3:
	displayall();
	break;
case 4:
	mergeStack();
	displayall();
	break;
case 5:
	printf("Exiting\n");
	break;
default:
	printf("Invalid choice .. try again\n");
}
printf("Enter your choice to continue or enter 5 to exit ");
scanf("%d" ,&choice);
}
}
