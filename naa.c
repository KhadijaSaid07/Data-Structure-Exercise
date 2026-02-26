#include<stdio.h>
#define SIZE 3
int stack [SIZE];
int top = -1;
void push(int number)
{
if (top = = SIZE-1)
{
printf("stack is full");
}
else
{
top++;
stack[top] = number;
}
}
int pop()
{
if(top = = -1)
{
printf("stack is empty");
}
else
{
printf("stack[top--]");
}
}
void display()
{
if(top = = -1)
{
printf("stack is empty");
}
else
{
for(int i = top;i>=0;i--);
printf("stack[i]");
}
printf("/n");
}
int main()
{
int n,remeinder;
printf("Enter a decimal number");
scanf("%d",&n);
remeinder = n%2;
push(remeinder);
n = n/2;
}
printf("The binary is");
display();
return 0;
}
