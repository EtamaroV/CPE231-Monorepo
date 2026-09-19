#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char orderId[10];
    int priceInCents; // Price in cents, e.g., 15025 ($150.25)
} Order;

int main() {
    int OrderCount = 0;
    int maxPrice = 0;

    printf("Please enter order count: ");
    scanf("%d", &OrderCount);

    if (OrderCount <= 0) {
        printf("\nOrder count must be greater than 0");
        return 1;
    }

    Order *orders = (Order *)malloc(OrderCount * sizeof(Order));

    if (orders == NULL) {
        printf("\nMemory allocation failed");
        return 1;
    }

    printf("\nInput (id priceInCents):\n");
    for (int i = 0; i < OrderCount; i++) {
        scanf("%s %d", orders[i].orderId, &orders[i].priceInCents);

        while (orders[i].priceInCents < 0) {
            printf("\nOrder price must be at least 0\nenter price: ");
            scanf("%d", &orders[i].priceInCents);
        }

        if (maxPrice < orders[i].priceInCents) {
            maxPrice = orders[i].priceInCents;
        }
    }

    int *cntArray = (int *)calloc(maxPrice + 1, sizeof(int));
    
    for (int i = 0; i < OrderCount; i++) {
        cntArray[orders[i].priceInCents]++;
    }

    for (int i = 1; i <= maxPrice; i++) {
        cntArray[i] += cntArray[i - 1];
    }

    Order *sortedOrders = (Order *)malloc(OrderCount * sizeof(Order));
    for (int i = OrderCount - 1; i >= 0; i--) {
        sortedOrders[cntArray[orders[i].priceInCents] - 1] = orders[i];
        cntArray[orders[i].priceInCents]--;
    }

    printf("\nOutput: ");
    for (int i = 0; i < OrderCount; i++) {
        printf("\n%s %d", sortedOrders[i].orderId, sortedOrders[i].priceInCents);
    }
    
    free(cntArray);
    return 0;
}

/*
input:

ORD-101 250000
ORD-102 1250
ORD-103 8900
ORD-104 1250
*/