#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void report(){
    printf("REPORT\n");
    product* p = p_head;
    while(p != NULL){
        batch* cur = p->b_head;
        int stock = 0, value = 0;
        while(cur != NULL){
            stock += cur->qty;
            value += cur->qty * cur->cost;
            cur = cur->next;
        }
        if(stock > 0) printf("  %s stock=%d value=%d\n", p->pid, stock, value);
        p = p->next;
    }
    int profit = revenue - cogs - giftcost;
    printf("REVENUE %d\nCOGS %d\nGIFTCOST %d\nPROFIT %d\n", revenue, cogs, giftcost, profit);
}