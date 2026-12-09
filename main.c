#include <stdio.h>
#include <string.h>
#include "store.h"

int main(){
    char first[10];
    while(scanf("%s", first) != EOF){ //scanf回傳的是讀到的項目數量，所以是EOF而非NULL
        if(strcmp(first, "IMPORT") == 0){
            char filename[130];
            scanf("%s", filename);
            int count = import(filename);
            if(count == -1){
                printf("ERR FILE_OPEN\n");
                continue;
            }
            printf("OK IMPORT %d\n", count);
        }else if(strcmp(first, "PRICE") == 0){
            char pid[16];
            int price;
            scanf("%s%d", pid, &price);
            int a = add_price(pid, price);
            if(a == -1){
                printf("ERR NO_PRODUCT\n");
            }else{
                printf("OK PRICE %s %d\n", pid, price);
            }
        }else if(strcmp(first, "CART") == 0){
            char cid[16];
            scanf("%s", cid);
            printf("OK CART %s\n", cid);
            add_cart(cid);
        }else if(strcmp(first, "ADD") == 0){
            char cid[16], pid[16];
            int qty;
            scanf("%s%s%d", cid, pid, &qty);
            int c = add_list(cid, pid, qty);
            if(c == -1) printf("ERR NO_CART\n");
            else if(c == 0) printf("ERR NO_PRODUCT\n");
            else printf("OK ADD %s %s %d\n", cid, pid, c);
        }else if(strcmp(first, "CHECKOUT") == 0){
            char cid[16];
            scanf("%s", cid);
            checkout(cid);
        }else if(strcmp(first, "PROMO") == 0){
            scanf("%s%d%s%d", pid1, &num, pid2, &n);
            printf("OK PROMO\n");
            promo = 1;
        }else if(strcmp(first, "SAVE") == 0){
            char filename[130];
            scanf("%s", filename);
            save(filename);
        }else if(strcmp(first, "LOAD") == 0){
            char filename[130];
            scanf("%s", filename);
            load(filename);
        }else if(strcmp(first, "QUERY") == 0){
            char pid[16];
            scanf("%s", pid);
            query(pid);
        }else if(strcmp(first, "ADVICE") == 0){
            advice();
        }else if(strcmp(first, "REPORT") == 0){
            report();                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
        }else if(strcmp(first, "QUIT") == 0){
            quit();
            printf("BYE\n");
            return 0;
        }
    }
}