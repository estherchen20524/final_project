#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

cart* cart_head = NULL;

//找購物車
cart* find_cid(char* cid){
    cart* cur = cart_head;
    while(cur != NULL){
        if(strcmp(cur->cid, cid) == 0){
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

//新增購物車
void add_cart(char* cid){
    cart* c = find_cid(cid);
    if(c == NULL){
        cart* c_new = malloc(sizeof(cart));
        if(c_new == NULL) exit(1);
        c_new->next = cart_head;
        strcpy(c_new->cid, cid);
        cart_head = c_new;
        c_new->c_head = NULL;
    }
}

//回傳同一購物車同一商品的總需求量
int add_list(char* cid, char* pid, int qty){
    cart* c = find_cid(cid);
    if(c == NULL) return -1;
    product* p = find_pid(pid);
    if(p == NULL) return 0;
    cart_list* cur = c->c_head;
    while(cur != NULL){
        if(strcmp(pid, cur->pid) == 0){
            cur->qty += qty;
            return cur->qty;
        }
        cur = cur->next;
    }
    cart_list* c_new = malloc(sizeof(cart_list));
    if(c_new == NULL) exit(1);
    add_cart_list(c, c_new, pid, qty);
    return c_new->qty;
}

//在購物車下新增一筆資料，以pid排序
void add_cart_list(cart* c, cart_list* c_new, char* pid, int qty){
    strcpy(c_new->pid, pid);
    c_new->qty = qty;
    c_new->next = NULL;
    cart_list* cur = c->c_head;
    cart_list* pre = NULL;
    while(cur != NULL && strcmp(cur->pid, pid) < 0){
        pre = cur;
        cur = cur->next;
    }
    if(pre == NULL){
        c_new->next = c->c_head;
        c->c_head = c_new;
    }else{
        c_new->next = cur;
        pre->next = c_new;
    }
}