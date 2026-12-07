#include <stdio.h>
int main()
{
    int a, b;
    char op;

    printf("Enter operator (+,-,*,/): ");
    scanf(" %c", &op);

    printf("Enter two numbers: ");
    scanf("%d%d", &a, &b);

    switch(op)
    {
        case '+': printf("%d", a+b); break;
        case '-': printf("%d", a-b); break;
        case '*': printf("%d", a*b); break;
        case '/':
            if(b != 0)
                printf("%d", a/b);
            else
                printf("Cannot divide by zero");
            break;
        default: printf("Invalid Operator");
    }

    return 0;
}