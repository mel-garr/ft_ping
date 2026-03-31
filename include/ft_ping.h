#ifndef FT_PING
#define FT_PING

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdbool.h>
#include <ctype.h>

#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <netinet/ip_icmp.h>

#include <signal.h>
#include <math.h>


// #include "parse_argumets.c"
// #include "print_error.c"
// #include "utils.c"


typedef struct s_flags{
    int verbose; // -v
    int help; // -h
    int count; // -c
    int size; // -s
    int ttl; // -t
    int timeout; // -W
    int interval;

    char *host; // adress
    char last_argument; // for error handling
    
}t_flags;

typedef struct s_recv_info{
    char sender_ip[INET_ADDRSTRLEN];
    int ttl;
    int seq;
    int last_bytes;
}t_recv_info;

typedef struct s_stats{
    double min_rtt;
    double max_rtt;
    double total_rtt;
    double avg_rtt;
    double rtts[1024];
    int rtt_count;
}t_stats;

typedef struct s_ping{
    t_flags flags;
    int sockfd;
    struct sockaddr_in addr;
    struct icmphdr packet;
    int sent;
    int received;
    int seq;
    char playload[56];
    char buffer[1024];
    size_t buffer_len;
    t_recv_info t_recv_info;
    t_stats stats;
}t_ping;


void parse_args(int , char **, t_ping *);
char *ft_strip(char *);
void  print_error(int , t_ping *, ...);
void has_invalid_duplicate_char(char *, t_ping *);
void is_all_num(char *, t_ping *);
char *normalize_ip(char *);
void host_resolution(t_ping *);
void init_socket(t_ping *);
void init_icmp_header(t_ping *);
void send_ping(t_ping *);
void recv_ping(t_ping *);
const char *ip_to_str(struct sockaddr_in *);
uint16_t checksum(void *, uint16_t);

//printer
void print_first_msg(t_ping *);
void print_flags(t_ping *);
void print_output_loop(t_ping* , double);
void print_statistics(t_ping *, struct timeval *);


//debug
void print_send(t_ping *);


//rrt-stats
void store_rrt(t_ping *, double);
double calculate_mdev(t_ping *);


#endif