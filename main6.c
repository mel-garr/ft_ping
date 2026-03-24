
#include "include/ft_ping.h"

int main(){
    char *msg = "hello!";
    char *buffer = malloc(1024);
    struct timeval start,end;
    struct sockaddr_in sender;

    socklen_t sender_len = sizeof(sender);
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_RAW;
    hints.ai_protocol = IPPROTO_ICMP;
    struct addrinfo *res;
    int ll = getaddrinfo("8.8.8.8", NULL, &hints, &res);
    if(ll != 0){
        perror("getaddrinfo pb\n");
        return (2);
    }
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if(sockfd == -1){
        perror("error sockfd");
        return(2);
    }
    gettimeofday(&start, NULL);
    ssize_t lsend = sendto(sockfd, msg, strlen(msg), 0, res->ai_addr, res->ai_addrlen);
    printf("lsend: %ld\n", lsend);
    ssize_t lrecv = recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr *)&sender, &sender_len);
    if (lrecv < 0){
        perror("mawssel walou \n");
        return (2);
    }
    printf("lrecv : %ld\n", lrecv);
    gettimeofday(&end, NULL);

    double rrt = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;
    printf("RRT = %.3f ms\n", rrt);
    // printf("Received message: %s\n", buffer);

}