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
    // print_flags(pingo);
    print_first_msg(pingo);
    while(1){
        gettimeofday(&start, NULL);

        send_ping(pingo);
        recv_ping(pingo);
        gettimeofday(&end, NULL);
        double rtt = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000.0;
        print_output_loop(pingo, rtt);    
        usleep(1000000);
    }
    free(pingo);
    return 0;
}
// init_icmp_header(pingo);
