#include <stdio.h>
#include <string.h>
#include <mysql.h>
#include "product.h"

void addProduct(MYSQL *conn)
{
    struct Product p;
    char query[500];

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);

    printf("Enter Product Name: ");
    scanf("%s", p.name);

    printf("Enter Category: ");
    scanf("%s", p.category);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    printf("Enter Minimum Stock Level: ");
    scanf("%d", &p.min_stock);

    sprintf(query,
        "INSERT INTO products VALUES (%d, '%s', '%s', %d, %.2f, %d)",
        p.id, p.name, p.category, p.quantity, p.price, p.min_stock);

    if (mysql_query(conn, query))
    {
        printf("Error adding product: %s\n", mysql_error(conn));
    }
    else
    {
        printf("Product added successfully!\n");
    }
}
void viewProduct(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    char query[] = "SELECT * FROM products";

    if (mysql_query(conn, query))
    {
        printf("Error fetching products: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Error storing result: %s\n", mysql_error(conn));
        return;
    }

    printf("\n------------------------------------------------------------\n");
    printf("ID | Name | Category | Quantity | Price | Min Stock\n");
    printf("------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(res)))
    {
        printf("%s | %s | %s | %s | %s | %s\n",
               row[0], row[1], row[2], row[3], row[4], row[5]);
    }

    printf("------------------------------------------------------------\n");

    mysql_free_result(res);
}
void updateProduct(MYSQL *conn)
{
    int id;
    int newQuantity;
    float newPrice;
    char query[300];

    printf("\nEnter Product ID to Update: ");
    scanf("%d", &id);

    printf("Enter New Quantity: ");
    scanf("%d", &newQuantity);

    printf("Enter New Price: ");
    scanf("%f", &newPrice);

    sprintf(query,
        "UPDATE products SET quantity = %d, price = %.2f WHERE id = %d",
        newQuantity, newPrice, id);

    if (mysql_query(conn, query))
    {
        printf("Error updating product: %s\n", mysql_error(conn));
    }
    else
    {
        if (mysql_affected_rows(conn) == 0)
        {
            printf("No product found with ID %d\n", id);
        }
        else
        {
            printf("Product updated successfully!\n");
        }
    }
}
void deleteProduct(MYSQL *conn)
{
    int id;
    char query[200];

    printf("\nEnter Product ID to Delete: ");
    scanf("%d", &id);

    sprintf(query, "DELETE FROM products WHERE id = %d", id);

    if (mysql_query(conn, query))
    {
        printf("Error deleting product: %s\n", mysql_error(conn));
    }
    else
    {
        if (mysql_affected_rows(conn) == 0)
        {
            printf("No product found with ID %d\n", id);
        }
        else
        {
            printf("Product deleted successfully!\n");
        }
    }
}
void stockIn(MYSQL *conn)
{
    int id, addQty;
    char query[300];

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    printf("Enter Quantity to Add: ");
    scanf("%d", &addQty);

    sprintf(query,
        "UPDATE products SET quantity = quantity + %d WHERE id = %d",
        addQty, id);

    if (mysql_query(conn, query))
    {
        printf("Error in Stock In: %s\n", mysql_error(conn));
    }
    else
    {
        if (mysql_affected_rows(conn) == 0)
            printf("Product ID not found!\n");
        else
            printf("Stock added successfully!\n");
    }
}
void stockOut(MYSQL *conn)
{
    int id, removeQty;
    int currentQty;
    char query[300];
    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    printf("Enter Quantity to Remove: ");
    scanf("%d", &removeQty);

    sprintf(query,
        "SELECT quantity FROM products WHERE id = %d",
        id);

    if (mysql_query(conn, query))
    {
        printf("Error fetching product: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if ((row = mysql_fetch_row(res)) == NULL)
    {
        printf("Product not found!\n");
        mysql_free_result(res);
        return;
    }

    currentQty = atoi(row[0]);
    mysql_free_result(res);

    if (removeQty > currentQty)
    {
        printf("Insufficient stock! Available: %d\n", currentQty);
        return;
    }

    sprintf(query,
        "UPDATE products SET quantity = quantity - %d WHERE id = %d",
        removeQty, id);

    if (mysql_query(conn, query))
    {
        printf("Error in Stock Out: %s\n", mysql_error(conn));
    }
    else
    {
        printf("Stock removed successfully!\n");
    }
}
void lowStockReport(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    char query[] = 
        "SELECT id, name, quantity, min_stock FROM products WHERE quantity < min_stock";

    if (mysql_query(conn, query))
    {
        printf("Error generating report: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Error storing result: %s\n", mysql_error(conn));
        return;
    }

    printf("\n⚠ LOW STOCK REPORT ⚠\n");
    printf("-------------------------------------\n");
    printf("ID | Name | Quantity | Min Stock\n");
    printf("-------------------------------------\n");

    int found = 0;

    while ((row = mysql_fetch_row(res)))
    {
        printf("%s | %s | %s | %s\n",
               row[0], row[1], row[2], row[3]);
        found = 1;
    }

    if (!found)
    {
        printf("All products have sufficient stock 👍\n");
    }

    printf("-------------------------------------\n");

    mysql_free_result(res);
}
void searchProduct(MYSQL *conn)
{
    int choice;
    int id;
    char name[50];
    char query[300];

    MYSQL_RES *res;
    MYSQL_ROW row;

    printf("\nSearch Product By:\n");
    printf("1. Product ID\n");
    printf("2. Product Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter Product ID: ");
        scanf("%d", &id);

        sprintf(query,
                "SELECT * FROM products WHERE id = %d",
                id);
    }
    else if (choice == 2)
    {
        printf("Enter Product Name: ");
        scanf("%s", name);

        sprintf(query,
                "SELECT * FROM products WHERE name = '%s'",
                name);
    }
    else
    {
        printf("Invalid choice!\n");
        return;
    }

    if (mysql_query(conn, query))
    {
        printf("Search Error: %s\n", mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if ((row = mysql_fetch_row(res)) == NULL)
    {
        printf("Product not found!\n");
        mysql_free_result(res);
        return;
    }

    printf("\n--- PRODUCT DETAILS ---\n");
    printf("ID       : %s\n", row[0]);
    printf("Name     : %s\n", row[1]);
    printf("Category : %s\n", row[2]);
    printf("Quantity : %s\n", row[3]);
    printf("Price    : %s\n", row[4]);
    printf("MinStock : %s\n", row[5]);

    mysql_free_result(res);
}








