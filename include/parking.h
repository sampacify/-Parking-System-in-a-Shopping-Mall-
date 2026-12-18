#ifndef PARKING_H
#define PARKING_H

#define MAX_PLATE_LENGTH 20
#define MAX_SPOT_LENGTH 10
#define MAX_TEXT_LENGTH 30

typedef enum {
    CAR,
    MOTORCYCLE,
    SUV,
    VAN
} VehicleType;

typedef enum {
    PARKED,
    EXITED
} ParkingStatus;

typedef struct {
    char make[MAX_TEXT_LENGTH];
    char model[MAX_TEXT_LENGTH];
    char color[MAX_TEXT_LENGTH];
    VehicleType type;
} Vehicle;

typedef struct {
    int day;
    int month;
    int year;
    int hour;
    int minute;
} DateTime;

typedef struct {
    int ticketID;
    char plateNumber[MAX_PLATE_LENGTH];

    Vehicle vehicle;

    DateTime entryTime;
    DateTime exitTime;

    int floor;
    char spotNumber[MAX_SPOT_LENGTH];

    double hourlyRate;
    double totalFee;

    ParkingStatus status;
} ParkingRecord;

/* Parking record functions */
void initializeParking(void);
void addParkingRecord(ParkingRecord record);
int isTicketIDUsed(int ticketID);
void freeParkingMemory(void);
int getParkingCount(void);
void displayParkingRecords(void);
void searchParkingRecords(void);
void filterParkingRecords(void);

#endif