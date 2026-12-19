#include "structures.h"
#include <stdlib.h>
#include <ctype.h>

// Check whether vehicle is already parked or waiting
int checkDuplicateVehicle(const char vehicleNo[])
{
    if (searchVehicle(vehicleNo) != -1 ||
        searchQueue(vehicleNo) != -1)
    {
        return 1;
    }

    return 0;
}

// Calculate parking fee
// CAR = Rs. 40 per hour
// BIKE = Rs. 20 per hour
// Partial hours are rounded up
int calculateFee(const char vehicleType[], time_t entryTime, time_t exitTime)
{
    int seconds;
    int hours;

    seconds = (int)difftime(exitTime, entryTime);

    if (seconds < 0)
        return 0;

    hours = (seconds + 3599) / 3600;

    if (hours < 1)
        hours = 1;

    if (strcmp(vehicleType, "CAR") == 0)
        return hours * 40;

    else if (strcmp(vehicleType, "BIKE") == 0)
        return hours * 20;

    return 0;
}

// Restore parked and waiting vehicles from database
void initializeParkingSystem(MYSQL *conn)
{
    MYSQL_RES *res;
    MYSQL_ROW row;

    struct Vehicle vehicle;
    int slotNo;
    time_t entryTime;

    // Restore parked vehicles
    if (mysql_query(conn,
        "SELECT slot_no, vehicle_no, vehicle_type, "
        "UNIX_TIMESTAMP(entry_time) FROM parked ORDER BY slot_no") != 0)
    {
        printf("\nError loading parked vehicles: %s\n",
               mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("\nError reading parked records.\n");
        return;
    }

    while ((row = mysql_fetch_row(res)) != NULL)
    {
        slotNo = atoi(row[0]);

        strcpy(vehicle.vehicleNo, row[1]);
        strcpy(vehicle.vehicleType, row[2]);

        entryTime = (time_t)atol(row[3]);

        if (!allocateSlot(slotNo, vehicle, entryTime))
        {
            printf("Could not restore vehicle %s.\n",
                   vehicle.vehicleNo);
        }
    }

    mysql_free_result(res);

    // Restore waiting vehicles
    if (mysql_query(conn,
        "SELECT vehicle_no, vehicle_type FROM waiting "
        "ORDER BY queue_position") != 0)
    {
        printf("\nError loading waiting queue: %s\n",
               mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("\nError reading waiting records.\n");
        return;
    }

    while ((row = mysql_fetch_row(res)) != NULL)
    {
        strcpy(vehicle.vehicleNo, row[0]);
        strcpy(vehicle.vehicleType, row[1]);

        if (!enqueue(vehicle))
        {
            printf("Could not restore waiting vehicle %s.\n",
                   vehicle.vehicleNo);
        }
    }

    mysql_free_result(res);

    printf("\nParking system initialized successfully!\n");
}

// Check duplicate vehicle in database also
static int checkDatabaseDuplicate(MYSQL *conn, const char vehicleNo[])
{
    char escapedNo[31];
    char query[256];

    MYSQL_RES *res;
    MYSQL_ROW row;

    mysql_real_escape_string(conn, escapedNo,
                             vehicleNo, strlen(vehicleNo));

    sprintf(query,
        "SELECT vehicle_no FROM parked WHERE vehicle_no='%s' "
        "UNION ALL "
        "SELECT vehicle_no FROM waiting WHERE vehicle_no='%s' LIMIT 1",
        escapedNo, escapedNo);

    if (mysql_query(conn, query) != 0)
    {
        printf("\nDatabase error: %s\n", mysql_error(conn));
        return -1;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
        return -1;

    row = mysql_fetch_row(res);

    mysql_free_result(res);

    return (row != NULL);
}

// Vehicle entry
void vehicleEntry(MYSQL *conn)
{
    struct Vehicle vehicle;

    char escapedNo[31];
    char query[512];

    int slotNo;
    time_t now;

    printf("\nEnter vehicle number: ");
    scanf("%14s", vehicle.vehicleNo);

    // Convert vehicle number to uppercase
    for (int i = 0; vehicle.vehicleNo[i] != '\0'; i++)
    {
        vehicle.vehicleNo[i] =
            toupper((unsigned char)vehicle.vehicleNo[i]);
    }

    if (checkDuplicateVehicle(vehicle.vehicleNo))
    {
        printf("\nVehicle already parked or waiting!\n");
        return;
    }

    if (checkDatabaseDuplicate(conn, vehicle.vehicleNo) != 0)
    {
        printf("\nVehicle already exists in database "
               "or database check failed!\n");
        return;
    }

    printf("Enter vehicle type (CAR/BIKE): ");
    scanf("%9s", vehicle.vehicleType);

    for (int i = 0; vehicle.vehicleType[i] != '\0'; i++)
    {
        vehicle.vehicleType[i] =
            toupper((unsigned char)vehicle.vehicleType[i]);
    }

    if (strcmp(vehicle.vehicleType, "CAR") != 0 &&
        strcmp(vehicle.vehicleType, "BIKE") != 0)
    {
        printf("\nInvalid vehicle type!\n");
        return;
    }

    now = time(NULL);

    mysql_real_escape_string(conn, escapedNo,
                             vehicle.vehicleNo,
                             strlen(vehicle.vehicleNo));

    slotNo = findAvailableSlot();

    // If parking slot is available
    if (slotNo != -1)
    {
        sprintf(query,
            "INSERT INTO parked "
            "(slot_no, vehicle_no, vehicle_type, entry_time) "
            "VALUES (%d, '%s', '%s', FROM_UNIXTIME(%ld))",
            slotNo, escapedNo, vehicle.vehicleType, (long)now);

        if (mysql_query(conn, query) != 0)
        {
            printf("\nDatabase insertion failed: %s\n",
                   mysql_error(conn));
            return;
        }

        if (!allocateSlot(slotNo, vehicle, now))
        {
            printf("\nMemory allocation failed. "
                   "Please check database consistency.\n");
            return;
        }

        printf("\nVehicle successfully parked in slot %d!\n",
               slotNo);
    }

    // If parking is full, add vehicle to waiting queue
    else
    {
        if (isFull())
        {
            printf("\nParking lot and waiting queue are full!\n");
            return;
        }

        if (mysql_query(conn,
            "START TRANSACTION") != 0)
        {
            printf("\nTransaction failed: %s\n",
                   mysql_error(conn));
            return;
        }

        sprintf(query,
            "INSERT INTO waiting "
            "(vehicle_no, vehicle_type, queue_position) "
            "SELECT '%s', '%s', "
            "COALESCE(MAX(queue_position), 0) + 1 FROM waiting",
            escapedNo, vehicle.vehicleType);

        if (mysql_query(conn, query) != 0)
        {
            mysql_query(conn, "ROLLBACK");

            printf("\nWaiting database insertion failed: %s\n",
                   mysql_error(conn));
            return;
        }

        if (mysql_query(conn, "COMMIT") != 0)
        {
            mysql_query(conn, "ROLLBACK");

            printf("\nTransaction commit failed.\n");
            return;
        }

        if (!enqueue(vehicle))
        {
            printf("\nQueue insertion failed. "
                   "Database record needs reconciliation.\n");
            return;
        }

        printf("\nParking full!\n");
        printf("Vehicle added to waiting queue.\n");
    }
}

// Vehicle exit
void vehicleExit(MYSQL *conn)
{
    struct Vehicle nextVehicle;

    char vehicleNo[15];
    char escapedNo[31];
    char escapedNextNo[31];
    char query[512];

    MYSQL_RES *res;
    MYSQL_ROW row;

    int slotNo;
    int fee;

    time_t entryTime;
    time_t exitTime = time(NULL);

    int hasWaitingVehicle = 0;

    printf("\nEnter vehicle number to exit: ");
    scanf("%14s", vehicleNo);

    for (int i = 0; vehicleNo[i] != '\0'; i++)
    {
        vehicleNo[i] = toupper((unsigned char)vehicleNo[i]);
    }

    slotNo = searchVehicle(vehicleNo);

    if (slotNo == -1)
    {
        printf("\nVehicle not found in parked slots!\n");
        return;
    }

    mysql_real_escape_string(conn, escapedNo,
                             vehicleNo, strlen(vehicleNo));

    // Fetch vehicle details
    sprintf(query,
        "SELECT vehicle_type, UNIX_TIMESTAMP(entry_time) "
        "FROM parked WHERE vehicle_no='%s'",
        escapedNo);

    if (mysql_query(conn, query) != 0)
    {
        printf("\nDatabase query failed: %s\n",
               mysql_error(conn));
        return;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
        return;

    row = mysql_fetch_row(res);

    if (row == NULL)
    {
        mysql_free_result(res);
        printf("\nVehicle record not found in database!\n");
        return;
    }

    char vehicleType[10];

    strcpy(vehicleType, row[0]);
    entryTime = (time_t)atol(row[1]);

    mysql_free_result(res);

    fee = calculateFee(vehicleType, entryTime, exitTime);

    // Check whether a vehicle is waiting
    hasWaitingVehicle = peekQueue(&nextVehicle);

    if (hasWaitingVehicle)
    {
        mysql_real_escape_string(conn, escapedNextNo,
                                 nextVehicle.vehicleNo,
                                 strlen(nextVehicle.vehicleNo));
    }

    // Begin database transaction
    if (mysql_query(conn, "START TRANSACTION") != 0)
    {
        printf("\nTransaction failed: %s\n",
               mysql_error(conn));
        return;
    }

    // Insert completed parking record into history
    sprintf(query,
        "INSERT INTO parking_log "
        "(vehicle_no, vehicle_type, slot_no, entry_time, exit_time, fee) "
        "VALUES ('%s', '%s', %d, FROM_UNIXTIME(%ld), "
        "FROM_UNIXTIME(%ld), %d)",
        escapedNo, vehicleType, slotNo,
        (long)entryTime, (long)exitTime, fee);

    if (mysql_query(conn, query) != 0)
    {
        mysql_query(conn, "ROLLBACK");

        printf("\nHistory insertion failed: %s\n",
               mysql_error(conn));
        return;
    }

    // Delete vehicle from parked table
    sprintf(query,
        "DELETE FROM parked WHERE vehicle_no='%s'",
        escapedNo);

    if (mysql_query(conn, query) != 0 ||
        mysql_affected_rows(conn) != 1)
    {
        mysql_query(conn, "ROLLBACK");

        printf("\nCould not remove parked vehicle.\n");
        return;
    }

    // Transfer first waiting vehicle to the freed slot
    if (hasWaitingVehicle)
    {
        sprintf(query,
            "DELETE FROM waiting WHERE vehicle_no='%s'",
            escapedNextNo);

        if (mysql_query(conn, query) != 0 ||
            mysql_affected_rows(conn) != 1)
        {
            mysql_query(conn, "ROLLBACK");

            printf("\nCould not remove waiting vehicle.\n");
            return;
        }

        sprintf(query,
            "INSERT INTO parked "
            "(slot_no, vehicle_no, vehicle_type, entry_time) "
            "VALUES (%d, '%s', '%s', FROM_UNIXTIME(%ld))",
            slotNo, escapedNextNo,
            nextVehicle.vehicleType, (long)exitTime);

        if (mysql_query(conn, query) != 0)
        {
            mysql_query(conn, "ROLLBACK");

            printf("\nCould not allocate waiting vehicle: %s\n",
                   mysql_error(conn));
            return;
        }
    }

    // Commit all database changes
    if (mysql_query(conn, "COMMIT") != 0)
    {
        mysql_query(conn, "ROLLBACK");

        printf("\nTransaction commit failed!\n");
        return;
    }

    // Update in-memory parking slot
    releaseSlot(slotNo);

    // Update in-memory waiting queue and parking slot
    if (hasWaitingVehicle)
    {
        dequeue(&nextVehicle);

        allocateSlot(slotNo, nextVehicle, exitTime);

        printf("\nWaiting vehicle %s moved to slot %d.\n",
               nextVehicle.vehicleNo, slotNo);
    }

    printf("\nVehicle exited successfully!\n");
    printf("Vehicle Number : %s\n", vehicleNo);
    printf("Slot Number    : %d\n", slotNo);
    printf("Parking Fee    : Rs. %d\n", fee);
}