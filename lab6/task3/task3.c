#include <stdio.h>

int max(int a, int b){
    if (a > b) return a;
    return b;
}

int EOD(int N[], int len){
    int F[len+1];
    F[0] = 0; F[1] = N[len-1]+1;
    for (int i = 1; i < len;i++){
        int calc = N[len-i-1] + 1;
        F[i+1] = max(calc + F[max(0, i + 1 - calc)], F[i]);
    }
    return F[len];
}

int main(){
    int buf;
    scanf("%d", &buf);
    int N[buf];
    for(int i = 0;i < buf; i++){
        scanf("%d", &N[i]);
    }
    int len = sizeof(N)/sizeof(N[0]);
    int ans = EOD(N,len);
    printf("%d", ans);
    
    return 0;

}