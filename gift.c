#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

product* find_gift(){
    product* cur = p_head;
    int min;
    product* gift = NULL;
    while(cur != NULL){
        if(cur->price != -1 && cur->b_head != NULL){
            int price = cur->price - cur->b_head->cost;
            if(gift == NULL){
                min = price;
                gift = cur;
            }else if(price < min){ // 前面已經以pid由小排到大了
                min = price;
                gift = cur;
            }
        }
        cur = cur->next;
    }
    return gift;
}