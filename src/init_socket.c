#include "../include/ft_ping.h"


void init_socket(t_ping *pingo){
    pingo->sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if(pingo->sockfd == -1)
        print_error(1, pingo, "probleme socekt");
    // printf("hadi socket : %d\n", pingo->sockfd);
}
