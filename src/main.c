#include "../include/ft_ping.h"

int main(int ac, char **av){

    t_ping *pingo = malloc(sizeof(t_ping));
    if (!pingo){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    parse_args(ac, av, pingo);
    host_resolution(pingo);
    init_socket(pingo);
    // printf("=== Parsed flags ===\n");
    // printf("verbose (-v): %d\n", pingo->flags.verbose);
    // printf("help (-h or -?): %d\n", pingo->flags.help);
    // printf("count (-c): %d\n", pingo->flags.count);
    // printf("size (-s): %d\n", pingo->flags.size);
    // printf("ttl (-t): %d\n", pingo->flags.ttl);
    // printf("timeout (-W): %d\n", pingo->flags.timeout);
    // printf("interval (-i): %d\n", pingo->flags.interval);
    // printf("host: %s\n", pingo->flags.host ? pingo->flags.host : "NULL"); 
    // printf("Host: %d\n", pingo->addr.sin_addr.s_addr);   
    free(pingo);
    return 0;
}