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


void print_statistics(t_ping *pingo, struct timeval *all_start){
    struct timeval all_end;
    gettimeofday(&all_end, NULL);
     double rtt = (all_end.tv_sec - all_start->tv_sec) * 1000 + (all_end.tv_usec - all_start->tv_usec) / 1000.0;
    printf("\n--- %s ping statistics ---\n", pingo->flags.host);
    printf("%d packets transmitted, %d received, %.0f%% packet loss, time %.fms\n",
        pingo->sent,
        pingo->received,
        pingo->sent > 0 ? ((pingo->sent - pingo->received) / (double)pingo->sent) * 100 : 0.0,
        rtt
    );
    printf("rtt min/avg/max/mdev = %.3f/%.3f/%.3f/%.3f ms\n",
        pingo->stats.min_rtt,
        pingo->stats.avg_rtt,
        pingo->stats.max_rtt,
        calculate_mdev(pingo)
    );
    //zid lfree hnaya, m3a hna tatssali
}