#include <stdio.h>
#include <mysql.h>
#include "db.h"
#include "menu.h"
#include "product.h"


int main()
{
    MYSQL *conn;
    int choice;

    conn = connectDB();

    if (conn == NULL)
    {
        return 1;
    }

    while (1)
    {
        showMenu();
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addProduct(conn);
                break;


            case 2:
    viewProduct(conn);
    break;


            case 3:
    updateProduct(conn);
    break;


           case 4:
    deleteProduct(conn);
    break;


          case 5:
    stockIn(conn);
    break;

case 6:
    stockOut(conn);
    break;


            case 7:
    lowStockReport(conn);
    break;

            case 8:
    searchProduct(conn);
    break;

            case 9:
                printf("Exiting program...\n");
                mysql_close(conn);
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
