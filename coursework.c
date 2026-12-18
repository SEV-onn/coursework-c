#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINES 200      /* rows in text            */
#define MAX_LINE  1024     /* chars in text +1    */
#define MAX_WORD  64       /* length of "replacement" word        */
#define MAX_RES   4096     /* chars in resulting line */

int is_separator(char ch); /* Returns 1 if character is a separator otherwise - 0 */
unsigned int word_end(const char *line, unsigned int start); /*returns size_t finds */
unsigned int find_max_word_length(const char *line);/*  */
int write_replaced_line(const char *line, const char *repl, char *result, unsigned int maxlen); /*  */

int new_gets(char *s, int lim);/*i/o   */

int main(void)
{
    char result[MAX_RES];

    char test[MAX_LINE] = "a, elephant! dog, cat";
    unsigned int maxlength = find_max_word_length(test);
    char rep[MAX_WORD] = "hello";
    write_replaced_line(test,rep,result,maxlength);
    printf("%s", result);
    return 0;
}



/*CORE*/
/* Returns 1 if character is a separator otherwise - 0 */
int is_separator(char ch)
{
    return ch == ' ' || ch == '\t' || ispunct((unsigned char)ch);
}

/* Return the index immediately after the word beginning at index. */
unsigned int word_end(const char *line, unsigned int index)
{
    while (line[index] != '\0' &&  ! (is_separator(line[index]))){
        index++;
    }
    return index;
}

/* Return the maximum word length in line, or 0 if it has no words. */
unsigned int find_max_word_length(const char *line)
{
    unsigned int index,end,len,maxlen;
    index = 0;
    maxlen = 0;
    while (line[index] != '\0') {
        if (is_separator(line[index])) {
            index++;
        } else {
            end = word_end(line, index);
            len = end - index;
            if (len > maxlen) {
                maxlen = len;
            }
            index = end;
        }
    }
    return maxlen;
}

int write_replaced_line(const char *line, const char *repl, char *result, unsigned int maxlen)
{
    unsigned int index, len,end;
    unsigned int pos,ok;
    const char *r;

    index = 0;
    ok = 1;
    pos = 0;

    while (ok && line[index] != '\0') {
        if (is_separator(line[index])){
            result[pos++] = line[index++];
        }
        else{
            
            end = word_end(line, index);
            len = end - index;
            if(len == maxlen){
                for(r=repl;*r!='\0';r++){
                    result[pos++]=*r;
                }
            }
            else{
                while(index<end){
                    result[pos++]=line[index++];
                }
            }
            index = end;
            
        }
    }
    if (ok){
    result[pos] = '\0';
    }
    return ok;
}

/* I/O*/

int new_gets(char *s, int lim)
{
    int c;
    int i;

    for (i = 0; ((c = getchar()) != '\n') && (c != EOF) && (i < lim - 1);
         i++, s++)
        *s = c;
    *s = '\0';
    return i;
}

/* Write a line with an optional newline. Return 1 on success, 0 on error. */
int write_line(FILE *output, const char *line, int has_newline)
{
    int ok;

    ok = (fputs(line, output)!=EOF);
    if (ok && has_newline){
        ok = (fputc('\n',output)!=EOF);
    }
    return ok;
}