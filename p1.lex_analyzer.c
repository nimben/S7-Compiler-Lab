#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
int isKeyword(char *buffer){
    const char *keywords[] = {
        "auto", "break", "case", "char", "const", "continue","default", "do", "double", "else", "enum", "extern",
        "float", "for", "goto", "if", "int", "long", "register","return", "short", "signed", "sizeof", "static", "struct",
        "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
    };
    int n = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < n;i++)
        if (strcmp(buffer, keywords[i]) == 0)
            return 1;
    return 0;
}

int main () {
    FILE *fp = fopen("program.txt", "r");
    if (!fp) {
    printf("Error opening file.\n");
    return 1;
}

    char ch,buffer[30];
    const char op[] = "+-/=!|~%^&*<>";
    const char spclch[] = "(){}[]:;',.?";
    int i;

    while((ch=fgetc(fp))!=EOF){
        if (ch == ' '||ch =='\t' || ch == '\n')
          continue;
        
        if(strchr(op,ch))
          printf("%c -> operator\n", ch);

        else if(strchr(spclch,ch))
          printf("%c -> special ch\n", ch);

        else if(isalpha(ch)||ch == '_'){
            i = 0;
            buffer[i++] = ch;
            while(isalnum(ch=fgetc(fp))||ch=='_')
                buffer[i++] = ch;
            buffer[i] = '\0';
            ungetc(ch,fp);

            if(isKeyword(buffer))
                printf("%s -> Keyword\n", buffer);
            else
                printf("%s -> Identifier\n", buffer);

        }

        else if(isdigit(ch)){
            i = 0;
            buffer[i++] = ch;
            while(isdigit(ch=fgetc(fp)))
                buffer[i++] = ch;
            buffer[i] = '\0';
            ungetc(ch,fp);
            printf("%s -> Constant\n", buffer);

        }
    }

    fclose(fp);
    return 0;
} 