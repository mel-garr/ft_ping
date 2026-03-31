#include "../include/ft_ping.h"

void store_rrt(t_ping *pingo, double rtt){
    if (rtt < pingo->stats.min_rtt)
        pingo->stats.min_rtt = rtt;
    if (rtt > pingo->stats.max_rtt)
        pingo->stats.max_rtt = rtt;
    pingo->stats.total_rtt += rtt;
    pingo->stats.rtts[pingo->stats.rtt_count++] = rtt;
    pingo->stats.avg_rtt = pingo->received > 0 ? pingo->stats.total_rtt / pingo->received : 0.0;
}

double calculate_mdev(t_ping *pingo){
    double sum_dev = 0.0;
    for (int i = 0; i < pingo->stats.rtt_count; i++) {
        double dev = pingo->stats.rtts[i] - pingo->stats.avg_rtt;
        sum_dev += dev * dev;
    }
    return pingo->stats.rtt_count > 0 ? sqrt(sum_dev / pingo->stats.rtt_count) : 0.0;
}