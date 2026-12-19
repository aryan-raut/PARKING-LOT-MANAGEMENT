#include "structures.h"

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
        return 0;

    s->vehicles[++s->top] = vehicle;

    return 1;
}

int pop(struct Stack *s, struct Vehicle *vehicle)
{
    if (isStackEmpty(s))
        return 0;

    *vehicle = s->vehicles[s->top--];

    return 1;
}


int searchValetVehicle(struct Stack *s, const char vehicleNo[])
{
    int i;

    for (i = s->top; i >= 0; i--)
    {
        if (strcmp(s->vehicles[i].vehicleNo, vehicleNo) == 0)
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
        printf("\nVALET LANE IS EMPTY.\n");
        return;
    }

    printf("\nVALET LANE:\n");

    for (i = s->top; i >= 0; i--)
    {
        printf("%s (%s)\n",
               s->vehicles[i].vehicleNo,
               s->vehicles[i].vehicleType);
    }
}


int removeVehicle(struct Stack *mainStack, const char vehicleNo[])
{
    struct Stack tempStack;
    struct Vehicle vehicle;

    int found = 0;
    int movements = 0;

    initializeStack(&tempStack);

    while (!isStackEmpty(mainStack))
    {
        if (strcmp(mainStack->vehicles[mainStack->top].vehicleNo,
                   vehicleNo) == 0)
        {
            pop(mainStack, &vehicle);
            found = 1;
            break;
        }

        pop(mainStack, &vehicle);
        push(&tempStack, vehicle);

        movements++;
    }

    while (!isStackEmpty(&tempStack))
    {
        pop(&tempStack, &vehicle);
        push(mainStack, vehicle);
    }

    if (found)
    {
        printf("\nVEHICLE %s IS REMOVED.\n", vehicleNo);
    }
    else
    {
        printf("\nVEHICLE NOT FOUND.\n");
    }

    printf("VEHICLE TEMPORARILY MOVES: %d\n", movements);

    return found;
}


void valetMenu(void)
{
    struct Stack valetLane;
    struct Vehicle vehicle;

    int choice;
    int index;

    char searchNo[15];

    initializeStack(&valetLane);

    do
    {
        printf("\n========== VALET PARKING ==========\n");

        printf("\n1. Add Vehicle");
        printf("\n2. Remove Top Vehicle");
        printf("\n3. Search Vehicle");
        printf("\n4. Remove Specific Vehicle");
        printf("\n5. Display Valet Lane");
        printf("\n6. Back To Main Menu");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:

                if (isStackFull(&valetLane))
                {
                    printf("\nValet lane is full!\n");
                }
                else
                {
                    printf("\nEnter Vehicle Number: ");
                    scanf("%14s", vehicle.vehicleNo);

                    if (searchValetVehicle(&valetLane,
                                           vehicle.vehicleNo) != -1)
                    {
                        printf("\nVehicle already exists in valet lane!\n");
                    }
                    else
                    {
                        printf("Enter Vehicle Type: ");
                        scanf("%9s", vehicle.vehicleType);

                        if (push(&valetLane, vehicle))
                        {
                            printf("\nVehicle %s (%s) parked.\n",
                                   vehicle.vehicleNo,
                                   vehicle.vehicleType);
                        }
                    }
                }

                break;

            case 2:

                if (pop(&valetLane, &vehicle))
                {
                    printf("\nTop vehicle %s (%s) removed.\n",
                           vehicle.vehicleNo,
                           vehicle.vehicleType);
                }
                else
                {
                    printf("\nValet lane is empty.\n");
                }

                break;

            case 3:

                if (isStackEmpty(&valetLane))
                {
                    printf("\nValet lane is empty.\n");
                }
                else
                {
                    printf("\nEnter Vehicle Number to search: ");
                    scanf("%14s", searchNo);

                    index = searchValetVehicle(&valetLane, searchNo);

                    if (index != -1)
                    {
                        printf("\nVehicle %s (%s) found at position %d from top.\n",
                               valetLane.vehicles[index].vehicleNo,
                               valetLane.vehicles[index].vehicleType,
                               valetLane.top - index + 1);
                    }
                    else
                    {
                        printf("\nVehicle %s not found.\n", searchNo);
                    }
                }

                break;

            case 4:

                if (isStackEmpty(&valetLane))
                {
                    printf("\nValet lane is empty.\n");
                }
                else
                {
                    printf("\nEnter Vehicle Number to remove: ");
                    scanf("%14s", searchNo);

                    removeVehicle(&valetLane, searchNo);
                }

                break;

            case 5:

                displayStack(&valetLane);
                break;

            case 6:

                printf("\nReturning to main menu.\n");
                break;

            default:

                printf("\nInvalid choice! Please select 1-6.\n");
        }

    } while (choice != 6);
}