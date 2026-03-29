#include "../include/ft_ping.h"

void print_send(t_ping *pingo){
    printf("Sending ICMP packet seq=%d\n", pingo->seq);
    struct icmphdr *icmp = (struct icmphdr *)pingo->buffer;
    printf("=== Sending ICMP Packet ===\n");
    printf("Type: %d\n", icmp->type);
    printf("Code: %d\n", icmp->code);
    printf("Checksum: 0x%04x\n", ntohs(icmp->checksum)); // convert from network byte order if needed
    printf("ID: %d\n", ntohs(icmp->un.echo.id));
    printf("Sequence: %d\n", ntohs(icmp->un.echo.sequence));
    unsigned char *payload = (unsigned char *)(pingo->buffer + sizeof(struct icmphdr));
    printf("Payload first 8 bytes: ");
    for (int i = 0; i < 8; i++)
        printf("%02x ", payload[i]);
    printf("\n");
}

