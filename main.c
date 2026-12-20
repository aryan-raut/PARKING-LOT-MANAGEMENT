#include <stdio.h>
#include <stdlib.h>
#include <mysql/mysql.h>

#include "structures.h"

// Include all project modules
#include "parking.c"
#include "queue.c"
#include "vehicle.c"
#include "report.c"
#include "valet.c"


int main(void)
{
    MYSQL *conn;
    int choice;

    // Initialize MySQL
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return 1;
    }

    // Connect to database
    if (mysql_real_connect(conn,
                           "localhost",
                           "root",
                           "Aryan@MySQL2026",
                           "parking_lot",
                           3306,
                           NULL,
                           0) == NULL)
    {
        printf("Database connection failed!\n");
        printf("Error: %s\n", mysql_error(conn));

        mysql_close(conn);
        return 1;
    }

    printf("\n========================================\n");
    printf("     PARKING LOT MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("Database connected successfully!\n");

    // Initialize parking and queue
    initializeSlots();
    initializeQueue();

    // Load existing parking and waiting records
    initializeParkingSystem(conn);

    // Main menu
    do
    {
        printf("\n========================================\n");
        printf("           MAIN MENU\n");
        printf("========================================\n");

        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit\n");
        printf("3. Display Parking Slots\n");
        printf("4. Display Waiting Queue\n");
        printf("5. Reports and History\n");
        printf("6. Valet Parking\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                vehicleEntry(conn);
                break;

            case 2:
                vehicleExit(conn);
                break;

            case 3:
                displaySlots();
                break;

            case 4:
                displayQueue();
                break;

            case 5:
                reportsMenu(conn);
                break;

            case 6:
                valetMenu();
                break;

            case 7:
                printf("\nExiting Parking Lot Management System...\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1-7.\n");
        }

    } while (choice != 7);

    // Close database connection
    mysql_close(conn);

    printf("\nDatabase connection closed successfully.\n");
    printf("Thank you for using our system!\n");

    return 0;
}