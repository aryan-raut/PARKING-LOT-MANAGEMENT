#include "structures.h"
#include <ctype.h>
#include <stdlib.h>

static struct Stack valetStack;
static int stackInitialized = 0;

static void clearValetInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

static int readValetChoice(void)
{
    int choice;

    while (1)
    {
        if (scanf("%d", &choice) == 1)
        {
            clearValetInput();
            return choice;
        }

        printf("Invalid input! Enter a number: ");
        clearValetInput();
    }
}

static int compareVehicleNo(const char a[], const char b[])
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

    return a[i] == '\0' && b[i] == '\0';
}

void initializeStack(struct Stack *s)
{
    s->top = -1;
}

int isStackEmpty(struct Stack *s)
{
    return s->top == -1;
}

int isStackFull(struct Stack *s)
{
    return s->top == VALET_SIZE - 1;
}

int push(struct Stack *s, struct Vehicle vehicle)
{
    if (isStackFull(s))
    {
        printf("\nValet parking is full!\n");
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
        printf("\nVehicle type must be CAR or BIKE!\n");
        return 0;
    }

    if (searchValetVehicle(s, vehicle.vehicleNo) != -1)
    {
        printf("\nVehicle is already in valet parking!\n");
        return 0;
    }

    s->top++;
    s->vehicles[s->top] = vehicle;

    printf("\nVehicle parked successfully in valet parking!\n");
    return 1;
}

int pop(struct Stack *s, struct Vehicle *vehicle)
{
    if (isStackEmpty(s))
    {
        printf("\nValet parking is empty!\n");
        return 0;
    }

    *vehicle = s->vehicles[s->top];
    s->top--;

    return 1;
}

int searchValetVehicle(struct Stack *s, const char vehicleNo[])
{
    int i;

    for (i = s->top; i >= 0; i--)
    {
        if (compareVehicleNo(s->vehicles[i].vehicleNo, vehicleNo))
        {
            return i;
        }
    }

    return -1;
}

void displayStack(struct Stack *s)
{
    int i;

    if (isStackEmpty(s))
    {
        printf("\nNo vehicles are currently in valet parking.\n");
        return;
    }

    printf("\n========== VALET PARKING ==========\n");
    printf("Position\tVehicle No.\tType\n");

    for (i = s->top; i >= 0; i--)
    {
        printf("%d\t\t%s\t\t%s\n",
               i + 1,
               s->vehicles[i].vehicleNo,
               s->vehicles[i].vehicleType);
    }

    printf("\nTotal vehicles: %d\n", s->top + 1);
    printf("===================================\n");
}

int removeVehicle(struct Stack *s, const char vehicleNo[])
{
    struct Stack temp;
    struct Vehicle vehicle;
    int found = 0;

    initializeStack(&temp);

    if (isStackEmpty(s))
    {
        printf("\nValet parking is empty!\n");
        return 0;
    }

    while (!isStackEmpty(s))
    {
        pop(s, &vehicle);

        if (compareVehicleNo(vehicle.vehicleNo, vehicleNo))
        {
            found = 1;
            break;
        }

        push(&temp, vehicle);
    }

    while (!isStackEmpty(&temp))
    {
        pop(&temp, &vehicle);
        push(s, vehicle);
    }

    if (found)
    {
        printf("\nVehicle %s removed from valet parking successfully!\n",
               vehicleNo);
        return 1;
    }

    printf("\nVehicle not found in valet parking!\n");
    return 0;
}

void valetMenu(void)
{
    int choice;
    struct Vehicle vehicle;
    char vehicleNo[15];

    if (!stackInitialized)
    {
        initializeStack(&valetStack);
        stackInitialized = 1;
    }

    do
    {
        printf("\n========== VALET PARKING MENU ==========\n");
        printf("1. Park Vehicle\n");
        printf("2. Remove Top Vehicle\n");
        printf("3. Search Vehicle\n");
        printf("4. Remove Specific Vehicle\n");
        printf("5. Display Valet Parking\n");
        printf("6. Back to Main Menu\n");
        printf("========================================\n");

        printf("Enter your choice: ");
        choice = readValetChoice();

        switch (choice)
        {
            case 1:
                if (isStackFull(&valetStack))
                {
                    printf("\nValet parking is full!\n");
                    break;
                }

                printf("Enter vehicle number: ");
                scanf("%14s", vehicle.vehicleNo);
                clearValetInput();

                printf("Enter vehicle type (CAR/BIKE): ");
                scanf("%9s", vehicle.vehicleType);
                clearValetInput();

                for (int i = 0; vehicle.vehicleType[i] != '\0'; i++)
                {
                    vehicle.vehicleType[i] =
                        (char)toupper((unsigned char)vehicle.vehicleType[i]);
                }

                push(&valetStack, vehicle);
                break;

            case 2:
                if (pop(&valetStack, &vehicle))
                {
                    printf("\nVehicle removed successfully!\n");
                    printf("Vehicle No.: %s\n", vehicle.vehicleNo);
                    printf("Vehicle Type: %s\n", vehicle.vehicleType);
                }
                break;

            case 3:
                printf("Enter vehicle number to search: ");
                scanf("%14s", vehicleNo);
                clearValetInput();

                if (searchValetVehicle(&valetStack, vehicleNo) != -1)
                {
                    printf("\nVehicle found in valet parking!\n");
                }
                else
                {
                    printf("\nVehicle not found!\n");
                }
                break;

            case 4:
                printf("Enter vehicle number to remove: ");
                scanf("%14s", vehicleNo);
                clearValetInput();

                removeVehicle(&valetStack, vehicleNo);
                break;

            case 5:
                displayStack(&valetStack);
                break;

            case 6:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1-6.\n");
        }

    } while (choice != 6);
}