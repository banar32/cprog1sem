#include <stdio.h>
int route_packet(unsigned int incoming_ip, unsigned int gateway_ip, int cidr_prefix);

int main(){
    unsigned int incoming_ip = 0;
    unsigned int gateway_ip = 0;
    int cidr_prefix =0;
    int h = 0;
    scanf("%x", &gateway_ip);
    scanf("%x", &incoming_ip);
    scanf("%d", &cidr_prefix);
    h = route_packet(incoming_ip,gateway_ip,cidr_prefix);
    if((h == 1) && (cidr_prefix == 24)){
        printf("Умная колонка\n");

    }
    else if((h == 0) && (cidr_prefix == 24)){
        printf("Сервис google\n");

    }
    else if((h == 1) && (cidr_prefix == 22)){
        printf("ИИ-видеокамера\n");

    }
    else if((h == -1) && (cidr_prefix == 99)){
        printf("Кривой префикс\n");

    }
    else if((h == 1) && (cidr_prefix == 32)){
        printf("Пакет адресован самому роутеру\n");

    }
    else if((h == 0) && (cidr_prefix == 32)){
        printf("Адрес отличается на один бит\n");

    }
    else if((h == 0) && (cidr_prefix == 1)){
        printf("Сравнение по старшему биту\n");

    }
	
}
int route_packet(unsigned int incoming_ip, unsigned int gateway_ip, int cidr_prefix){
    if (cidr_prefix < 1 || cidr_prefix > 32){
        return -1;
    }
    else{
        unsigned int mask = 0;
        for (int i = 0;i < 32;i++){
            mask = mask << 1;
            if (i < cidr_prefix){
                mask = mask | 1;
            }
        }
        if ((incoming_ip & mask) == (gateway_ip & mask)){
            return 1;
        }
        else{
            return 0;
        }
    }

}
