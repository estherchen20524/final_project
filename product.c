#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int total_times = 1;
product* p_head = NULL;

int revenue = 0;
int cogs = 0;
int giftcost = 0;

//找是否出現過同個商品id
product* find_pid(char* pid){
    product* cur = p_head;
    while(cur != NULL){
        if(strcmp(cur->pid, pid) == 0){
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}


//插入新資料，以id排序
void add_product(char* pid, product* p_new){
    product* pre = NULL;
    product* cur = p_head;
    while(cur != NULL && strcmp(cur->pid, pid) < 0){
        pre = cur;
        cur = cur->next;
    }
    if(pre != NULL){ //插入中間或在末端添加
        p_new->next = pre->next;
        pre->next = p_new;
    }else{ //插在最前面
        p_new->next = p_head;
        p_head = p_new;
    }
}

//新增批次
void add_batch(product* p, int qty, int cost){
    batch* b_new = malloc(sizeof(batch));
    if(b_new == NULL) exit(1);
    b_new->id = total_times++;
    b_new->qty = qty;
    b_new->cost = cost;
    b_new->next = NULL;
    if(p->b_tail == NULL){
        p->b_head = b_new;
    }else{
        p->b_tail->next = b_new;
    }
    p->b_tail = b_new;
}

//讀檔
int import(char* filename){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        return -1;
    }

    char stock[1000];
    int count=0;
    while(fgets(stock, sizeof(stock), fp) != NULL){
        char pid[16], name[32];
        int qty, cost;

        char* p1 = strstr(stock, "#");
        strncpy(pid, stock, p1-stock);
        pid[p1 - stock] = '\0'; //sytcpy不自動補'\0'
        char* p2 = strstr(p1, "@");
        strncpy(name, p1+3, p2-(p1+3));
        name[p2 - (p1 + 3)] = '\0';
        char* p3 = strstr(p2, "&");
        qty = atoi(p2+3);
        cost = atoi(p3+3);
        
        product* p = find_pid(pid);
        if(p == NULL){
            p = malloc(sizeof(product));
            if(p == NULL){
                fclose(fp);
                exit(1);
            }
            add_product(pid, p);
            strcpy(p->pid, pid);
            strcpy(p->name, name);
            p->price =-1;
            p->b_head = NULL;
            p->b_tail = NULL;
            p->gift_count = 0;
            p->sale_count = 0;
            p->checkout_count = 0;
            p->stock = 0;
            //新資料都要初始化
        }
        add_batch(p, qty, cost);
        p->stock = product_qty(p);
        count++;
    }
    fclose(fp);
    return count;
}

//填價格
int add_price(char* pid, int price){
    product* p = find_pid(pid);
    if(p == NULL) return -1;
    p->price = price;
    return 0;
}

