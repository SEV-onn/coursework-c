#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE 1024
#define MAX_WORD 64
#define MAX_RES 4096

int is_separator(char ch);
unsigned int word_end(const char *line, unsigned int index);
unsigned int find_max_word_length(const char *line);
int write_replaced_line(const char *line, const char *repl, char *result,
                        size_t capacity, unsigned int maxlen);

/* Run an example and return 0 on success or 1 on error. */
int main(void)
{
    char test[MAX_LINE];
    char repl[MAX_WORD];
    char result[MAX_RES];
    unsigned int maxlen;
    int status;

    strcpy(test, "a, elephant! dog, cat");
    strcpy(repl, "hello");
    maxlen = find_max_word_length(test);
    status = 0;

    if (write_replaced_line(test, repl, result, sizeof result, maxlen)) {
        puts(result);
    } else {
        fputs("The result buffer is too small.\n", stderr);
        status = 1;
    }

    return status;
}

/* Return 1 if ch is a word separator, or 0 otherwise. */
int is_separator(char ch)
{
    return ch == ' ' || ch == '\t' || ispunct((unsigned char)ch);
}

/* Return the index immediately after the word beginning at index. */
unsigned int word_end(const char *line, unsigned int index)
{
    while (line[index] != '\0' && !is_separator(line[index])) {
        index++;
    }

    return index;
}

/* Return the greatest word length in line, or 0 if it has no words. */
unsigned int find_max_word_length(const char *line)
{
    unsigned int index;
    unsigned int end;
    unsigned int len;
    unsigned int maxlen;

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

/* Replace words of length maxlen and return 1 if the result fits.
 * The result buffer must be separate from line and repl.
 * On failure, return 0 and clear result if capacity is positive.
 */
int write_replaced_line(const char *line, const char *repl, char *result,
                        size_t capacity, unsigned int maxlen)
{
    unsigned int index;
    unsigned int end;
    const char *part;
    size_t part_len;
    size_t repl_len;
    size_t pos;
    int ok;

    index = 0;
    pos = 0;
    repl_len = strlen(repl);
    ok = capacity > 0;

    while (ok && line[index] != '\0') {
        part = line + index;

        if (is_separator(line[index])) {
            part_len = 1;
            index++;
        } else {
            end = word_end(line, index);
            part_len = end - index;

            if (part_len == maxlen) {
                part = repl;
                part_len = repl_len;
            }

            index = end;
        }

        /* Reserve one byte for the terminating null character. */
        if (part_len < capacity - pos) {
            memcpy(result + pos, part, part_len);
            pos += part_len;
        } else {
            ok = 0;
        }
    }

    if (capacity > 0) {
        if (!ok) {
            pos = 0;
        }

        result[pos] = '\0';
    }

    return ok;
}
