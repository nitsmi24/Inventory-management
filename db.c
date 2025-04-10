#include <stdio.h>
#include "db.h"

#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASS "Mishra24@2101_nitya"
#define DB_NAME "inventory_db"
#define MAX_INPUT 256

MYSQL* connectDB()
{
    MYSQL *conn;

    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL Initialization Failed\n");
        return NULL;
    }

    conn = mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS, DB_NAME, 0, NULL, 0);

    if (conn == NULL)
    {
        printf("Connection Failed: %s\n", mysql_error(conn));
        return NULL;
    }

    printf("Database Connected Successfully\n");
    return conn;
}
