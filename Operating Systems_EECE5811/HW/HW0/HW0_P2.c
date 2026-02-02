#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

uint8_t MAX = 100;
uint8_t stack[100];
int8_t top = -1;

void push(int data) {
    assert(top < MAX-1); //check for stack overflow
    top++;
    stack[top] = data;
    printf("Pushed Data: %d\n", data);          
    }


int pop() {
    assert(top >= 0); //check for underflow
    printf("Popped Data: %d\n", stack[top]);
    top--;
    return stack[top+1];
}

int main()
{

    for (int i=0; i<5; i++) {
        push(i*10);
    }    

    for (int i=0; i<5; i++) {
        pop();

    }
return 0;

}
