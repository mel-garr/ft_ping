#include "../include/ft_ping.h"


#include <netinet/ip.h>

void recv_ping(t_ping *pingo)
{
        // printf("ja hnaya\n");

    char buffer[1024];
    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);
    ssize_t bytes;
    bytes = recvfrom(
        pingo->sockfd,
        buffer,
        sizeof(buffer),
        0,
        (struct sockaddr *)&sender,
        &sender_len
    );
    
    if (bytes <= 0)
    {
        perror("recvfrom");
        return;
    }
    struct iphdr *ip = (struct iphdr *)buffer;
    int ip_header_len = ip->ihl * 4;
    struct icmphdr *icmp = (struct icmphdr *)(buffer + ip_header_len);
    pingo->t_recv_info.ttl = ip->ttl;
    pingo->t_recv_info.seq = ntohs(icmp->un.echo.sequence);
    pingo->t_recv_info.last_bytes = bytes - ip_header_len;
    strncpy(pingo->t_recv_info.sender_ip,
            inet_ntoa(sender.sin_addr),
            INET_ADDRSTRLEN - 1);
    pingo->t_recv_info.sender_ip[INET_ADDRSTRLEN - 1] = '\0';
    if (icmp->type == ICMP_ECHOREPLY &&
        icmp->un.echo.id == (getpid() & 0xFFFF))
    {
        pingo->received++;
    }
}

void send_ping(t_ping *pingo){
    pingo->packet.un.echo.sequence = htons(pingo->seq);
    ssize_t bytes = sendto(pingo->sockfd, pingo->buffer, pingo->buffer_len, 0, (struct sockaddr *)&pingo->addr, sizeof(pingo->addr));
    if(bytes <= 0)
        print_error(1, pingo, "sendto failed");
    pingo->seq++;
    pingo->sent++;
}

uint16_t checksum(void *b, uint16_t len)
{
    uint16_t *buf = b;
    uint32_t sum = 0;
    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(uint8_t *)buf;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    return ~sum;
}

void init_icmp_header(t_ping *pingo)
{
    pingo->packet.type = ICMP_ECHO; // 8
    pingo->packet.code = 0; // for echo request
    pingo->packet.un.echo.id = getpid() & 0xFFFF; // unique identifier
    pingo->packet.un.echo.sequence = 0; // sequence number, can be incremented for each packet
    pingo->sent = 0;
    pingo->received = 0;
    memset(pingo->playload, 'A', sizeof(pingo->playload)); //
    memcpy(pingo->buffer, &pingo->packet, sizeof(pingo->packet));
    memcpy(pingo->buffer + sizeof(pingo->packet), pingo->playload, sizeof(pingo->playload));
    pingo->buffer_len = sizeof(pingo->packet) + sizeof(pingo->playload);
    ((struct icmphdr *)pingo->buffer)->checksum = 0;
    ((struct icmphdr *)pingo->buffer)->checksum = checksum(pingo->buffer, pingo->buffer_len);
    
    pingo->t_recv_info.ttl = 0;
    pingo->t_recv_info.seq = 0;
    pingo->t_recv_info.last_bytes = 0;
    pingo->t_recv_info.sender_ip[0] = '\0';
}