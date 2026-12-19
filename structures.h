#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <mysql/mysql.h>


// ================= CONSTANTS =================

#define TOTAL_SLOTS 20
#define QUEUE_SIZE 10
#define VALET_SIZE 5
#define MAX_HISTORY 1000


// ================= VEHICLE STRUCTURE =================

struct Vehicle
{
    char vehicleNo[15];
    char vehicleType[10];
};


// ================= M2: PARKING STRUCTURES =================

struct Slot
{
    int slotNo;
    int occupied;
    struct Vehicle vehicle;
    time_t entryTime;
};


// ================= M3: QUEUE STRUCTURE =================

struct CircularQueue
{
    struct Vehicle vehicles[QUEUE_SIZE];
    int front;
    int rear;
};


// ================= M5: PARKING HISTORY STRUCTURE =================

struct ParkingLog
{
    int log_id;
    char vehicleNo[15];
    char vehicleType[10];
    int slotNo;
    char entryTime[25];
    char exitTime[25];
    int fee;
};


// ================= M6: VALET STACK STRUCTURE =================

struct Stack
{
    struct Vehicle vehicles[VALET_SIZE];
    int top;
};


// ================= M2: PARKING FUNCTION DECLARATIONS =================

void initializeSlots(void);
void displaySlots(void);
int findAvailableSlot(void);
int allocateSlot(int slotNo, struct Vehicle vehicle, time_t entryTime);
int searchVehicle(const char vehicleNo[]);
int releaseSlot(int slotNo);
int countAvailableSlots(void);
int countOccupiedSlots(void);


// ================= M3: QUEUE FUNCTION DECLARATIONS =================

void initializeQueue(void);
int isEmpty(void);
int isFull(void);
int enqueue(struct Vehicle vehicle);
int dequeue(struct Vehicle *vehicle);
void displayQueue(void);
int searchQueue(const char vehicleNo[]);
int peekQueue(struct Vehicle *vehicle);


// ================= M4: VEHICLE MANAGEMENT FUNCTION DECLARATIONS =================

void initializeParkingSystem(MYSQL *conn);
void vehicleEntry(MYSQL *conn);
void vehicleExit(MYSQL *conn);
int checkDuplicateVehicle(const char vehicleNo[]);
int calculateFee(const char vehicleType[], time_t entryTime, time_t exitTime);


// ================= M5: REPORT FUNCTION DECLARATIONS =================

void reportsMenu(MYSQL *conn);
void loadParkingHistory(MYSQL *conn);
void displayParkingHistory(void);
void searchVehicleHistory(void);
void dailyReport(void);
void revenueReport(void);
void vehicleTypeReport(void);
void quickSort(int low, int high);
int partition(int low, int high);


// ================= M6: VALET FUNCTION DECLARATIONS =================

void initializeStack(struct Stack *s);
int isStackEmpty(struct Stack *s);
int isStackFull(struct Stack *s);
int push(struct Stack *s, struct Vehicle vehicle);
int pop(struct Stack *s, struct Vehicle *vehicle);
int searchValetVehicle(struct Stack *s, const char vehicleNo[]);
void displayStack(struct Stack *s);
int removeVehicle(struct Stack *s, const char vehicleNo[]);
void valetMenu(void);

#endif