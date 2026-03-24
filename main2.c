#include "include/ft_ping.h"


int main(int ac, char **av){
    char *c = av[1];
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if(sockfd == -1){
        perror("errror sockfd");
        return(2);
    }
    printf("socket fd :%d\n", sockfd);
}