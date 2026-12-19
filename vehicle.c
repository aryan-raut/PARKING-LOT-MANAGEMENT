#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "vehicle.h"
#include "parking.h"
#include "queue.h"

int checkDuplicateVehicle(const char vehicleNo[])
{
    if (searchVehicle(vehicleNo) == 1 || searchQueue(vehicleNo) == 1)
    {
        return 1;
    }
    return 0;
}

int calculateFee(char vehicleType[], time_t entryTime, time_t exitTime)
{
    int seconds = exitTime - entryTime;
    int hours = seconds / 3600;

    if (seconds % 3600 > 0) {
        hours = hours + 1;
    }

    if (hours <= 0) {
        hours = 1;
    }

    if (strcmp(vehicleType, "CAR") == 0) {
        return hours * 40;
    } else if (strcmp(vehicleType, "BIKE") == 0) {
        return hours * 20;
    } else {
        return 0;
    }
}