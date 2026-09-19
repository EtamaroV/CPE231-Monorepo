#include <stdio.h>
#include <string.h>

typedef struct {
    char portfolioid[10];
    double riskscore;
}Portfolio;

int main(){
    int count;
    double buffer;
    char portid[10];

    scanf("%d",&count);
    Portfolio portfolio[count];
    for (int i = 0; i < count;i++){
        scanf("%9s : %lf", portid, &buffer);
        strcpy(portfolio[i].portfolioid,portid);
        portfolio[i].riskscore = buffer;
    }
    int len = sizeof(portfolio)/sizeof(Portfolio);
    for(int i = 0; i < len; i++){
        printf("%s : %lf\n", portfolio[i].portfolioid,portfolio[i].riskscore);
    }

}