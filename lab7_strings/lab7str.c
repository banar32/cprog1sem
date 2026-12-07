#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
int wrdcnt(char *text,int n);
int maxlen(char *text, int n);
void sort(char **words, int cnt);
int main(){
    char text[] = "orange apple banana kiwi";
    int len = strlen(text);
    int cnt = wrdcnt(text,len);
    char **wrds = malloc(cnt * sizeof(char*));
    int mxlen = maxlen(text,len) + 1;
    for (int i = 0;i<cnt;i++){
        *(wrds + i) = malloc(mxlen * sizeof(char));
    }
    int c1 = 0;
    int c2 = 0;
    for (int i = 0;i < len;i++){
        if (isspace(text[i])){
            wrds[c1][c2] = '\0';
            c1++;
            c2 = 0;
            continue;
        }
        wrds[c1][c2]=text[i];
        c2++;
    }
    wrds[c1][c2] = '\0';
    sort(wrds,cnt);
    for (int i = 0;i<cnt;i++){
        puts(wrds[i]);
    }
    for (int i = 0; i<cnt;i++){
        free(*(wrds + i));
    }
    free(wrds);

}
int wrdcnt(char *text,int n){
    int cnt = 1;
    for (int i = 0; i < n; i++){
        if (isspace(text[i])){
            cnt++;
        }
    }
    return cnt;
}
int maxlen(char *text, int n){
    int max_len = 0;
    int curl = 0;
    for (int i = 0; i < n; i++){
        if (isspace(text[i])){
            max_len = (curl > max_len) ? curl : max_len;
            curl = 0;
            continue;
        }
        curl++;
    }
    max_len = (curl > max_len) ? curl : max_len;
    return max_len;
}
void sort(char **words, int cnt){
    for (int i = 0;i<cnt-1;i++){
        int mn = i;
        for (int j = i; j < cnt;j++){
            mn = (strcmp(words[j],words[mn]) < 0) ? j : mn;
        }
        char *h = words[i];
        words[i] = words[mn];
        words[mn] = h;
    }
}

