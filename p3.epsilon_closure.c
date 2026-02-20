#include<stdio.h>
#include<string.h>
#define MAX 20

char states[MAX][10];
char trans_from[MAX][3], symbol[MAX][3],trans_to[MAX][3];
int visited[MAX];
int i, j,tcount=0;

int find_index(char s[3],int n){
    for (i = 0; i < n;i++)
      if(strcmp(states[i],s)==0)
          return i;
    return -1;
}

void epsilon_closure(char state[3],int n){
    int index = find_index(state, n);
    if (visited[index])
        return;
    visited[index] = 1;
    for (i = 0; i < tcount;i++)
        if ((strcmp(trans_from[i], state) == 0) && (strcmp(symbol[i], "e") == 0))
            epsilon_closure(trans_to[i], n);
}

int main(){
    int n, i;

    printf("Enter no. of states: ");
    scanf("%d", &n);

    printf("Enter states: ");
    for (i = 0; i < n;i++)
        scanf("%s", states[i]);

    printf("Enter transitions (from input to):\n");
    printf("Use 'e' for epsilon. Enter 'x' to stop.\n");

    while(1){
        char from[3], inp[3], to[3];
        
        scanf("%s", from);
        if(strcmp(from,"x")==0)
            break;
        scanf("%s %s", inp, to);
        strcpy(trans_from[tcount], from);
        strcpy(symbol[tcount], inp);
        strcpy(trans_to[tcount], to);
        tcount++;
    }

    for (i = 0; i < n;i++){
        memset(visited, 0, sizeof(visited));
        epsilon_closure(states[i], n);
        printf("\nEpsilon-closure(%s) = { ", states[i]);
        for (j = 0; j < n;j++){
           if(visited[j])
               printf("%s ", states[j]);
     }
     printf(" }\n");
    }
    printf("\n");
    return 0;
}