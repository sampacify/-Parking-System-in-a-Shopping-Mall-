
#include <stdio.h>
#include <stdlib.h>
#include "../include/parking.h"

static ParkingRecord *records = NULL;
static int recordCount = 0;
static int capacity = 0;

void initializeParking(void)
{
    capacity = 2;

    records = malloc(capacity * sizeof(ParkingRecord));

    if (records == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    recordCount = 0;
}

void addParkingRecord(ParkingRecord record)
{
    if (recordCount == capacity)
    {
        int newCapacity = capacity * 2;

        ParkingRecord *temp = realloc(records, newCapacity * sizeof(ParkingRecord));

        if (temp == NULL)
        {
            printf("Memory reallocation failed!\n");
            return;
        }

        records = temp;
        capacity = newCapacity;
    }

    records[recordCount] = record;
    recordCount++;
}

int isTicketIDUsed(int ticketID)
{
    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].ticketID == ticketID)
        {
            return 1;
        }
    }

    return 0;
}

void displayParkingRecords(void)
{
    if (recordCount == 0)
    {
        printf("\nNo parking records found.\n");
        return;
    }

    printf("\n========== PARKING RECORDS ==========\n");

    for (int i = 0; i < recordCount; i++)
    {
        printf("\n--- Record %d ---\n", i + 1);

        printf("Ticket ID: %d\n", records[i].ticketID);
        printf("Plate Number: %s\n", records[i].plateNumber);

        printf("Vehicle Make: %s\n", records[i].vehicle.make);
        printf("Vehicle Model: %s\n", records[i].vehicle.model);
        printf("Vehicle Color: %s\n", records[i].vehicle.color);

        printf("Vehicle Type: ");

        switch (records[i].vehicle.type)
        {
            case CAR:
                printf("Car\n");
                break;

            case MOTORCYCLE:
                printf("Motorcycle\n");
                break;

            case SUV:
                printf("SUV\n");
                break;

            case VAN:
                printf("Van\n");
                break;

            default:
                printf("Unknown\n");
        }

        printf("Entry Time: %02d/%02d/%04d %02d:%02d\n",
               records[i].entryTime.day,
               records[i].entryTime.month,
               records[i].entryTime.year,
               records[i].entryTime.hour,
               records[i].entryTime.minute);

        printf("Floor: %d\n", records[i].floor);
        printf("Parking Spot: %s\n", records[i].spotNumber);
        printf("Hourly Rate: %.2f\n", records[i].hourlyRate);
        printf("Total Fee: %.2f\n", records[i].totalFee);

        printf("Status: ");

        if (records[i].status == PARKED)
        {
            printf("Parked\n");
        }
        else if (records[i].status == EXITED)
        {
            printf("Exited\n");
        }
        else
        {
            printf("Unknown\n");
        }

        if (records[i].exitTime.year != 0)
        {
            printf("Exit Time: %02d/%02d/%04d %02d:%02d\n",
                   records[i].exitTime.day,
                   records[i].exitTime.month,
                   records[i].exitTime.year,
                   records[i].exitTime.hour,
                   records[i].exitTime.minute);
        }
        else
        {
            printf("Exit Time: Not recorded\n");
        }

        printf("-------------------------------------\n");
    }
}

void freeParkingMemory(void)
{
    free(records);

    records = NULL;
    recordCount = 0;
    capacity = 0;
}

int getParkingCount(void)
{
    return recordCount;
}
