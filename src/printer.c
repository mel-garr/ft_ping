#include "../include/ft_ping.h"

void print_first_msg(t_ping *pingo){
    printf("PING %s (%s) %ld(%ld) bytes of data. \n", pingo->flags.host, ip_to_str(&pingo->addr), sizeof(pingo->playload), sizeof(pingo->playload) + sizeof(struct icmphdr) + sizeof(struct iphdr));
}

void print_flags(t_ping *pingo){
    printf("=== Parsed flags ===\n");
    printf("verbose (-v): %d\n", pingo->flags.verbose);
    printf("help (-h or -?): %d\n", pingo->flags.help);
    printf("count (-c): %d\n", pingo->flags.count);
    printf("size (-s): %d\n", pingo->flags.size);
    printf("ttl (-t): %d\n", pingo->flags.ttl);
    printf("timeout (-W): %d\n", pingo->flags.timeout);
    printf("interval (-i): %d\n", pingo->flags.interval);
    printf("host: %s\n", pingo->flags.host ? pingo->flags.host : "NULL"); 
    printf("Host: %d\n", pingo->addr.sin_addr.s_addr);   
}

void print_output_loop(t_ping* pingo, double rtt){
    // if (pingo->t_recv_info.seq == 0)
    //     return;
    printf("%d bytes from %s: icmp_seq=%d ttl=%d time=%.2f ms\n",
        pingo->t_recv_info.last_bytes,
        pingo->t_recv_info.sender_ip,
        pingo->t_recv_info.seq,
        pingo->t_recv_info.ttl,
        rtt);
}