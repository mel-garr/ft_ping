#include "../include/ft_ping.h"

int main(int ac, char **av){

    if (ac > 3 || ac <= 1){
        fprintf(stderr, "bad number of argumets\n");
        exit(EXIT_FAILURE);
    }
    char *a = ft_strip(av[1]);
    if (ac == 2){
        handle_option(a, 0);
    }
    if (ac == 3){
        char *b = ft_strip(av[2]);
        if (strcmp(a, "-v")){
            fprintf(stderr, "first arguemnt need to be -v\n");
            exit(EXIT_FAILURE);
        }
        handle_option(b, 1);
    } 
    printf("ft_ping\n");
    return 0;
}