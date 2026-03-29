#include "../include/ft_ping.h"


const char *ip_to_str(struct sockaddr_in *addr)
{
    static char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr->sin_addr), buf, INET_ADDRSTRLEN);
    return buf;
}

void host_resolution(t_ping *pingo)
{
    struct addrinfo *res;
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_RAW;
    hints.ai_protocol = IPPROTO_ICMP;
    int addri = getaddrinfo(pingo->flags.host, NULL, &hints, &res);
    if (addri != 0)
        print_error(3, pingo, "ping: ", pingo->flags.host, ": Temporary failure in name resolution");
    pingo->addr = *(struct sockaddr_in *)res->ai_addr;
    // char ip_str[INET_ADDRSTRLEN];
    // inet_ntop(AF_INET, &(pingo->addr.sin_addr), ip_str, INET_ADDRSTRLEN);
    // printf("Resolved IP: %s\n", ip_str);
    freeaddrinfo(res);
}