#include "include/ft_ping.h"


typedef struct MyPacket {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
} MyPacket;

int main(){
    MyPacket *MP = malloc(sizeof(MyPacket));
    if (!MP){
        perror("malloc failed");
        return 1;
    }
    MP->type = 8;
    MP->code = 0;
    MP->checksum = 0x1234;
    printf("type: %d, code: %d, checksum: 0x%X\n", MP->type, MP->code, MP->checksum);
    free(MP);
    return 0;
}