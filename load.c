#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void load(char* filename){
    FILE* fp = fopen(filename, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    quit();
    p_head = NULL;
    cart_head = NULL;
    promo = 0;
    char line[130];
    fgets(line, sizeof(line), fp);//因為商品名稱包含空白鍵，所以用fgets而不是fscanf
    int next_id;
    sscanf(line, "NEXT_BATCH %d", &next_id);
    total_times = 1;
    fgets(line, sizeof(line), fp);
    int product_count;
    sscanf(line, "PRODUCTS %d", &product_count);
    product* pre = NULL;
    for(int i=0; i<product_count; i++){
        fgets(line, sizeof(line), fp);
        char pid[16];
        int price;
        sscanf(line, "%s %d", pid, &price);
        product* p_new = malloc(sizeof(product));
        if(p_new == NULL) exit(1);
        fgets(line, sizeof(line), fp);
        line[strlen(line)-1] = '\0';
        strcpy(p_new->name, line);
        strcpy(p_new->pid, pid);
        p_new->price = price;
        p_new->b_head = NULL;
        p_new->b_tail = NULL;
        p_new->next = NULL;
        p_new->gift_count = 0;
        p_new->sale_count = 0;
        p_new->checkout_count = 0;
        p_new->stock = 0;
        if(pre == NULL){
            p_head = p_new;
        }else{
            pre->next = p_new;
        }
        pre = p_new;
    }
    fgets(line, sizeof(line), fp);
    sscanf(line, "PROMO %d", &promo);
    if(promo == 1){
        fgets(line, sizeof(line), fp);
        sscanf(line, "%s %d %s %d", pid1, &num, pid2, &n);
    }
    fgets(line, sizeof(line), fp);
    sscanf(line, "TOTALS %d %d %d", &revenue, &cogs, &giftcost);
    fgets(line, sizeof(line), fp);
    int batch_count;
    sscanf(line, "BATCHES %d", &batch_count);
    for(int i=0; i<batch_count; i++){
        fgets(line, sizeof(line), fp);
        char pid[16];
        int id, qty, cost;
        sscanf(line, "%s %d %d %d", pid, &id, &qty, &cost);
        product* p = find_pid(pid);
        add_batch(p, qty, cost); // 裡面包含total_times++; 所以一開始要初始化     
        p->stock = product_qty(p);  
        p->b_tail->id = id;
    }
    total_times = next_id;
    fclose(fp);
    printf("OK LOAD\n");
}