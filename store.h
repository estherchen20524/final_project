#ifndef STORE_H
#define STORE_H 

typedef struct batch{
    int id;         
    int qty, cost;
    struct batch *next;
}batch;

typedef struct product{
    char pid[16], name[32];
    int price;
    int gift_count;
    int sale_count;
    int checkout_count;
    int stock;
    struct product *next;
    batch* b_head;
    batch* b_tail; 
}product;

typedef struct cart_list{
    char pid[16];
    int qty;
    struct cart_list* next;
}cart_list;

typedef struct cart{
    char cid[16];
    struct cart* next;
    cart_list* c_head;
}cart;


extern int promo;
extern int total_times;
extern cart* cart_head;
extern product* p_head;
extern int revenue;
extern int cogs;
extern int giftcost;
extern char pid1[16];
extern int num;
extern char pid2[16];
extern int n;
extern int discount;


int import(char* filename);
product* find_pid(char* pid);
void add_product(char* pid, product* p_new);
void add_batch(product* p, int qty, int cost);
int add_price(char* pid, int price);
void query(char* pid);
void report();
void quit();
cart* find_cid(char* cid);
void add_cart(char* cid);
int add_list(char* cid, char* pid, int qty);
void add_cart_list(cart* c, cart_list* c_new, char* pid, int qty);
void checkout(char* cid);
int take_stock(product* p, int require);
int product_qty(product* p);
void free_cart(char* cid);
int check(cart_list* curr, char* cid);
int promo_set(char* cid);
void save(char* filename);
int product_count();
int batch_count();
product* find_gift();
void load(char* filename);
void advice();

#endif
