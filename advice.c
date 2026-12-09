#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

void advice(){
    product* cur = p_head;
    int print = 0;
    while(cur != NULL){
        //未送出也未售出
        if(cur->sale_count + cur->gift_count == 0){
            cur = cur->next;
            continue;
        }
        //贈品達到一定標準或建議漲價
        if(cur->gift_count >= 5 && cur->gift_count * 100 >= 30 * (cur->sale_count + cur->gift_count)){
            print = 1;
            printf("GIFT-HEAVY %s gifts=%d sold=%d\n", cur->pid, cur->gift_count, cur->sale_count);
            int advice_price = (cur->price * 115 + 50) / 100;
            if(cur->price + 1 > advice_price) advice_price = cur->price + 1;
            printf("  ADVICE: price %d -> %d\n", cur->price, advice_price);
        }else{
            //還未有價格者或售出次數未達五次者不考慮
            if(cur->checkout_count < 5 || cur->price == -1){
                cur = cur->next;
                continue;
            }
            int stock = product_qty(cur);
            int total = cur->sale_count + cur->gift_count + stock;
            int rate = cur->sale_count * 100 / total;
            //售出原庫存的80%以上算"熱銷商品"
            if(cur->sale_count * 100 >= 80 * total){
                print = 1;
                //漲價價錢規則
                int advice_price = (cur->price * 115 + 50) / 100;
                if(cur->price + 1 > advice_price) advice_price = cur->price + 1;
                printf("HOT %s stock=%d sold=%d gifts=%d rate=%d%%\n", cur->pid, stock, cur->sale_count, cur->gift_count, rate);
                printf("  ADVICE: price %d -> %d\n", cur->price, advice_price);
                //庫存剩20%會提醒進貨
                if(stock * 100 <= cur->stock * 20){
                    printf("  RESTOCK\n");
                }
                //庫存為零
                if(stock == 0){
                    printf("  SOLD OUT\n");
                }
            //售出原庫存的20%以下算"滯銷商品"
            }else if(cur->sale_count * 100 <= 20 * total){
                print = 1;
                printf("SLOW %s stock=%d sold=%d gifts=%d rate=%d%%\n", cur->pid, stock, cur->sale_count, cur->gift_count, rate);
                batch* curr = cur->b_head;
                //利潤已為負數，不建議調價
                if(curr->cost >= cur->price){
                    printf("  ADVICE: no price cut (price %d is at cost %d)\n", cur->price, curr->cost);
                }else{
                    //降價價錢規則
                    int advice_price = (cur->price * 85 + 50) / 100;
                    if(curr->cost > advice_price) advice_price = curr->cost;
                    printf("  ADVICE: price %d -> %d\n", cur->price, advice_price);
                }
            }
        }
        cur = cur->next;
    }
    if(!print) printf("ADVISE: not enough data\n");
}