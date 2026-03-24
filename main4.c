#include "include/ft_ping.h"

int main(){
    char *c = "8.8.8.8";
    char *msg = "hello";
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_RAW;
    hints.ai_protocol = IPPROTO_ICMP;
    struct addrinfo *res;
    int ll = getaddrinfo(c, NULL, &hints, &res);
    if (ll != 0){
        perror("getaddrinfo not working");
        return(2);
    }
    struct sockaddr_in *addr = (struct sockaddr_in *)res->ai_addr;
    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(addr->sin_addr), ip_str, sizeof(ip_str));
    printf("%s\n", ip_str);

    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if(sockfd == -1){
        perror("can't make fd");
        return(2);
    }
    printf("fd : %d\n", sockfd);

    ssize_t si = sendto(sockfd, msg, strlen(msg), 0, res->ai_addr, res->ai_addrlen);
    printf("si : %ld\n", si);
    freeaddrinfo(res);
}