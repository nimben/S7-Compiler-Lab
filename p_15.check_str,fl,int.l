%{
#include<stdio.h>
%}


%%
[a-zA-Z]+        {printf("String\n");}
[0-9]+           {printf("Integer\n");}
[0-9]"."[0-9]    {printf("Float\n");}
%%

int yywrap() { return 0; }

int main(){
    yylex();
    return 0;
}