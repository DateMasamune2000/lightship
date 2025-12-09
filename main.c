#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <time.h>

int strlen_pr(char *ch);

int main(void)
{
    char temp[128];
    char prompt[128];

    int prevs = 0;
    int i;
    char c;
    int cpos = 0;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    cpos += sprintf(prompt + cpos, "\033[34m\033[1m%d-%d-%d \033[35m%d:%d\033[0m ",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec);

    char *cwd = getenv("PWD");

    for (i = 0; (c = cwd[i]) != 0; i++)
        if (c == '/') prevs = i;

    int l = i - prevs;
    cpos += sprintf(prompt + cpos, "[3m");
    strncpy(prompt + cpos, cwd + prevs + 1, l);
    cpos += l-1;
    cpos += sprintf(prompt + cpos, "[0m");
    prompt[cpos] = 0;


	printf("\n%s\n> ", prompt);

	return 0;
}

int strlen_pr(char *ch)
{
    int i;
    int count = 0;

    for (i = 0; ch[i] != 0; i++) {
        if (ch[i] == '') {
            while (ch[i] != 'm') i++;
        } else if (isprint(ch[i])) {
            fputc(ch[i], stderr);
            count++;
        }
        // count++;
    }

    return count;
}
