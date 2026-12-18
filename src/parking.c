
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

void filterParkingRecords(void)
{
    int choice;
    int useFilter[22] = {0};
    double numberValue[22] = {0};
    char textValue[22][MAX_TEXT_LENGTH] = {{0}};
    int found = 0;

    if (recordCount == 0)
    {
        printf("\nNo parking records available to filter.\n");
        return;
    }

    do
    {
        printf("\n--- Filter Parking Records ---\n");
        printf("1. Ticket ID\n");
        printf("2. Plate Number\n");
        printf("3. Vehicle Make\n");
        printf("4. Vehicle Model\n");
        printf("5. Vehicle Color\n");
        printf("6. Vehicle Type\n");
        printf("7. Entry Day\n");
        printf("8. Entry Month\n");
        printf("9. Entry Year\n");
        printf("10. Entry Hour\n");
        printf("11. Entry Minute\n");
        printf("12. Exit Day\n");
        printf("13. Exit Month\n");
        printf("14. Exit Year\n");
        printf("15. Exit Hour\n");
        printf("16. Exit Minute\n");
        printf("17. Floor\n");
        printf("18. Parking Spot\n");
        printf("19. Hourly Rate\n");
        printf("20. Total Fee\n");
        printf("21. Parking Status\n");
        printf("22. Apply Filters\n");
        printf("0. Return to Main Menu\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
            }

            return;
        }

        if ((choice >= 2 && choice <= 5) || choice == 18)
        {
            printf("Enter the value: ");

            if (scanf("%29s", textValue[choice]) != 1)
            {
                printf("Invalid input.\n");
                return;
            }

            useFilter[choice] = 1;
        }
        else if (choice >= 1 && choice <= 21)
        {
            printf("Enter the value: ");

            if (scanf("%lf", &numberValue[choice]) != 1)
            {
                printf("Invalid input.\n");

                int character;
                while ((character = getchar()) != '\n' && character != EOF)
                {
                }

                return;
            }

            if ((choice == 6 &&
                 (numberValue[choice] < 1 || numberValue[choice] > 4 ||
                  numberValue[choice] != (int)numberValue[choice])) ||
                (choice == 21 &&
                 (numberValue[choice] < 1 || numberValue[choice] > 2 ||
                  numberValue[choice] != (int)numberValue[choice])) ||
                (choice != 6 && choice != 21 &&
                 choice != 19 && choice != 20 &&
                 numberValue[choice] != (int)numberValue[choice]))
            {
                printf("Invalid value.\n");
                return;
            }

            useFilter[choice] = 1;
        }
        else if (choice == 22)
        {
            found = 0;

            printf("\n--- Filter Results ---\n");

            for (int i = 0; i < recordCount; i++)
            {
                int match = 1;

                if (useFilter[1] && records[i].ticketID != numberValue[1])
                    match = 0;

                if (useFilter[2] && strcmp(records[i].plateNumber, textValue[2]) != 0)
                    match = 0;

                if (useFilter[3] && strcmp(records[i].vehicle.make, textValue[3]) != 0)
                    match = 0;

                if (useFilter[4] && strcmp(records[i].vehicle.model, textValue[4]) != 0)
                    match = 0;

                if (useFilter[5] && strcmp(records[i].vehicle.color, textValue[5]) != 0)
                    match = 0;

                if (useFilter[6] &&
                    records[i].vehicle.type != (VehicleType)((int)numberValue[6] - 1))
                    match = 0;

                if (useFilter[7] && records[i].entryTime.day != numberValue[7])
                    match = 0;

                if (useFilter[8] && records[i].entryTime.month != numberValue[8])
                    match = 0;

                if (useFilter[9] && records[i].entryTime.year != numberValue[9])
                    match = 0;

                if (useFilter[10] && records[i].entryTime.hour != numberValue[10])
                    match = 0;

                if (useFilter[11] && records[i].entryTime.minute != numberValue[11])
                    match = 0;

                if (useFilter[12] && records[i].exitTime.day != numberValue[12])
                    match = 0;

                if (useFilter[13] && records[i].exitTime.month != numberValue[13])
                    match = 0;

                if (useFilter[14] && records[i].exitTime.year != numberValue[14])
                    match = 0;

                if (useFilter[15] && records[i].exitTime.hour != numberValue[15])
                    match = 0;

                if (useFilter[16] && records[i].exitTime.minute != numberValue[16])
                    match = 0;

                if (useFilter[17] && records[i].floor != numberValue[17])
                    match = 0;

                if (useFilter[18] && strcmp(records[i].spotNumber, textValue[18]) != 0)
                    match = 0;

                if (useFilter[19] &&
                    (int)(records[i].hourlyRate * 100 + 0.5) !=
                    (int)(numberValue[19] * 100 + 0.5))
                {
                    match = 0;
                }

                if (useFilter[20] &&
                    (int)(records[i].totalFee * 100 + 0.5) !=
                    (int)(numberValue[20] * 100 + 0.5))
                {
                    match = 0;
                }

                if (useFilter[21] &&
                    records[i].status != (ParkingStatus)((int)numberValue[21] - 1))
                    match = 0;

                if (match)
                {
                    displayOneRecord(i);
                    found = 1;
                }
            }

            if (!found)
            {
                printf("No matching parking records found.\n");
            }

            return;
        }
        else if (choice == 0)
        {
            printf("Returning to main menu.\n");
            return;
        }
        else
        {
            printf("Invalid choice.\n");
        }

    } while (choice != 0);
}
