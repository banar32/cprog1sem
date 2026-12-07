#include <stdlib.h>
#include <stdio.h>
#include <time.h>
int check_finish(int **matr, int N);
void randzap(int **matr,int N);
void tr(int **matr,int N);
void shh(int *matr, int N);
int sp(int *matr, int N);
void sr(int *matr,int N);
int sdvig(int **matr,int N);
int mainsdvig(int **matr,int N,char k);
void printm(int **matr, int N);
void cpym(int **matr2, int **matr1, int N);
int ***prev(int ***history,int **matr, int *k,int N);
int ***otkat(int ***history,int **matr, int *k,int N);
int sravnm(int **matr1, int**matr2,int N);
int *scr(int *scor,int *curscor,int *k);
int *otkatscr(int *scor,int *curscor,int *k);
int main(){
    srand(time(NULL));
    int N;
    printf("Введите n:");
    scanf("%d",&N);
    int **p = malloc(N * sizeof(int*));
    for (int i = 0;i<N;i++){
        *(p + i) = calloc(N,sizeof(int));
    }
    int **p1 = malloc(N * sizeof(int*));
    for (int i = 0;i<N;i++){
        *(p1 + i) = calloc(N,sizeof(int));
    }
    int ***history = NULL;
    int *scor=NULL;
    int k = 0;
    int curscore = 0;
    char key;
    randzap(p,N);
    randzap(p,N);
    while(1){
        printm(p,N);
        printf("Score: %d\n",curscore);
        if (check_finish(p,N) == 1){
            printf("Игра окончена\n");
            break;
        }
        scanf(" %c",&key);
        if (key == 'b'){
            history=otkat(history,p,&k,N);
            scor=otkatscr(scor,&curscore,&k);
            continue;
        }
        cpym(p1,p,N);
        history = prev(history,p,&k,N);
        scor=scr(scor,&curscore,&k);
        int mezhscore = mainsdvig(p,N,key);
        curscore+=mezhscore;
        int ks = sravnm(p,p1,N);
        if (ks == 0){
            history = otkat(history,p,&k,N);
            scor=otkatscr(scor,&curscore,&k);
        }
        else{
            randzap(p,N); 
        }
    }
}
int check_finish(int **matr,int N){
    for (int i =0;i<N;i++){
        for (int j = 0;j<N;j++){
            if (matr[i][j] ==0){
                return 0;
            }
        }
    }
    int a = 0;
    for (int i =0;i<N;i++){
        for (int j=0;j<N;j++){
            if (i-1>=0){
                if (matr[i][j] == matr[i-1][j]){
                    a++;
                    break;
                }
            }
            if (i+1<N){
                if (matr[i][j] == matr[i+1][j]){
                    a++;
                    break;
                }
            }
            if (j-1>=0){
                if (matr[i][j] == matr[i][j-1]){
                    a++;
                    break;
                }
            }
            if (j+1<N){
                if (matr[i][j] == matr[i][j+1]){
                    a++;
                    break;
                }
            }
        }
        if (a > 0){
            break;
        }
    }
    if (a == 0){
        return 1;
    }
    else{
        return 0;
    }
}
void randzap(int **matr,int N){   
    int *help = malloc(2*N*N * sizeof(int));
    int cnt = 0;
    for (int i = 0;i<N;i++){
        for (int j =0;j<N;j++){
            if (matr[i][j] == 0){
                help[cnt] = i;
                cnt++;
                help[cnt] = j;
                cnt++;
            }
        }
    }
    cnt = cnt / 2;
    int ans = rand() % (cnt);
    int i1 = help[ans*2];
    int j1 = help[ans*2 + 1];
    matr[i1][j1] = ((rand() % 2)+1) * 2;
    free(help);
    
}
void tr(int **matr, int N){
    for (int i = 0;i<N;i++){
        for (int j =0;j<i;j++){
            int h = matr[i][j];
            matr[i][j] = matr[j][i];
            matr[j][i] = h;
        }
    }
}
void shh(int *matr, int N){
    int sh = 0;
    for (int i=0;i<N;i++){
        if (matr[i] != 0){
            matr[sh] = matr[i];
            sh++;
        }
    }
    for (;sh<N;sh++){
        matr[sh] = 0;

    }
}
int sp(int *matr, int N){
    int pts = 0;
    for (int i=0;i<N-1;i++){
        if (matr[i] == matr[i+1] && matr[i] != 0){
            matr[i] *= 2;
            matr[i+1] = 0;
            pts+=matr[i];
            i++;
        }
    }
    return pts;
}
void sr(int *matr,int N){
    for (int i=0;i<N/2;i++){
        int h = matr[i];
        matr[i]= matr[N-1-i];
        matr[N-1-i]=h;
    }
}
int sdvig(int **matr,int N){
    int score = 0;
    for (int i = 0;i<N;i++){
        shh(matr[i],N);
        score += sp(matr[i],N);
        shh(matr[i],N);
    }
    return score;
}
int mainsdvig(int **matr,int N,char k){
    int score = 0;
    switch(k){
        case 'a':
            score += sdvig(matr,N);
            break;
        case 'd':
            for (int i = 0;i<N;i++){
                sr(matr[i],N);
            }
            score += sdvig(matr,N);
            for (int i = 0;i<N;i++){
                sr(matr[i],N);
            }
            break;
        case 's':
            tr(matr,N);
            for (int i = 0;i<N;i++){
                sr(matr[i],N);
            }
            score += sdvig(matr,N);
            for (int i = 0;i<N;i++){
                sr(matr[i],N);
            }
            tr(matr,N);
            break;
        case 'w':
            tr(matr,N);
            score += sdvig(matr,N);
            tr(matr,N);
            break;
    }
    return score;
}
void printm(int **matr, int N){
    for (int i = 0;i<N;i++){
        for(int j=0;j<N;j++){
            printf("%4d",matr[i][j]);
        }
        printf("\n");
    }

}
void cpym(int **matr2, int **matr1, int N){
    for (int i=0;i<N;i++){
        for (int j=0;j<N;j++){
            matr2[i][j] = matr1[i][j];
        }
    }
}
int ***prev(int ***history,int **matr, int *k,int N){
    int ***h = realloc(history, (*k + 1) * sizeof(int**));
    if (h != NULL){
        history = h;
        history[*k]=calloc(N,sizeof(int*));
        for(int i = 0;i<N;i++){
            history[*k][i]=calloc(N,sizeof(int));
        }
        cpym(history[*k],matr,N);
        *k += 1;
    }
    return history;
}
int ***otkat(int ***history,int **matr, int *k,int N){
    if (*k <= 0){
        return history;
    }
    *k -= 1;
    cpym(matr,history[*k],N);
    for (int i = 0;i<N;i++){
        free(history[*k][i]);
    }
    free(history[*k]);
    if (*k > 0){
        int ***h = realloc(history,*k * sizeof(int**));
        history = h;
    }
    else{
        free(history);
        history = NULL;
    }
    return history;
}
int sravnm(int **matr1, int**matr2,int N){
    int hl = 0;
    for (int i = 0;i<N;i++){
        for (int j = 0;j<N;j++){
            if (matr1[i][j] != matr2[i][j]){
                return 1;
            }
        }
    }
    return hl;
}
int *scr(int *scor,int *curscor,int *k){
    int *h = realloc(scor,((*k-1) + 1)*sizeof(int));
    if (h != NULL){
        scor = h;
        h[*k-1] = *curscor;
    }
    else{
        free(scor);
        scor=NULL;
    }
    return scor;
}
int *otkatscr(int *scor,int *curscor,int *k){
    if (*k <= 0){
        return scor;
    }
    else {
        *curscor = scor[*k];
    }
    if (*k > 0){
        scor = realloc(scor,(*k) * sizeof(int));
    }
    else{
        free(scor);
        scor = NULL;
    }
   return scor;
}