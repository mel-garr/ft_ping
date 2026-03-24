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

typedef struct s_ping{
    t_flags flags;
    struct sockaddr_in addr;
    int sockfd;
}t_ping;

void parse_args(int , char **, t_ping *);
char *ft_strip(char *);
void  print_error(int , t_ping *, ...);
void has_invalid_duplicate_char(char *, t_ping *);
void is_all_num(char *, t_ping *);
char *normalize_ip(char *);
void host_resolution(t_ping *);
void init_socket(t_ping *);

// void handle_option(char *, int);


#endif