#include "../include/ft_ping.h"


#include <netinet/ip.h>

void recv_ping(t_ping *pingo)
{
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

    // printf("\n--- PACKET RECEIVED ---\n");
    // printf("Bytes: %ld\n", bytes);
    // printf("From: %s\n", inet_ntoa(sender.sin_addr));


    struct iphdr *ip = (struct iphdr *)buffer;
    int ip_header_len = ip->ihl * 4;

    struct icmphdr *icmp = (struct icmphdr *)(buffer + ip_header_len);

    // printf("ICMP type: %d | code: %d\n", icmp->type, icmp->code);
    // printf("ID: %d | SEQ: %d\n",
    //        icmp->un.echo.id,
    //        icmp->un.echo.sequence);

    if (icmp->type == ICMP_ECHOREPLY &&
        icmp->un.echo.id == (getpid() & 0xFFFF))
    {
        pingo->received++;

        // printf("✅ VALID REPLY!\n");
    }
}

void send_ping(t_ping *pingo){
    pingo->packet.un.echo.sequence = pingo->seq;
    ssize_t bytes = sendto(pingo->sockfd, &pingo->packet, sizeof(pingo->packet), 0, (struct sockaddr *)&pingo->addr, sizeof(pingo->addr));
    if(bytes <= 0)
        print_error(1, pingo, "sendto failed");
    pingo->seq++;
    pingo->sent++;
    // printf("Packet sent! bytes = %ld\n", bytes);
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
    uint16_t total_len = sizeof(pingo->packet) + sizeof(pingo->playload);
    char buffer[total_len];
    memcpy(buffer, &pingo->packet, sizeof(pingo->packet));
    memcpy(buffer + sizeof(pingo->packet), &pingo->playload, sizeof(pingo->playload));
    pingo->packet.checksum = checksum(buffer, total_len); // calculate checksum
}