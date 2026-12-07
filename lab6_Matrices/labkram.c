#include <stdio.h>
#include <stdlib.h>
double det22(double **matr);
void inm(double **matr, int N);
double det(double **matr, double pr, int N);
void min(double **matr, double **matr2,int stlb,int N);
void cpy(double **matr, double **matr2,int N);
void swap(double ** matr, double *sv, int N, int stlb);
int main(){
    int N;
    scanf("%d", &N);
    double **m = malloc(N * sizeof(double*));
    for (int i =0;i<N;i++){
        *(m + i) = malloc(N * sizeof(double));
    }
    double pr = 1.0;
    printf("Введите основную матрицу кф:\n");
    inm(m,N);
    double **mc = malloc(N * sizeof(double*));
    for (int i = 0; i < N;i++){
        *(mc + i) = malloc(N * sizeof(double));
    }
    double *sv = malloc(N * sizeof(double));
    printf("Введите матрицу свободных кф:\n");
    for (int i = 0;i<N;i++){
        scanf("%lf",sv+i);
    }
    double mopr = det(m,pr,N);
    if (mopr == 0){
        printf("нет единственного решения\n");
    }
    else{
        for (int i = 0;i<N;i++){
            cpy(m,mc,N);
            swap(mc,sv,N,i);
            double dets = det(mc,1.0,N);
            printf("x%d = %.2lf\n",i + 1,dets/mopr);
        }
    }
    for (int i = 0; i<N;i++){
        free(*(m+ i));
        free(*(mc+ i));
    }
    free(m);
    free(mc);
    free(sv);
    
}
void swap(double ** matr, double *sv, int N, int stlb){
    for (int i = 0; i < N; i++){
            *(*(matr + i) + stlb) = *(sv + i);
        }    
}
void cpy(double **matr, double **matr2, int N){
    for (int i=0;i<N;i++){
        for (int j=0;j<N;j++){
            *(*(matr2 + i) + j) = *(*(matr + i) + j);
        }
    }
}
double det22(double **matr){
    double ans = 0;
    ans = matr[0][0]*matr[1][1] - matr[0][1]*matr[1][0];
    return ans;
}
void inm(double **matr, int N){
    for (int i = 0;i<N;i++){
        for (int j = 0; j<N; j++){
            scanf("%lf",*(matr + i)+j);
        }
    }
}
double det(double **matr, double pr, int N){
    if (N == 2){
        return pr * det22(matr);
    }
    double ans = 0.0;
    for (int i = 0;i<N;i++){
        double zn = 1.0;
        double **m2 = malloc((N - 1) * sizeof(double*));
        for (int jk = 0;jk<(N-1);jk++){
            *(m2 + jk) = malloc((N - 1)*sizeof(double));
        }
        if (i % 2 == 0){
            zn *= 1.0;
        }
        else{
            zn *= -1.0; 
        }
        double pr1 =  pr * zn * (*(*(matr) + i));
        min(matr,m2,i,N);
        ans+=det(m2,pr1,N-1);
        for (int p= 0;p< (N-1);p++){
            free(*(m2 + p));
        }
        free(m2);

    }
    return ans;
}
void min(double **matr, double **matr2,int stlb,int N){
    int i1 = 0;
    for (int i = 1; i < N;i++){
        int i2 = 0;
        for (int j = 0;j< N;j++){
            if (j != stlb){
                *(*(matr2 + i1)+ i2) = *(*(matr + i) + j);
                i2++;
            }
        }
        i1++;
    }
}
