#include "../include/ft_ping.h"

int main(int ac, char **av){

    t_ping *pingo = malloc(sizeof(t_ping));
    struct timeval start, end;;
    if (!pingo){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    parse_args(ac, av, pingo);
    host_resolution(pingo);
    init_socket(pingo);
    init_icmp_header(pingo);
    printf("PING %s (%s) bytes of data. \n", pingo->flags.host, ip_to_str(&pingo->addr));

    //deal with flags
    // printf("PING %s (%s) %d(%d) bytes of data. \n", pingo->flags->host, ip_to_str(pingo->addr));
    // exit(1);
    while(1){
        gettimeofday(&start, NULL);
        send_ping(pingo);
        recv_ping(pingo);
        usleep(1000000);
        gettimeofday(&end, NULL);
        double rtt = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000.0;
        printf("%ld bytes from %s: icmp_seq=%d time=%.2f ms\n",
            sizeof(pingo->packet),
            ip_to_str(&pingo->addr),
            pingo->seq,
            rtt);    }
    free(pingo);
    return 0;
}
// init_icmp_header(pingo);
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