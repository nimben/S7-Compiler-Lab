#include <stdio.h>
#include <string.h>

int main() {
    char exp[50];
    int temp = 1;  // temp variable number (t1, t2, ...)

    printf("INTERMEDIATE CODE GENERATION\n");
    printf("Enter the expression: ");
    scanf("%s", exp);

    printf("\nIntermediate code:\n");

    char tempExp[50];
    strcpy(tempExp, exp);  // copy of expression to modify

    // Step 1: handle * and /
    for (int i = 0; tempExp[i] != '\0'; i++) {
        if (tempExp[i] == '*' || tempExp[i] == '/') {
            printf("t%d = %c %c %c\n", temp, tempExp[i - 1], tempExp[i], tempExp[i + 1]);
            // replace this subexpression in tempExp with temporary variable
            tempExp[i - 1] = 't';       // left operand becomes 't'
            tempExp[i] = '0' + temp;    // operator becomes temp number (t1 -> '1')
            tempExp[i + 1] = '#';       // mark right operand as used
            temp++;
        }
    }

    // Step 2: handle + and -
    for (int i = 0; tempExp[i] != '\0'; i++) {
        if (tempExp[i] == '+' || tempExp[i] == '-') {
            // find left operand (skip '#')
            int l = i - 1;
            while (tempExp[l] == '#') l--;

            // find right operand (skip '#')
            int r = i + 1;
            while (tempExp[r] == '#') r++;

            // print intermediate code using previous temp variables
            char left[3], right[3];
            if (tempExp[l] == 't') sprintf(left, "t%d", tempExp[l+1]-'0');
            else sprintf(left, "%c", tempExp[l]);

            if (tempExp[r] == 't') sprintf(right, "t%d", tempExp[r+1]-'0');
            else sprintf(right, "%c", tempExp[r]);

            printf("t%d = %s %c %s\n", temp, left, tempExp[i], right);

            // update tempExp
            tempExp[l] = 't';
            tempExp[l+1] = '0' + temp;
            tempExp[i] = '#';
            tempExp[r] = '#';
            temp++;
        }
    }
    printf("%c = t%d", tempExp[0], temp-1);
    return 0;
}