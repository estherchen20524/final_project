#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void query(char* pid){
    product* p = find_pid(pid);
    if(p == NULL){
        printf("ERR NO_PRODUCT\n");
    }else{
        batch* cur = p->b_head;
        int stock=0;
        while(cur != NULL){
            stock += cur->qty;
            cur = cur->next;
        }
        if(p->price == -1){
            printf("QUERY %s %s price=none stock=%d\n", pid, p->name, stock);
        }else{
            printf("QUERY %s %s price=%d stock=%d\n", pid, p->name, p->price, stock);
        }
        cur = p->b_head;
        while(cur != NULL){
            printf("  #%d qty=%d cost=%d\n", cur->id, cur->qty, cur->cost);
            cur = cur->next;
        }
    }
}