#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void quit(){
    product* cur_p = p_head;
    while(cur_p != NULL){
        product* pre = cur_p;
        cur_p = cur_p->next;
        batch* curr = pre->b_head;
        while(curr != NULL){
            batch* prev = curr;
            curr = curr->next;
            free(prev);
        }
        free(pre);
    }
    cart* cur_c = cart_head;
    while(cur_c != NULL){
        cart* pre = cur_c;
        cur_c = cur_c->next;
        cart_list* curr = pre->c_head;
        while(curr != NULL){
            cart_list* prev = curr;
            curr = curr->next;
            free(prev);
        }
        free(pre);
    }
}

