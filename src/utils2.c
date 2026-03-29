#include "../include/ft_ping.h"



int is_number(const char *s)
{
    if (!s || !*s) return 0;
    while (*s)
    {
        if (!isdigit(*s)) return 0;
        s++;
    }
    return 1;
}

char *normalize_ip(char *c)
{
    char *parts[4];
    int count = 0;
    char *tmp = strdup(c);
    char *tok = strtok(tmp, ".");

    while(tok && count < 4)
    {
        if(!is_number(tok)){
            free(tmp);
            return NULL;
        }
        parts[count++] = tok;
        tok = strtok(NULL, ".");
    }
    while(count < 4)
        parts[count++] = "0";
    char *result = malloc(16);
    if (!result){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    snprintf(result, 16, "%d.%d.%d.%d", atoi(parts[0]), atoi(parts[1]), atoi( parts[2]), atoi(parts[3]));
    free(tmp);
    return(result);
}