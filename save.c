#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void save(char* filename){
    FILE *fp = fopen(filename, "w");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    printf("OK SAVE\n");
    fprintf(fp, "NEXT_BATCH %d\n", total_times);
    fprintf(fp, "PRODUCTS %d\n", product_count());
    product* p = p_head;
    while(p != NULL){
        fprintf(fp, "%s %d\n", p->pid, p->price);
        fprintf(fp, "%s\n", p->name);
        p = p->next;
    }
    fprintf(fp, "PROMO %d\n", promo);
    if(promo) fprintf(fp, "%s %d %s %d\n", pid1, num, pid2, n);
    fprintf(fp, "TOTALS %d %d %d\n", revenue, cogs, giftcost);
    fprintf(fp, "BATCHES %d\n", batch_count());
    product* cur = p_head;
    while(cur != NULL){
        batch* curr = cur->b_head;
        while(curr != NULL){
            fprintf(fp, "%s %d %d %d\n", cur->pid, curr->id, curr->qty, curr->cost);
            curr = curr->next;
        }
        cur = cur->next;
    }
    fclose(fp);
}

int product_count(){
    int count = 0;
    product* cur = p_head;
    while(cur != NULL){
        count++;
        cur = cur->next;
    }
    return count;
}

int batch_count(){
    int count = 0;
    product* cur = p_head;
    while(cur != NULL){
        batch* curr = cur->b_head;
        while(curr != NULL){
            count++;
            curr = curr->next;
        }
        cur = cur->next;
    }
    return count;
}