#ifndef PRODUCT_H
#define PRODUCT_H

struct Product
{
    int id;
    char name[50];
    char category[30];
    int quantity;
    float price;
    int min_stock;
};

void addProduct(MYSQL *conn);
void viewProduct(MYSQL *conn);
void updateProduct(MYSQL *conn);
void deleteProduct(MYSQL *conn);
void stockIn(MYSQL *conn);
void stockOut(MYSQL *conn);
void lowStockReport(MYSQL *conn);
void lowStockReport(MYSQL *conn);
void searchProduct(MYSQL *conn);
#endif
