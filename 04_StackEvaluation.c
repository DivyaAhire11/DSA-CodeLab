/* Write a program to implement stack as an ADT. Use this ADT to perform
expression conversion and evaluation. (Infix – Postfix) */

#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

// Stack ADT
char stack[MAX];
int top = -1;

// Push Operation
void push(char ch)
{
    stack[++top] = ch;
}
char pop()
{
    if (top == -1)
    {
        printf("Stack Underflow\n");
        return '\0';
    }
    return stack[top--];
}
char peek()
{
    if (top == -1)
        return '\0';

    return stack[top];
}
int isEmpty()
{
    return top == -1;
}

int precedence(char ch)
{
    if (ch == '^')
        return 3;
    if (ch == '*' || ch == '/')
        return 2;
    if (ch == '+' || ch == '-')
        return 1;

    return 0;
}

void infixToPostfix(char infix[])
{
    char postfix[MAX];
    int j = 0;
    top = -1; // Reset stack for new operation

    for (int i = 0; infix[i] != '\0'; i++) // give infix expression one by one read and check for the operator and operands
    {
        char ch = infix[i];

        if (isalnum(ch))
            postfix[j++] = ch;

        else if (ch == '(') // if opening bracket push it to stack
            push(ch);
        else if (ch == ')')
        {                                       // if closing bracket
            while (!isEmpty() && peek() != '(') // pop all operators from stack until opening bracket is found
                postfix[j++] = pop();

            pop(); // Remove '(' from stack
        }
        else
        {
            while (!isEmpty() && precedence(peek()) >= precedence(ch) && !(ch == '^' && peek() == '^')) // pop all operators from stack with higher or equal precedence
                postfix[j++] = pop();

            push(ch);  // Push current operator to stack
        }
    }
    while (!isEmpty()) // pop all remaining operators from stack
    {
        postfix[j++] = pop();
    }
    postfix[j] = '\0'; // Null terminate the postfix expression
    printf("Postfix Expression: %s\n", postfix);
}

void evaluatePostfix(char postfix[])
{
    int S[MAX], T = -1; // Stack for evaluation , T is top of stack

    for (int i = 0; postfix[i] != '\0'; i++) //read postfix expression one by one
    {
        char ch = postfix[i];

        if (isdigit(ch)) 
            S[++T] = ch - '0'; // Convert char to int

        else
        {
            int val2 = S[T--]; // Pop the top 2 elements
            int val1 = S[T--];

            switch (ch)
            {
            case '+':
                S[++T] = val1 + val2;
                break;
            case '-':
                S[++T] = val1 - val2;
                break;
            case '*':
                S[++T] = val1 * val2;
                break;
            case '/':
             if(val2 == 0){
                    printf("Error: Division by zero is not allowed.\n");
                    return;
                 }
                S[++T] = val1 / val2;
                break;
            case '^':
                 S[++T] = (int)pow(val1, val2);
                 break;
            }
        }
    }
    printf("Result of Postfix Evaluation : %d\n", S[T]);
}

// Main
int main()
{
    int choice;
    char infix[MAX], postfix[MAX];

    do
    {
        printf("\n--------Stack Evaluation Menu--------\n");
        printf("1. Infix to Postfix Conversion\n");
        printf("2. Postfix Evaluation\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter Infix Expression: ");
            scanf("%s", infix);
            infixToPostfix(infix);
            break;
        case 2:
            printf("Enter Postfix Expression:");
            scanf("%s", postfix);
            evaluatePostfix(postfix);
            break;
        case 3:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid choice!");
        }

    } while (choice != 3);

    return 0;
}
