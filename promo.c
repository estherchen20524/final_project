#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int promo = 0;
char pid1[16];
int num;
char pid2[16];
int n;
int discount = 100;

int promo_set(char* cid){
    cart* c = find_cid(cid);
    cart_list* cur = c->c_head;
    int require = 0;
    while(cur != NULL){
        if(strcmp(cur->pid, pid1) == 0){
            require += cur->qty;
        }
        cur = cur->next;
    }
    if(require >= num){
        discount = n;
        return 1;
    }else{
        discount = 100;
        return 0;
    }
}