#include "include/ft_ping.h"

int main(int ac, char **av){
    char *c = av[1];
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_RAW;
    hints.ai_protocol = IPPROTO_ICMP;
    struct addrinfo *res;
    int ll = getaddrinfo(c, NULL, &hints, &res);
    if (ll != 0){
        perror("error getaddrinfo");
        return (1);
    }
    struct sockaddr_in *addr = (struct sockaddr_in *)res->ai_addr;
    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr->sin_addr), ip_str, sizeof(ip_str));
    printf("IP Address: %s\n", ip_str);
    freeaddrinfo(res);
}