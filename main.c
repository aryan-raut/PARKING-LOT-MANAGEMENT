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

    // 1. Initialize MySQL
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("\nMySQL initialization failed!\n");
        return 1;
    }

    // 2. Connect to Database
    if (mysql_real_connect(conn, "localhost", "root", "Aryan@MySQL2026",
                           "parking_lot", 3306, NULL, 0) == NULL)
    {
        printf("\nDatabase connection failed!\n");
        printf("Error: %s\n", mysql_error(conn));

        mysql_close(conn);
        return 1;
    }

    
    printf("   PARKING LOT MANAGEMENT SYSTEM\n");
    

    printf("\nDatabase connected successfully!\n");


    // 3. Initialize Parking System
    initializeSlots();
    initializeQueue();

    // Load existing parking and waiting records from database
    initializeParkingSystem(conn);


    // 4. Main Menu
    do
    {
        
        printf("       PARKING LOT MANAGEMENT\n");
       

        printf("\n1. Vehicle Entry");
        printf("\n2. Vehicle Exit");
        printf("\n3. Display Parking Slots");
        printf("\n4. Display Waiting Queue");
        printf("\n5. Parking History and Reports");
        printf("\n6. Valet Parking");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
            continue;
        }

        // 5. Execute selected operation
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
                printf("\nThank you for using Parking Lot Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 7);


    // 6. Close Database Connection
    mysql_close(conn);

    printf("\nDatabase connection closed successfully!\n");

    return 0;
}