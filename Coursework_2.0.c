#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024              

void print_menu(void);
int read_line(FILE *in, char *line, int size);

int main(void)
{
    char choice[MAX_LEN];   

    do
    {
        print_menu();
        if (!read_line(stdin, choice, MAX_LEN))
            strcpy(choice, "0");

        if (strcmp(choice, "0") != 0)
            printf("Unknown menu \n");
    } while (strcmp(choice, "0") != 0);

    return 0;
}

void print_menu(void)
{
    printf("-----------------------------------------------\n");
    printf("1 - enter text from the keyboard \n");
    printf("2 - read text from a file\n");
    printf("0 - exit\n");
}


int read_line(FILE *in, char *line, int size)
{
    int result;    /* 1 if a line was read */
    int i;

    i = 0;
    result = fgets(line, size, in) != NULL;
    if (result){
        
        while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r')
            i++;
        line[i] = '\0';
    }
    return result;
}