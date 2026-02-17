#include "../include/ft_ping.h"

int getlength(char *c){
    int i = 0;
    int l = 0;
    int clen = strlen(c);
    while( i < clen){
        if (c[i] != ' ')
            l++;
        i++;
    }
    if (l == 0){
        fprintf(stderr,"one of the argument is empty\n");
        exit(EXIT_FAILURE);
    }
    return (l);
}

char *ft_strip(char *string){
    int j = getlength(string);
    int i = 0;
    int k = 0;
    char *a = malloc(j+ 1);
    if (!a){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    int clen = strlen(string);
    while (i < clen){
        if (string[i] != ' '){
            a[k] = string[i];
            k++;
        }
        i++;
    }
    a[k] = '\0';
    return (a);
}


void handle_option(char *hostname, int flag){
    (void)hostname;
    (void) flag;
}