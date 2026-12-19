#include "structures.h"

// Stores all 20 parking slots
struct Slot slots[TOTAL_SLOTS];

// 1. Initialize all parking slots
void initializeSlots(void)
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        slots[i].slotNo = i + 1;
        slots[i].occupied = 0;

        slots[i].vehicle.vehicleNo[0] = '\0';
        slots[i].vehicle.vehicleType[0] = '\0';

        slots[i].entryTime = 0;
    }

    printf("\nParking slots initialized successfully!\n");
}

// 2. Display all parking slots
void displaySlots(void)
{
    int i;

    printf("\n========== PARKING SLOT STATUS ==========\n\n");

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        printf("Slot %2d : ", slots[i].slotNo);

        if (slots[i].occupied == 1)
        {
            printf("%s (%s) - OCCUPIED\n",
                   slots[i].vehicle.vehicleNo,
                   slots[i].vehicle.vehicleType);
        }
        else
        {
            printf("EMPTY\n");
        }
    }

    printf("\nAvailable Slots : %d\n", countAvailableSlots());
    printf("Occupied Slots  : %d\n", countOccupiedSlots());

    printf("\n=========================================\n");
}

// 3. Find the first available parking slot
int findAvailableSlot(void)
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 0)
        {
            return slots[i].slotNo;
        }
    }

    return -1;
}

// 4. Allocate a vehicle to a particular slot
int allocateSlot(int slotNo, struct Vehicle vehicle, time_t entryTime)
{
    int index;

    if (slotNo < 1 || slotNo > TOTAL_SLOTS)
    {
        printf("\nInvalid slot number!\n");
        return 0;
    }

    if (vehicle.vehicleNo[0] == '\0' ||
        vehicle.vehicleType[0] == '\0')
    {
        printf("\nInvalid vehicle details!\n");
        return 0;
    }

    index = slotNo - 1;

    if (slots[index].occupied == 1)
    {
        printf("\nSlot %d is already occupied!\n", slotNo);
        return 0;
    }

    slots[index].vehicle = vehicle;
    slots[index].occupied = 1;
    slots[index].entryTime = entryTime;

    printf("\nVehicle parked successfully!\n");
    printf("Vehicle Number : %s\n", vehicle.vehicleNo);
    printf("Vehicle Type   : %s\n", vehicle.vehicleType);
    printf("Allocated Slot : %d\n", slotNo);

    return 1;
}

// 5. Search for a vehicle using its number
int searchVehicle(const char vehicleNo[])
{
    int i;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1 &&
            strcmp(slots[i].vehicle.vehicleNo, vehicleNo) == 0)
        {
            return slots[i].slotNo;
        }
    }

    return -1;
}

// 6. Release a parking slot
int releaseSlot(int slotNo)
{
    int index;

    if (slotNo < 1 || slotNo > TOTAL_SLOTS)
    {
        printf("\nInvalid slot number!\n");
        return 0;
    }

    index = slotNo - 1;

    if (slots[index].occupied == 0)
    {
        printf("\nSlot %d is already empty!\n", slotNo);
        return 0;
    }

    slots[index].occupied = 0;

    slots[index].vehicle.vehicleNo[0] = '\0';
    slots[index].vehicle.vehicleType[0] = '\0';

    slots[index].entryTime = 0;

    printf("\nSlot %d released successfully!\n", slotNo);

    return 1;
}

// 7. Count available parking slots
int countAvailableSlots(void)
{
    int i;
    int count = 0;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 0)
        {
            count++;
        }
    }

    return count;
}

// 8. Count occupied parking slots
int countOccupiedSlots(void)
{
    int i;
    int count = 0;

    for (i = 0; i < TOTAL_SLOTS; i++)
    {
        if (slots[i].occupied == 1)
        {
            count++;
        }
    }

    return count;
}