/*#include <stdio.h>
#include <string.h>
int k = 0, z = 0, i = 0, j = 0, c = 0;
char a[16], ac[20], stk[15], act[10];
void check();
int main()
{

    puts("GRAMMAR is E->E+E \n E->E*E \n E->(E) \n E->id");
    puts("enter input string ");
    gets(a);
    c = strlen(a);
    strcpy(act, "SHIFT->");
    puts("stack \t input \t action");
    for (k = 0, i = 0; j < c; k++, i++, j++)
    {
        if (a[j] == 'i' && a[j + 1] == 'd')
        {
            stk[i] = a[j];
            stk[i + 1] = a[j + 1];
            stk[i + 2] = '\0';
            a[j] = ' ';
            a[j + 1] = ' ';
            printf("\n$%s\t%s$\t%sid", stk, a, act);
            check();
        }
        else
        {
            stk[i] = a[j];
            stk[i + 1] = '\0';
            a[j] = ' ';
            printf("\n$%s\t%s$\t%ssymbols", stk, a, act);
            check();
        }
    }
}
void check()
{
    strcpy(ac, "REDUCE TO E");
    for (z = 0; z < c; z++)
        if (stk[z] == 'i' && stk[z + 1] == 'd')
        {
            stk[z] = 'E';
            stk[z + 1] = '\0';
            printf("\n$%s\t%s$\t%s", stk, a, ac);
            j++;
        }
    for (z = 0; z < c; z++)
        if (stk[z] == 'E' && stk[z + 1] == '+' && stk[z + 2] == 'E')
        {
            stk[z] = 'E';
            stk[z + 1] = '\0';
            stk[z + 2] = '\0';
            printf("\n$%s\t%s$\t%s", stk, a, ac);
            i = i - 2;
        }
    for (z = 0; z < c; z++)
        if (stk[z] == 'E' && stk[z + 1] == '*' && stk[z + 2] == 'E')
        {
            stk[z] = 'E';
            stk[z + 1] = '\0';
            stk[z + 1] = '\0';
            printf("\n$%s\t%s$\t%s", stk, a, ac);
            i = i - 2;
        }
    for (z = 0; z < c; z++)
        if (stk[z] == '(' && stk[z + 1] == 'E' && stk[z + 2] == ')')
        {
            stk[z] = 'E';
            stk[z + 1] = '\0';
            stk[z + 1] = '\0';
            printf("\n$%s\t%s$\t%s", stk, a, ac);
            i = i - 2;
        }
}*/

/* simple_shift_reduce.c
   Simple, readable shift-reduce demo for grammar:
     E -> E + E | E * E | ( E ) | id
   Build & run, enter input like:  id+id*id
*/

/* fixed_shift_reduce.c
   Simple shift-reduce demo for grammar:
     E -> E + E | E * E | ( E ) | id
   Usage: enter input like id+id or id+id*id (no spaces)
*/

#include <stdio.h>
#include <string.h>

// Grammar:
// E -> E + E | E * E | ( E ) | i

char input[100];
char stack[100];
int top = -1;
int pos = 0;

void print_state(const char *action) {
    printf("%-10s %-10s %s\n", (top >= 0 ? stack : ""), (input + pos), action);
}

void shift() {
    stack[++top] = input[pos++];
    stack[top + 1] = '\0';  // null-terminate stack string
}

int reduce() {
    // i -> E
    if (top >= 0 && stack[top] == 'i') {
        stack[top] = 'E';
        return 1;
    }
    // E + E -> E
    if (top >= 2 && stack[top-2] == 'E' && stack[top-1] == '+' && stack[top] == 'E') {
        top -= 2;
        stack[top] = 'E';
        stack[top + 1] = '\0';
        return 1;
    }
    // E * E -> E
    if (top >= 2 && stack[top-2] == 'E' && stack[top-1] == '*' && stack[top] == 'E') {
        top -= 2;
        stack[top] = 'E';
        stack[top + 1] = '\0';
        return 1;
    }
    // ( E ) -> E
    if (top >= 2 && stack[top-2] == '(' && stack[top-1] == 'E' && stack[top] == ')') {
        top -= 2;
        stack[top] = 'E';
        stack[top + 1] = '\0';
        return 1;
    }
    return 0;  // no reduction possible
}

int main() {
    printf("Enter input (use i for identifiers, +, *, (), no spaces): ");
    scanf("%s", input);

    pos = 0; top = -1;
    stack[0] = '\0';

    printf("\n%-10s %-10s %s\n", "STACK", "INPUT", "ACTION");

    while (input[pos] != '\0') {
        shift();
        print_state("SHIFT");

        // Reduce repeatedly as long as possible
        while (reduce()) {
            print_state("REDUCE");
        }
    }

    // Final reductions in case stack still has reducible patterns
    while (reduce()) {
        print_state("REDUCE");
    }

    // Acceptance check
    if (top == 0 && stack[0] == 'E') {
        printf("\nAccepted!\n");
    } else {
        printf("\nRejected!\n");
    }

    return 0;
}

