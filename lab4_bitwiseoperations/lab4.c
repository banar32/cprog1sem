#include <stdio.h>
void Ispower(unsigned int  n){
	int fl = 0;
	int k;
	for (int i = 0; i < 32; i++){
			
		if (((n >> i) & 1) == 1){
			if (fl == 0){
				k = i;
				fl++;
				continue;
			}
			if (fl >= 1){
				fl++;
			}
		}
	}
	if (fl == 1){
		printf("YES, k = %d", k);
	}
	else{
		printf("NO");
	}
}

int main(){
	unsigned int n;
	scanf("%u", &n);
	Ispower(n);
}



