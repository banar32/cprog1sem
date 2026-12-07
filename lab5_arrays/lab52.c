#include <stdio.h>
#include <stdlib.h>
#define N 10
#include <time.h>
#include <math.h>
int main(){
    srand(time(NULL));
    short int k[N][2];
    int ansi = 0;
    int max = -100000;
    printf("от -32678 до 32767:\n");
    for (int i = 0; i<N;i++){
        for (int j = 0; j<2;j++){
            k[i][j] = ((rand()%65536) - 32768);
            if (j == 0){
                if(k[i][j] > max){
                    max = k[i][j];
                    ansi = i;

                }
            }
            
        }
    
    }
    int s[N];
    for (int i = 0;i<N;i++){
        s[i] = k[i][0];
        s[i] = s[i] & 0xffff;
        s[i] = s[i] << 16;
        s[i] = s[i] | (((int)k[i][1]) & 0xffff);
        }
    long long sum = 0;
    for (int i = 0; i < N; i++){
        printf("s[%d] = ", i);
        printf("%d + ",(short)((s[i] >> 16)&0xffff));
        printf("j*(%d)",(short)(s[i]&0xffff));
        sum += pow((short)((s[i] >> 16)&0xffff),2);
        sum += pow((short)(s[i]&0xffff),2);
        printf("\n");

    }
    printf("максимальный: %d , index %d\n", max,ansi);
    printf("E = %lld\n",sum);

        
}



