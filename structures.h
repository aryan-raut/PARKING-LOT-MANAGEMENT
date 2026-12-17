#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <mysql.h>

// Project Constants
#define TOTAL_SLOTS 20
#define QUEUE_SIZE 10
#define VALET_SIZE 5
#define MAX_HISTORY 1000


// ========================================
// COMMON STRUCTURES
// ========================================

// Vehicle Structure
struct Vehicle
{
    char vehicleNo[15];
    char vehicleType[10];
};


// Parking Slot Structure - M2
struct Slot
{
    int slotNo;
    int occupied;
    struct Vehicle vehicle;
    time_t entryTime;
};


// Circular Queue Structure - M3
struct CircularQueue
{
    struct Vehicle vehicles[QUEUE_SIZE];
    int front;
    int rear;
};


// Parking History Structure - M5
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


// Valet Stack Structure - M6
struct Stack
{
    struct Vehicle vehicles[VALET_SIZE];
    int top;
};


// ========================================
// M2 - PARKING SLOT MANAGEMENT
// ========================================

void initializeSlots(void);
void displaySlots(void);
int findAvailableSlot(void);
int allocateSlot(int slotNo, struct Vehicle vehicle, time_t entryTime);
int searchVehicle(const char vehicleNo[]);
int releaseSlot(int slotNo);
int countAvailableSlots(void);
int countOccupiedSlots(void);


// ========================================
// M3 - WAITING QUEUE
// ========================================

void initializeQueue(void);
int isEmpty(void);
int isFull(void);
int enqueue(struct Vehicle vehicle);
int dequeue(struct Vehicle *vehicle);
void displayQueue(void);
int searchQueue(const char vehicleNo[]);
int peekQueue(struct Vehicle *vehicle);


// ========================================
// M4 - VEHICLE ENTRY AND EXIT
// ========================================

void initializeParkingSystem(MYSQL *conn);
void vehicleEntry(MYSQL *conn);
void vehicleExit(MYSQL *conn);
int checkDuplicateVehicle(const char vehicleNo[]);
int calculateFee(const char vehicleType[], time_t entryTime, time_t exitTime);


// ========================================
// M5 - PARKING HISTORY AND REPORTS
// ========================================

void reportsMenu(MYSQL *conn);
void loadParkingHistory(MYSQL *conn);
void displayParkingHistory(void);
void searchVehicleHistory(void);
void dailyReport(void);
void revenueReport(void);
void vehicleTypeReport(void);
void quickSort(int low, int high);
int partition(int low, int high);


// ========================================
// M6 - VALET PARKING
// ========================================

void initializeStack(struct Stack *s);
int isStackEmpty(struct Stack *s);
int isStackFull(struct Stack *s);
int push(struct Stack *s, struct Vehicle vehicle);
int pop(struct Stack *s, struct Vehicle *vehicle);
void displayStack(struct Stack *s);
int removeVehicle(struct Stack *s, const char vehicleNo[]);
void valetMenu(void);

#endif