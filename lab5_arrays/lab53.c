#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 16
int maxfind(int a[N]);
void normm(int a[N], float k);
int findsrez(int a[N], float k);
void printarray(int a[N]);
int main(){
    int dig[N];
    int s = 0;
    srand(time(NULL));
    for (int i=0;i<N;i++){
        s = (rand()%65536) - 32768;
        dig[i] = s;
    }
    int max = maxfind(dig);
    printf("%d\n", max);
    float k = 32767.0 / (float)max;
    printf("k = %.2f\n", k);
    normm(dig,k);
    printarray(dig);
    int sr = findsrez(dig,k);
    printf("%d\n", sr);
}
int maxfind(int a[N]){
    int max = -1000000;
    for (int i = 0;i<N;i++){
        if (a[i] > max){
            max = a[i];
        }
    }
    return max;
}

void normm(int a[N], float k){
    for (int i = 0;i<N;i++){
        a[i] = (int)((float)a[i]*k);
    }
}
int findsrez(int a[N],float k){
    int c =0;
    int h =0;
    for(int i =0;i<N;i++){
        h = (int)(a[i] * k);
        if (abs(h) > 32767){
            c++;
        }
    }   
    return c;
}

void printarray(int a[N]){
    for (int i =0; i<N;i++){
        printf("%d ",a[i]);
    }
    printf("\n");
}
