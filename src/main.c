#include "../include/ft_ping.h"

static volatile sig_atomic_t stop = 0;


void handle_signal(int sig)
{
    if (sig == SIGINT)
        stop = 1;
    // else if (sig == SIGALRM)
    //     stop = 1;
}


void main_loop(t_ping* pingo){
    struct timeval start, end, all_start;
    gettimeofday(&all_start, NULL);
    while(!stop){
        gettimeofday(&start, NULL);
        send_ping(pingo);
        recv_ping(pingo);
        gettimeofday(&end, NULL);
        double rtt = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000.0;
        store_rrt(pingo, rtt);
        print_output_loop(pingo, rtt);    
        usleep(1000000);
    }
    print_statistics(pingo, &all_start);
}


int main(int ac, char **av){
    
    t_ping *pingo = malloc(sizeof(t_ping));
    signal(SIGINT, handle_signal);
    if (!pingo){
        fprintf(stderr,"Malloc failed\n");
        exit(EXIT_FAILURE);
    }
    parse_args(ac, av, pingo);
    host_resolution(pingo);
    init_socket(pingo);
    init_icmp_header(pingo);
    print_first_msg(pingo);
    main_loop(pingo);
    // free(pingo);
    return 0;
}
// init_icmp_header(pingo);
