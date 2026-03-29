#include "../include/ft_ping.h"

// void  print_error(char *place, char *error, t_ping *pingo)
void  print_error(int count, t_ping *pingo, ...)
{
    va_list args;
    va_start(args, pingo);
    for (int i = 0;  i < count; i++)
    {
        char *str = va_arg(args, char *);
        printf("%s", str);
    }
    printf("\n");
    va_end(args);
    if (pingo->flags.host)
        free(pingo->flags.host);
    if (pingo->sockfd != -1)
        close(pingo->sockfd);
    free(pingo);
    exit(EXIT_FAILURE);

}