#include "structures.h"
#include <stdlib.h>
#include <ctype.h>

// Stores parking history
static struct ParkingLog history[MAX_HISTORY];
static int historyCount = 0;

// Load parking history from MySQL
void loadParkingHistory(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    historyCount = 0;

    if (conn == NULL)
    {
        printf("Database unavailable.\n");
        return;
    }

    if (mysql_query(conn,
        "SELECT log_id, vehicle_no, vehicle_type, slot_no, "
        "entry_time, exit_time, fee FROM parking_log "
        "ORDER BY log_id DESC LIMIT 1000"))
    {
        printf("Query failed: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        if (mysql_field_count(conn) != 0)
            printf("Failed to retrieve history: %s\n", mysql_error(conn));

        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL &&
           historyCount < MAX_HISTORY)
    {
        history[historyCount].log_id =
            row[0] ? atoi(row[0]) : 0;

        history[historyCount].slotNo =
            row[3] ? atoi(row[3]) : 0;

        history[historyCount].fee =
            row[6] ? atoi(row[6]) : 0;

        snprintf(history[historyCount].vehicleNo,
                 sizeof(history[historyCount].vehicleNo),
                 "%s", row[1] ? row[1] : "");

        snprintf(history[historyCount].vehicleType,
                 sizeof(history[historyCount].vehicleType),
                 "%s", row[2] ? row[2] : "");

        snprintf(history[historyCount].entryTime,
                 sizeof(history[historyCount].entryTime),
                 "%s", row[4] ? row[4] : "");

        snprintf(history[historyCount].exitTime,
                 sizeof(history[historyCount].exitTime),
                 "%s", row[5] ? row[5] : "");

        historyCount++;
    }

    mysql_free_result(result);
}

// Display parking history
void displayParkingHistory(void)
{
    int i;

    if (historyCount == 0)
    {
        printf("No parking history found.\n");
        return;
    }

    printf("\n===== PARKING HISTORY =====\n");

    for (i = 0; i < historyCount; i++)
    {
        printf("\nLog ID: %d\n", history[i].log_id);
        printf("Vehicle: %s\n", history[i].vehicleNo);
        printf("Type: %s\n", history[i].vehicleType);
        printf("Slot: %d\n", history[i].slotNo);
        printf("Entry: %s\n", history[i].entryTime);
        printf("Exit: %s\n", history[i].exitTime);
        printf("Fee: Rs. %d\n", history[i].fee);
    }
}

// Search vehicle history
void searchVehicleHistory(void)
{
    char vehicleNo[15];
    int i, found = 0;

    printf("Enter vehicle number: ");
    scanf("%14s", vehicleNo);

    for (i = 0; vehicleNo[i] != '\0'; i++)
        vehicleNo[i] = toupper((unsigned char)vehicleNo[i]);

    for (i = 0; i < historyCount; i++)
    {
        if (strcmp(history[i].vehicleNo, vehicleNo) == 0)
        {
            printf("\nVehicle: %s\n", history[i].vehicleNo);
            printf("Type: %s\n", history[i].vehicleType);
            printf("Slot: %d\n", history[i].slotNo);
            printf("Entry: %s\n", history[i].entryTime);
            printf("Exit: %s\n", history[i].exitTime);
            printf("Fee: Rs. %d\n", history[i].fee);

            found = 1;
        }
    }

    if (found == 0)
        printf("Vehicle not found.\n");
}

// Daily report
void dailyReport(void)
{
    char date[11];
    int i, count = 0;
    long long total = 0;

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%10s", date);

    printf("\n===== DAILY REPORT =====\n");

    for (i = 0; i < historyCount; i++)
    {
        if (strncmp(history[i].exitTime, date, 10) == 0)
        {
            printf("Vehicle: %s | Fee: Rs. %d\n",
                   history[i].vehicleNo,
                   history[i].fee);

            total += history[i].fee;
            count++;
        }
    }

    printf("Transactions: %d\n", count);
    printf("Daily revenue: Rs. %lld\n", total);
}

// Revenue report
void revenueReport(void)
{
    int i;
    long long total = 0;

    for (i = 0; i < historyCount; i++)
        total += history[i].fee;

    printf("\n===== REVENUE REPORT =====\n");
    printf("Loaded transactions: %d\n", historyCount);
    printf("Loaded revenue: Rs. %lld\n", total);
}

// Vehicle type report
void vehicleTypeReport(void)
{
    int i, cars = 0, bikes = 0, others = 0;

    for (i = 0; i < historyCount; i++)
    {
        if (strcmp(history[i].vehicleType, "CAR") == 0)
            cars++;

        else if (strcmp(history[i].vehicleType, "BIKE") == 0)
            bikes++;

        else
            others++;
    }

    printf("\n===== VEHICLE TYPE REPORT =====\n");
    printf("Cars: %d\n", cars);
    printf("Bikes: %d\n", bikes);
    printf("Others: %d\n", others);
}

// Partition for Quick Sort
int partition(int low, int high)
{
    int pivot = history[high].fee;
    int i = low - 1;
    int j;

    struct ParkingLog temp;

    for (j = low; j < high; j++)
    {
        if (history[j].fee <= pivot)
        {
            i++;

            temp = history[i];
            history[i] = history[j];
            history[j] = temp;
        }
    }

    temp = history[i + 1];
    history[i + 1] = history[high];
    history[high] = temp;

    return i + 1;
}

// Quick Sort
void quickSort(int low, int high)
{
    int pivot;

    if (low < 0 || high >= historyCount)
        return;

    if (low < high)
    {
        pivot = partition(low, high);

        quickSort(low, pivot - 1);
        quickSort(pivot + 1, high);
    }
}

// Reports menu
void reportsMenu(MYSQL *conn)
{
    int choice;

    if (conn == NULL)
    {
        printf("Database unavailable.\n");
        return;
    }

    loadParkingHistory(conn);

    do
    {
        printf("\n===== REPORTS MENU =====\n");
        printf("1. Display Parking History\n");
        printf("2. Search Vehicle History\n");
        printf("3. Daily Report\n");
        printf("4. Revenue Report\n");
        printf("5. Vehicle Type Report\n");
        printf("6. Sort History by Fee\n");
        printf("7. Back\n");

        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                displayParkingHistory();
                break;

            case 2:
                searchVehicleHistory();
                break;

            case 3:
                dailyReport();
                break;

            case 4:
                revenueReport();
                break;

            case 5:
                vehicleTypeReport();
                break;

            case 6:
                quickSort(0, historyCount - 1);
                printf("\nHistory sorted by fee in ascending order.\n");
                displayParkingHistory();
                break;

            case 7:
                printf("Returning to main menu.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 7);
}