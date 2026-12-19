#include "structures.h"
#include <ctype.h>

// Circular waiting queue
static struct CircularQueue waitingQueue = {
    .front = -1,
    .rear = -1
};

// 1. Initialize waiting queue
void initializeQueue(void)
{
    waitingQueue.front = -1;
    waitingQueue.rear = -1;
}

// 2. Check whether queue is empty
int isEmpty(void)
{
    return waitingQueue.front == -1;
}

// 3. Check whether queue is full
int isFull(void)
{
    return (waitingQueue.rear + 1) % QUEUE_SIZE ==
           waitingQueue.front;
}

// 4. Compare vehicle numbers without case sensitivity
static int sameVehicleNo(const char a[], const char b[])
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (toupper((unsigned char)a[i]) !=
            toupper((unsigned char)b[i]))
        {
            return 0;
        }

        i++;
    }

    return a[i] == b[i];
}

// 5. Search for a vehicle in the waiting queue
// Returns position if found, otherwise -1
int searchQueue(const char vehicleNo[])
{
    int i;
    int position = 1;

    if (vehicleNo == NULL ||
        vehicleNo[0] == '\0' ||
        isEmpty())
    {
        return -1;
    }

    i = waitingQueue.front;

    while (1)
    {
        if (sameVehicleNo(
                waitingQueue.vehicles[i].vehicleNo,
                vehicleNo))
        {
            return position;
        }

        if (i == waitingQueue.rear)
        {
            break;
        }

        i = (i + 1) % QUEUE_SIZE;
        position++;
    }

    return -1;
}

// 6. Insert a vehicle into the waiting queue
int enqueue(struct Vehicle vehicle)
{
    if (isFull())
    {
        printf("\nWaiting queue is full!\n");
        return 0;
    }

    if (vehicle.vehicleNo[0] == '\0' ||
        vehicle.vehicleType[0] == '\0')
    {
        printf("\nInvalid vehicle details!\n");
        return 0;
    }

    if (strcmp(vehicle.vehicleType, "CAR") != 0 &&
        strcmp(vehicle.vehicleType, "BIKE") != 0)
    {
        printf("\nInvalid vehicle type!\n");
        return 0;
    }

    if (searchQueue(vehicle.vehicleNo) != -1)
    {
        printf("\nVehicle already exists in waiting queue!\n");
        return 0;
    }

    if (isEmpty())
    {
        waitingQueue.front = 0;
    }

    waitingQueue.rear =
        (waitingQueue.rear + 1) % QUEUE_SIZE;

    waitingQueue.vehicles[waitingQueue.rear] = vehicle;

    return 1;
}

// 7. Remove the first vehicle from the waiting queue
int dequeue(struct Vehicle *vehicle)
{
    if (vehicle == NULL || isEmpty())
    {
        printf("\nWaiting queue is empty!\n");
        return 0;
    }

    *vehicle = waitingQueue.vehicles[waitingQueue.front];

    if (waitingQueue.front == waitingQueue.rear)
    {
        waitingQueue.front = -1;
        waitingQueue.rear = -1;
    }
    else
    {
        waitingQueue.front =
            (waitingQueue.front + 1) % QUEUE_SIZE;
    }

    return 1;
}

// 8. Display all waiting vehicles
void displayQueue(void)
{
    int i;
    int position = 1;

    if (isEmpty())
    {
        printf("\nWaiting queue is empty.\n");
        return;
    }

    printf("\n========== WAITING QUEUE ==========\n\n");

    printf("%-10s %-15s %-10s\n",
           "Position", "Vehicle No", "Type");

    i = waitingQueue.front;

    while (1)
    {
        printf("%-10d %-15s %-10s\n",
               position,
               waitingQueue.vehicles[i].vehicleNo,
               waitingQueue.vehicles[i].vehicleType);

        if (i == waitingQueue.rear)
        {
            break;
        }

        i = (i + 1) % QUEUE_SIZE;
        position++;
    }

    printf("\n===================================\n");
}

// 9. View the first vehicle without removing it
int peekQueue(struct Vehicle *vehicle)
{
    if (vehicle == NULL || isEmpty())
    {
        return 0;
    }

    *vehicle = waitingQueue.vehicles[waitingQueue.front];

    return 1;
}
