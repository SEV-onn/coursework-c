#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1024               /* size of a line */
#define KBD_FILE "keyboard.txt"    /* text from users input */
#define OUT_FILE "output.txt"      /* text used as an output */

void clear_screen(void);
void print_menu(void);
int read_line(FILE *in, char *line, int size);
int is_separator(char c);
int word_length(const char *s);
int max_word_length(const char *line);
void write_line(FILE *out, const char *line, const char *word, int max);
int input_keyboard(const char *file_name);
int process_file(const char *in_name, const char *word);

int main(void)
{
    char choice[MAX_LEN];    /* selected menu item */
    char name[MAX_LEN];      /* name for the input file to read input from there  */
    char word[MAX_LEN];      /* replacement word */
    int ready;               /*bool 1 if ok, and 0 otherwise*/

    do
    {
        print_menu(); /* shows choice to the user*/
        if (!read_line(stdin, choice, MAX_LEN))
            strcpy(choice, "0");
        ready = 0;

        if (strcmp(choice, "1") == 0) /*console - input*/
        {
            strcpy(name, KBD_FILE);
            ready = input_keyboard(name);
        }
        else if (strcmp(choice, "2") == 0)/*file - input*/
        {
            printf("Input file name: ");
            ready = read_line(stdin, name, MAX_LEN);
            if (ready && strcmp(name, OUT_FILE) == 0)
            {
                printf("%s is reserved for the result.\n", OUT_FILE);
                ready = 0;
            }
        }
        else if (strcmp(choice, "0") != 0)/*strange input*/
            printf("Unknown menu \n");

        if (ready) /*processing file if there were no errors*/
        {
            printf("Replacement word: ");
            if (read_line(stdin, word, MAX_LEN) && process_file(name, word))
                printf("\nResult is saved to %s\n", OUT_FILE);
        }

        if (strcmp(choice, "0") != 0)
        {
            printf("\nPress Enter to continue...");
            read_line(stdin, name, MAX_LEN);
            clear_screen();
        }
    } while (strcmp(choice, "0") != 0);

    return 0;
}

/*Clears the console on Windows and on linux - and unix like  systems*/
void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Prins the main menu*/
void print_menu(void)
{
    printf("-----------------------------------------------\n");
    printf("1 - enter text from the keyboard \n");
    printf("2 - read text from a file\n");
    printf("0 - exit\n");
}

/*reads line using fgets, removes \r\n adds \0 in the end of line. RETURNS bool 1-ok 0-smth went wrong*/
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

/* Returns 1 if c is a separator or 0 otherwise  */
int is_separator(char c)
{
    return isspace((unsigned char)c) || ispunct((unsigned char)c);
}

/*
 * Returns the length of the word that starts at s line
 * 0 if s points to a separator or to the end of the line
 */
int word_length(const char *s)
{
    int length;    /* number of characters in the word */

    length = 0;
    while (s[length] != '\0' && !is_separator(s[length]))
        length++;

    return length;
}

/*
 * returns lenth of the longest word in the line
 * 0 if the line has no words
 */
int max_word_length(const char *line)
{
    int max;       /* maximum length found */
    int length;    /* length of the current word */

    max = 0;
    while (*line != '\0')
    {
        length = word_length(line);
        if (length > max)
            max = length;

        if (length > 0)
            line += length;
        else
            line += 1;
    }

    return max;
}



/*
 * writes the line to the stream replacing every longest word
 * out  -destination stream
 * line - line -source
 * word -replacement word
 * max  - max length of the word in current line
 */
void write_line(FILE *out, const char *line, const char *word, int max)
{
    int length;    /* length of the current word */

    while (*line != '\0')
    {
        length = word_length(line);
        if (length == 0)
        {
            fputc(*line, out);
            line++;
        }
        else
        {
            if (length == max)
                fputs(word, out);
            else
                fprintf(out, "%.*s", length, line); /*i could use the code below but the current variant is more shorter and idiomaticly correct*/
                /* int i;*/
                /* for (i = 0; i < length; i++) */
                /*     fputc(line[i], out);*/
                
            line += length;
        }
    }
    fputc('\n', out);
}

/*
 * saves lines entered by a usr ends when entered an empty line.
 * file_name - variable to give name of file to create
 * Returns 1 if success.
 */
int input_keyboard(const char *file_name)
{
    FILE *file = NULL;     /* create file */
    char line[MAX_LEN];    /* typed line */
    int result;            /* success flag 1 or 0  */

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

/*
 * transforms inputed text line by line so lines are not limitted
 * in_name - name for the source file 
 * word - replacement word
 * The result goes to OUT_FILE and there is a show on a screen
 * Returns 1 on success 0 otherwise
 */
int process_file(const char *in_name, const char *word)
{
    FILE *in = NULL;       /* source file*/
    FILE *out = NULL;      /* result file*/
    char line[MAX_LEN];    /* current line*/
    int max;               /* max length of the word */
    int result;            /*flag*/

    result = 0;

    in = fopen(in_name, "r");

    if (in == NULL)
        printf("Cannot open file %s\n", in_name);
    else
    {
        out = fopen(OUT_FILE, "w");
        if (out == NULL)
            printf("Cannot create file %s\n", OUT_FILE);
        else
        {
            while (read_line(in, line, MAX_LEN))
            {
                max = max_word_length(line);
                printf("\nLine: %s  \n", line);
                printf("Result: ");
                write_line(stdout, line, word, max);

                write_line(out, line, word, max);
            }
            fclose(out);
            result = 1;
        }
        fclose(in);
    }

    return result;
}
