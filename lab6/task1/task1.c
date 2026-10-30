#include<stdio.h>

int main(){
    int n;
    scanf("%d",&n);

    int num[n];
    int dpTrue[n];
    int dpFalse[n];

    for(int i=0; i<n; i++){
        scanf("%d",&num[i]);
        dpTrue[i] = 1;
        dpFalse[i] = 1;
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++){
            if(num[j] < num[i]){
                if(dpFalse[j] + 1 > dpTrue[i]){
                    dpTrue[i] = dpFalse[j] + 1; 
                }
            }else if(num[j] > num[i]){
                if(dpTrue[j] + 1 > dpFalse[i]){
                    dpFalse[i] = dpTrue[j] + 1; 
                }
            }
        }
    }

    for(int i=0; i<n ;i++){
        printf("%d ",dpTrue[i]);
    }
    printf("\n");

    for(int i=0; i<n ;i++){
        printf("%d ",dpFalse[i]);
    }
    printf("\n");

    return 0;
}