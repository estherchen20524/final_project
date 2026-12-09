#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void checkout(char* cid){
    cart* cur = find_cid(cid);
    if(cur == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    cart_list* curr = cur->c_head;
    int t = check(curr, cid);
    int total = 0, cost = 0, subtotal;
    if(t != 1) return;
    printf("RECEIPT %s\n", cid);
    int pass = promo_set(cid);
    while(curr != NULL){
        product* p = find_pid(curr->pid);
        cost += take_stock(p, curr->qty);
        if(promo && pass && strcmp(curr->pid, pid2) == 0){
            subtotal = (p->price * curr->qty * discount + 50) / 100 ;
            printf("  %s x%d @%d *%d%% = %d\n", p->pid, curr->qty, p->price, discount, subtotal);
        }else{
            subtotal = (p->price * curr->qty * 100 + 50) / 100 ;
            printf("  %s x%d @%d = %d\n", p->pid, curr->qty, p->price, subtotal);
        }
        p->sale_count += curr->qty;
        p->checkout_count++;
        total += subtotal;
        curr = curr->next;
    }
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);
    int profit = total - cost;
    int k = total/1000;
    int count = 0, gift_cost;
    if(k == 0) printf("GIFT none\n");
    for(int i=0; i<k; i++){
        product* gift = find_gift();
        if(gift == NULL){
            if(count == 0) printf("GIFT none\n");
            printf("GIFT_SHORT %d\n", k - count);
            break;
        }else{
            gift->gift_count++;
            gift_cost = take_stock(gift, 1);
            printf("GIFT %s @%d\n", gift->pid, gift_cost);
            profit -= gift_cost;
            giftcost += gift_cost;
            count++;
        }
    }
    printf("PROFIT %d\n", profit);
    revenue += total;
    cogs += cost;
    free_cart(cid);
}

//檢查
int check(cart_list* curr, char* cid){
    while(curr != NULL){
        product* p = find_pid(curr->pid);
        if(p->price == -1){
            printf("ERR NO_PRICE\n");
            free_cart(cid);
            return -1;
        }
        int total_qty = product_qty(p);
        if(curr->qty > total_qty){
            printf("ERR INSUFFICIENT %s\n", curr->pid);
            free_cart(cid);
            return -1;
        }
        curr = curr->next;
    }
    return 1;
}

//從庫存取貨
int take_stock(product* p, int require){
    int cost = 0;
    batch* cur = p->b_head;
    while(cur != NULL && require != 0){
        if(require >= cur->qty){
            require -= cur->qty;
            cost += cur->qty * cur->cost;
            if(cur == p->b_tail){
                p->b_tail = NULL;
                p->b_head = NULL;
            }else{
                p->b_head = cur->next;
            }
            free(cur);
            cur = p->b_head;
        }else{
            cost += require * cur->cost;
            cur->qty -= require;
            require = 0;
        }
    }
    return cost;
}

//總庫存量
int product_qty(product* p){
    batch* cur = p->b_head;
    int total_qty=0;
    while(cur != NULL){
        total_qty += cur->qty;
        cur = cur->next;
    }
    return total_qty;
}

//關購物車
void free_cart(char* cid){
    cart* pre = NULL;
    cart* cur = cart_head;
    while(cur != NULL && strcmp(cur->cid, cid) != 0){
        pre = cur;
        cur = cur->next;
    }
    if(pre == NULL){
        cart_head = cur->next;
    }else{
        pre->next = cur->next;
    }
    cart_list* curr = cur->c_head;
    while(curr != NULL){
        cart_list* prev = curr;
        curr = curr->next;
        free(prev);
    }
    free(cur);
}