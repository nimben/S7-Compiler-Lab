%{
    #include<stdio.h>
    int c=0,w=0,line=0,space=0;
%}

%%
[" "]        { space++; }
[ \n  ]+          { line++; }
[a-zA-Z0-9]+   { w++; c = c + yyleng; }
.             { c++; }
%%

int yywrap() { return 1; }

int main(){
    yyin=fopen("read.txt","r");
    yylex();
    printf("No. of characters: %d\n",c);
    printf("No. of words: %d\n",w);
    printf("No. of spaces: %d\n",space);
    printf("No. of lines: %d\n",line);
    return 0;
}