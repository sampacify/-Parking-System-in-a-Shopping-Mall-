
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

static void displayOneRecord(int i)
{
    printf("\n--- Parking Record ---\n");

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
        displayOneRecord(i);
    }
}

void searchParkingRecords(void)
{
    int choice;
    int number;
    double amount;
    char text[MAX_TEXT_LENGTH];
    int found = 0;

    if (recordCount == 0)
    {
        printf("\nNo parking records available to search.\n");
        return;
    }

    printf("\n--- Search Parking Records ---\n");
    printf("1. Ticket ID\n");
    printf("2. Plate Number\n");
    printf("3. Vehicle Make\n");
    printf("4. Vehicle Model\n");
    printf("5. Vehicle Color\n");
    printf("6. Vehicle Type\n");
    printf("7. Entry Day\n");
    printf("8. Entry Month\n");
    printf("9. Entry Year\n");
    printf("10. Floor\n");
    printf("11. Parking Spot\n");
    printf("12. Hourly Rate\n");
    printf("13. Status\n");
    printf("Choose a property to search: ");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 13)
    {
        printf("Invalid search choice.\n");

        int character;
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }

        return;
    }

    if (choice == 2 || choice == 3 || choice == 4 ||
        choice == 5 || choice == 11)
    {
        printf("Enter the value to search for: ");

        if (scanf("%29s", text) != 1)
        {
            printf("Invalid text input.\n");
            return;
        }
    }
    else if (choice == 12)
    {
        printf("Enter the hourly rate: ");

        if (scanf("%lf", &amount) != 1 || amount < 0)
        {
            printf("Invalid hourly rate.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
            }

            return;
        }
    }
    else
    {
        if (choice == 6)
        {
            printf("Vehicle type (1. Car, 2. Motorcycle, 3. SUV, 4. Van): ");
        }
        else if (choice == 13)
        {
            printf("Status (1. Parked, 2. Exited): ");
        }
        else
        {
            printf("Enter the value to search for: ");
        }

        if (scanf("%d", &number) != 1)
        {
            printf("Invalid input.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
            }

            return;
        }

        if (choice == 6 && (number < 1 || number > 4))
        {
            printf("Invalid vehicle type.\n");
            return;
        }

        if (choice == 13 && (number < 1 || number > 2))
        {
            printf("Invalid parking status.\n");
            return;
        }
    }

    for (int i = 0; i < recordCount; i++)
    {
        int match = 0;

        switch (choice)
        {
            case 1:
                match = (records[i].ticketID == number);
                break;

            case 2:
                match = (strcmp(records[i].plateNumber, text) == 0);
                break;

            case 3:
                match = (strcmp(records[i].vehicle.make, text) == 0);
                break;

            case 4:
                match = (strcmp(records[i].vehicle.model, text) == 0);
                break;

            case 5:
                match = (strcmp(records[i].vehicle.color, text) == 0);
                break;

            case 6:
                match = (records[i].vehicle.type == (VehicleType)(number - 1));
                break;

            case 7:
                match = (records[i].entryTime.day == number);
                break;

            case 8:
                match = (records[i].entryTime.month == number);
                break;

            case 9:
                match = (records[i].entryTime.year == number);
                break;

            case 10:
                match = (records[i].floor == number);
                break;

            case 11:
                match = (strcmp(records[i].spotNumber, text) == 0);
                break;

            case 12:
                match = ((int)(records[i].hourlyRate * 100 + 0.5) ==
                         (int)(amount * 100 + 0.5));
                break;

            case 13:
                match = (records[i].status == (ParkingStatus)(number - 1));
                break;
        }

        if (match)
        {
            found = 1;
            displayOneRecord(i);
        }
    }

    if (!found)
    {
        printf("\nNo matching parking records found.\n");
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
