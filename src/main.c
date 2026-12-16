
#include <stdio.h>
#include "../include/parking.h"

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
                printf("Add parking record selected.\n");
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
