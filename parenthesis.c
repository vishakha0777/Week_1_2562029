#include <stdio.h>
#include <string.h>

#define MAX 50

char stack[MAX];
int top = -1;

//Push operation
int push(char ch) {
    if (top == MAX - 1) {
        printf("Error: Can't push into stack (Stack Overflow)\n");
        return 0;
    }
    stack[++top] = ch;
    return 1;
}

// Pop operation
int pop(char *ch) {
    if (top == -1) {
        printf("Error: Can't pop from stack (Stack Underflow)\n");
        return 0;
    }
    *ch = stack[top--];
    return 1;
}

// Matching the brackets 
int match(char open, char close) {
    if (open == '(' && close == ')') return 1;
    if (open == '{' && close == '}') return 1;
    if (open == '[' && close == ']') return 1;
    return 0;
}

// Parenthesis Balance check
int isBalanced(char exp[]) {
    top = -1;
    char open;

    for (int i = 0; exp[i] != '\0'; i++) {

        char ch = exp[i];

        // Opening bracket
        if (ch == '(' || ch == '{' || ch == '[') {

            if (!push(ch))
                return 0;//if push operation fails(stack overflow) , Expression is invalid
        }

        // Closing bracket
        else if (ch == ')' || ch == '}' || ch == ']') {

            if (!pop(&open))
                return 0;  //if pop operation fails(stack underflow) , Expression is invalid
            if (!match(open, ch)) {
                printf("Error: Brackets do not match\n");
                return 0;
            }
        }
    }

    //if Stack is not empty at end
    if (top != -1) {
        printf("Error: Stack not empty, opening bracket missing\n");
        return 0;
    }

    return 1;
}

int main() {
    char exp[MAX];

    while (1) {
        printf("\nEnter expression (type 'exit' to quit): ");
        fgets(exp, MAX, stdin);

        exp[strcspn(exp, "\n")] = '\0';

        if (strcmp(exp, "exit") == 0) {
            printf("Program exited.\n");
            break;
        }

        if (isBalanced(exp))
            printf("Expression is VALID\n");
        else
            printf("Expression is INVALID\n");
    }

    return 0;
}