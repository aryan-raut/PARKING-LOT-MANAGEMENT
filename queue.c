#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "queue.h"

static struct CircularQueue waitingQueue = {
    .front = -1,
    .rear = -1
};

void initializeQueue(void)
{
    waitingQueue.front = -1;
    waitingQueue.rear = -1;
}

int isEmpty(void)
{
    return waitingQueue.front == -1;
}

int isFull(void)
{
    return (waitingQueue.rear + 1) % QUEUE_SIZE == waitingQueue.front;
}

static int sameVehicleNo(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toupper((unsigned char)a[i]) != toupper((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

int searchQueue(const char vehicleNo[])
{
    if (vehicleNo == NULL || vehicleNo[0] == '\0' || isEmpty())
        return -1;

    int i = waitingQueue.front;
    int position = 1;

    while (1) {
        if (sameVehicleNo(waitingQueue.vehicles[i].vehicleNo, vehicleNo))
            return position;

        if (i == waitingQueue.rear)
            break;

        i = (i + 1) % QUEUE_SIZE;
        position++;
    }
    return -1;
}

int enqueue(struct Vehicle vehicle)
{
    if (isFull())
        return 0;

    if (memchr(vehicle.vehicleNo, '\0', sizeof vehicle.vehicleNo) == NULL ||
        memchr(vehicle.vehicleType, '\0', sizeof vehicle.vehicleType) == NULL)
        return 0;

    if (vehicle.vehicleNo[0] == '\0' ||
        vehicle.vehicleNo[strspn(vehicle.vehicleNo, " \t\r\n\v\f")] == '\0')
        return 0;

    if (strcmp(vehicle.vehicleType, "CAR") != 0 &&
        strcmp(vehicle.vehicleType, "BIKE") != 0)
        return 0;

    if (searchQueue(vehicle.vehicleNo) != -1)
        return 0;

    if (isEmpty())
        waitingQueue.front = 0;

    waitingQueue.rear = (waitingQueue.rear + 1) % QUEUE_SIZE;
    waitingQueue.vehicles[waitingQueue.rear] = vehicle;
    return 1;
}

int dequeue(struct Vehicle *vehicle)
{
    if (vehicle == NULL || isEmpty())
        return 0;

    *vehicle = waitingQueue.vehicles[waitingQueue.front];

    if (waitingQueue.front == waitingQueue.rear) {
        waitingQueue.front = -1;
        waitingQueue.rear = -1;
    } else {
        waitingQueue.front = (waitingQueue.front + 1) % QUEUE_SIZE;
    }
    return 1;
}

void displayQueue(void)
{
    if (isEmpty()) {
        printf("Waiting queue is empty.\n");
        return;
    }

    int i = waitingQueue.front;
    int position = 1;

    printf("\n----- WAITING QUEUE -----\n");
    printf("%-10s %-15s %s\n", "Position", "Vehicle No", "Type");

    while (1) {
        printf("%-10d %-15s %s\n", position,
               waitingQueue.vehicles[i].vehicleNo,
               waitingQueue.vehicles[i].vehicleType);

        if (i == waitingQueue.rear)
            break;

        i = (i + 1) % QUEUE_SIZE;
        position++;
    }
}

int peekQueue(struct Vehicle *vehicle)
{
    if (vehicle == NULL || isEmpty())
        return 0;

    *vehicle = waitingQueue.vehicles[waitingQueue.front];
    return 1;
}
