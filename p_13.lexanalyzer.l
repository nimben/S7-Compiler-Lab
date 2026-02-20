%{
    #include<stdio.h>
    int n=0;
%}

%%

"int"|"float"|"return"  {n++;printf("%s : Keyword\n",yytext);}
[a-zA-Z_][a-zA-Z0-9]*   {n++; printf("%s : Identifier\n",yytext);}
"+"|"-"|"*"|"="         {n++; printf("%s : Operator\n",yytext); }
"("|")"|"{"|"}"|";"      {n++;printf("%s : Spcl Char\n",yytext);}
[0-9]*"."[0-9]+         {n++;printf("%s : Float\n",yytext);}
%%

int yywrap() {return 1;}

int main(){
    yyin=fopen("prgm.txt","r");
    yylex();
    printf("No of tokens: %d",n);
    return 0;
}