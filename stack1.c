#include<stdio.h>
#define SIZE 5

struct stack{
int s[SIZE];
int top;
}st;
int stack_size(){
int count =0;
st.s[0] =1;
st.s[1]=2;
st.s[2]=3;
st.s[3]=4;
st.top =3;
int i=0;
for(i=0;i<st.top; i++){
count++;
}
return count;
}

int main(){
st.top=-1;
printf(" The stack size is:  %d" , stack_size());
printf("\n");
return 0;
}
