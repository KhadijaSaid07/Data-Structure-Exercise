#include<stdio.h>
#define SIZE 5
int stack[SIZE],top = -1;
struct stack {
int s[SIZE];
int top;
}st;

int stackFull(){
  if((st.top)== SIZE -1)
  {
      return 1;
  }else{
      return 0;
      }
  
}
//add items
void push (int item){
if(stackFull()){
printf("the stack is full");
}else{
st.top ++;
st.s[st.top] =item;
}
}

int stackEmpty(){
if((st.top)==-1){
return 1;
}else{
return 0;
}
}
//display(retrieve) OR delete
int pop(){
if(stackEmpty()){
printf("stack is empty");
return -1;
}
else{

int item;
item = st.s[st.top];// s[size]
st.top --;
return item;
}
}
//peak or top
void peak(){
printf("The peak item is: ");
int item = st.s[st.top];
printf("%d\n",item);
}

//display
void display() {
if (stackEmpty()) {
printf("Stack is empty\n");
} else
{
printf("Stack elements is: ");
for (int i = 0; i <= st.top; i++) {
printf("%d ", st.s[i]);
}
printf("\n"); }
}
//decimal to binary
void decimalToBinary(int num){
  st.top = -1;
  if(num==0){
  printf("Binary: 0\n");
  return;
  }
  while(num>0){
  push(num%2);
  num=num/2;
  }
  printf("Binary number is: ");
  while(!stackEmpty()){
  printf("%d",pop());
  }
  printf("\n");
  }

int main(){
st.top = -1;
//using switch
int result;
printf("choose an action to do \n 1. push\n 2. pop \n 3. display the stack \n 4. find peak element \n 5. change decimal into binarry \n 6. exit \n ");
scanf("%d", &result);
while(result!=6){
switch(result){
case 1:
	printf("Enter number to push\n");
	int x;
	scanf("%d",&x);
	push(x);
	break;
case 2:
	printf("The popped number is: ");
	printf("%d\n", pop());
	break;
case 3:
	display();
	break;
case 4:
	peak();
	break;
case 5:
        printf("Enter number to convert decimal into binary\n");
        int d;
        scanf("%d",&d);
        decimalToBinary(d);
        break;
default:
	printf("Out of range...!! or enter number 0 to exit \n");
}
	printf("Do you want to continue, enter any number to satisfy action of the menu or enter five to exit: ");
	scanf("%d", &result);
}
return 0;
}

