#include <stdio.h>
#define N 5
int main(){
    int a[N];
    int indmax;
    int indmin;
    int min = 1000000;
    int max = -10000000;
    int sum = 0;
    for (int i = 0; i < N;i++){
        scanf("%d", &(a[i]));
    }
    for (int j =0;j<N;j++){
        sum += a[j];
        if (a[j] > max){
            max = a[j];
            indmax = j;
        }
        if (a[j] < min){
            min = a[j];
            indmin = j;
        }

        printf("a[%d] = %d\n",j,a[j]);
    }
    float sr = (float)(sum) / 5.0;
    printf("%d\n", sum);
    printf("%.2f\n", sr);
    printf("min = %d, index = %d\n",min,indmin);
    printf("max = %d, index = %d\n",max,indmax);

}