#include <stdio.h>
#include "../include/parking.h"

void addNewParkingRecord(void)
{
    ParkingRecord record = {0};
    int typeChoice;

    printf("\n--- Add Parking Record ---\n");

    printf("Enter ticket ID: ");
    if (scanf("%d", &record.ticketID) != 1 || record.ticketID <= 0)
    {
        printf("Invalid ticket ID.\n");

        int character;
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
        return;
    }

    if (isTicketIDUsed(record.ticketID))
    {
        printf("This ticket ID is already in use.\n");
        return;
    }

    printf("Enter plate number: ");
    scanf("%19s", record.plateNumber);

    printf("Enter vehicle make: ");
    scanf("%29s", record.vehicle.make);

    printf("Enter vehicle model: ");
    scanf("%29s", record.vehicle.model);

    printf("Enter vehicle color: ");
    scanf("%29s", record.vehicle.color);

    printf("\nVehicle type:\n");
    printf("1. Car\n");
    printf("2. Motorcycle\n");
    printf("3. SUV\n");
    printf("4. Van\n");
    printf("Choose vehicle type: ");

    if (scanf("%d", &typeChoice) != 1 ||
        typeChoice < 1 || typeChoice > 4)
    {
        printf("Invalid vehicle type.\n");

        int character;
        while ((character = getchar()) != '\n' && character != EOF)
        {
        }
        return;
    }

    record.vehicle.type = (VehicleType)(typeChoice - 1);

    printf("Enter entry day: ");
    if (scanf("%d", &record.entryTime.day) != 1 ||
        record.entryTime.day < 1 || record.entryTime.day > 31)
    {
        printf("Invalid day.\n");
        return;
    }

    printf("Enter entry month: ");
    if (scanf("%d", &record.entryTime.month) != 1 ||
        record.entryTime.month < 1 || record.entryTime.month > 12)
    {
        printf("Invalid month.\n");
        return;
    }

    printf("Enter entry year: ");
    if (scanf("%d", &record.entryTime.year) != 1 ||
        record.entryTime.year < 1)
    {
        printf("Invalid year.\n");
        return;
    }

    printf("Enter entry hour (0-23): ");
    if (scanf("%d", &record.entryTime.hour) != 1 ||
        record.entryTime.hour < 0 || record.entryTime.hour > 23)
    {
        printf("Invalid hour.\n");
        return;
    }

    printf("Enter entry minute (0-59): ");
    if (scanf("%d", &record.entryTime.minute) != 1 ||
        record.entryTime.minute < 0 || record.entryTime.minute > 59)
    {
        printf("Invalid minute.\n");
        return;
    }

    printf("Enter floor number: ");
    if (scanf("%d", &record.floor) != 1 || record.floor < 0)
    {
        printf("Invalid floor number.\n");
        return;
    }

    printf("Enter parking spot number: ");
    scanf("%9s", record.spotNumber);

    printf("Enter hourly rate: ");
    if (scanf("%lf", &record.hourlyRate) != 1 ||
        record.hourlyRate < 0)
    {
        printf("Invalid hourly rate.\n");
        return;
    }

    record.totalFee = 0;
    record.status = PARKED;

    addParkingRecord(record);

    printf("\nParking record added successfully!\n");
}

int main(void)
{
    int choice;

    initializeParking();

    do
    {
        printf("\n--- Shopping Mall Parking System ---\n");
        printf("1. Add parking record\n");
        printf("2. Display all parking records\n");
        printf("3. Search parking records\n");
        printf("4. Filter parking records\n");
        printf("5. Edit a parking record\n");
        printf("6. Delete a parking record\n");
        printf("7. Sort parking records\n");
        printf("8. Show total number of records\n");
        printf("0. Exit\n");
        printf("------------------------------------\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
            }

            continue;
        }

        switch (choice)
        {
            case 1:
                addNewParkingRecord();
                break;

            case 2:
                printf("Display all parking records selected.\n");
                break;

            case 3:
                printf("Search parking records selected.\n");
                break;

            case 4:
                printf("Filter parking records selected.\n");
                break;

            case 5:
                printf("Edit parking record selected.\n");
                break;

            case 6:
                printf("Delete parking record selected.\n");
                break;

            case 7:
                printf("Sort parking records selected.\n");
                break;

            case 8:
                printf("Total parking records: %d\n", getParkingCount());
                break;

            case 0:
                printf("Exiting the parking system.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);

    freeParkingMemory();

    return 0;
}