#include<stdio.h>
#include<string.h>
int main(){
    int i,n;
    char icode[10][10],str[10],op[25];
    printf("Enter no. Of icode: ");
    scanf("%d", &n);
    printf("Enter the intermediate code: ");
    for (i = 0; i < n;i++)
        scanf("%s", icode[i]);

    printf("\nAssembly code:\n*****************");
    

    for (i = 0; i < n;i++){
        strcpy(str, icode[i]);

        switch(str[3]){
            case '+':
                strcpy(op, "ADD");
                break;
            case '-':
                strcpy(op, "SUB");
                break;
            case '*':
                strcpy(op, "MUL");
                break;
            case '/':
                strcpy(op, "DIV");
                break;
            default:
                continue;

        }

        printf("\nMOV R%d, %c", i, str[2]);
        printf("\n%s R%d, %c",op, i, str[4]);
        printf("\nMOV %c, R%d", str[0], i);
    }
    return 0;
}