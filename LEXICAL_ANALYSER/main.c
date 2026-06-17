#include <stdio.h>
#include <string.h>

char *keywords[9] = {"int","char","float","double","return","if","else","while","for"};
int keyword_function(char* word)
{
    for(int i=0;i<9;i++)
    {
        if(strcmp(word,keywords[i])==0)
        {
            return 1;
        }
    }
    return 0;
}

int symbol_function(char ch)
{
    if((ch>=33&&ch<=47)||(ch>=58&&ch<=64)||(ch>=91&&ch<=96)||(ch>=123&&ch<=126))
    {
        return 1;
    }
    return 0;
}

int main()
{
    FILE *fp=fopen("file.txt","r");  //fileopen in readmode

    if(!fp) 
    {
        printf("File not found!\n");
        return 1;
    }

    int ch,index=0;
    char arr[100];

    while((ch=fgetc(fp))!=EOF)
    {
        if(ch==' '||ch=='\n'||ch=='\t')
        {
            cont iinue;  //skip
        }
        else if((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z'))
        {
            arr[index++]=ch;
            while(((ch=fgetc(fp))!=EOF)&&((ch>='a'&&ch<='z')||(ch>='A'&&ch<='Z')))
            {
                arr[index++]=ch;
            }
            arr[index]='\0';
            fseek(fp,-1,SEEK_CUR);
            index=0;
            if(keyword_function(arr))
            {
                printf("%s -> KEYWORD\n",arr);
            }
            else
            {
                printf("%s -> IDENTIFIER\n",arr);
            }
        }
        else if(ch>='0' && ch<='9')
        {
            arr[index++]=ch;
            while(((ch=fgetc(fp))!=EOF)&&(ch>='0'&&ch<='9'))
            {
                arr[index++]=ch;
            }
            arr[index]='\0';
            fseek(fp,-1,SEEK_CUR);
            index=0;
            printf("%s -> INTEGER CONSTANT\n",arr);
        }
        else if(ch=='"') 
        {
            arr[index++]='"';
            while((ch=fgetc(fp))!=EOF && ch!='"') 
            {
                arr[index++]=ch;
            }

            arr[index++]='"';
            arr[index]='\0'; 
            index=0;
            printf("%s -> STRING LITERAL\n", arr);
        }
        else if(symbol_function(ch))
        {
            printf("%c -> SYMBOL\n",ch);
        }
        /*else
        {
            printf("LEXICAL ERROR -> %c\n",ch);
        }*/
    }
    fclose(fp);
    return 0;
}