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