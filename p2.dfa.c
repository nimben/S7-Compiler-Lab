#include<stdio.h>
int main(){
    int nStates, nInputs, startState, finalState;
    int input[10];
    int transition[10][10];
    int i, j, len, str[10], curr, next, inputIndex, z=1;
    printf("Enter no. of states: ");
    scanf("%d",&nStates);

    printf("Enter no. of Inputs: ");
    scanf("%d",&nInputs);

    printf("Enter input symbols (e.g., 0 1): ");
    for (i = 0; i < nInputs;i++)
        scanf("%d",&input[i]);
    
    printf("Enter transition table (next state for each (state, input)):\n");
    for (i = 0; i < nStates;i++)
        for (j = 0; j < nInputs;j++){
            printf("q%d,%d -> q",i,input[j]);
            scanf("%d",&transition[i][j]);
        }

    printf("Enter startstate: q");
    scanf("%d",&startState);

    printf("Enter finalstate: q");
    scanf("%d",&finalState);

    while(z==1){

        printf("Enter the length of the string: ");
        scanf("%d", &len);

        printf("Enter input string: ");
        for (i = 0; i < len;i++)
            scanf("%d", &str[i]);

        curr = startState;

        for (i = 0; i < len;i++){
            inputIndex = -1;
            for (j = 0; j < nInputs;j++){
                if(str[i]==input[j])
                    inputIndex = j;
        }
        if(inputIndex==-1){
            printf("String is invalid\n");
            return 0;
        }

        next = transition[curr][inputIndex];
        curr = next;

     }

     if (curr == finalState)
         printf("String Accepted!\n");
    else
         printf("String Rejected!\n");

    printf("Do you want to test another string? (1=yes / 0=no): ");
    scanf("%d", &z);

    }

    return 0;
}