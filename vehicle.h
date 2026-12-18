#ifndef VEHICLE_H
#define VEHICLE_H

#include <mysql.h>
#include "structures.h"

void initializeParkingSystem(MYSQL *conn);
void vehicleEntry(MYSQL *conn);
void vehicleExit(MYSQL *conn);
int checkDuplicateVehicle(const char vehicleNo[]);
int calculateFee(const char vehicleType[], time_t entryTime, time_t exitTime);

#endif