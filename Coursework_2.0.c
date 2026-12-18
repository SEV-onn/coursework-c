#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024
#define KBD_FILE "keyboard.txt"

void print_menu(void);
int read_line(FILE *in, char *line, int size);
int input_keyboard(const char *file_name);

int main(void)
{
    char choice[MAX_LEN];
    char name[MAX_LEN];
    int ready;

    do
    {
        print_menu();
        if (!read_line(stdin, choice, MAX_LEN))
            strcpy(choice, "0");
        ready = 0;

        if (strcmp(choice, "1") == 0)
        {
            strcpy(name, KBD_FILE);
            ready = input_keyboard(name);
        }
        else if (strcmp(choice, "0") != 0)
            printf("Unknown menu \n");

        if (ready)
            printf("\nText is saved to %s\n", name);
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
    int result;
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

int input_keyboard(const char *file_name)
{
    FILE *file = NULL;
    char line[MAX_LEN];
    int result;

    file = fopen(file_name, "w");
    result = file != NULL;

    if (result)
    {
        printf("Enter the text  an empty line finishes the input:\n");
        while (read_line(stdin, line, MAX_LEN) && line[0] != '\0')
            fprintf(file, "%s\n", line);
        fclose(file);
    }
    else
        printf("smth went wrong with a file %s\n", file_name);

    return result;
}