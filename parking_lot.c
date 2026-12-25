/*
 * Parking Lot Management System
 * Concepts: structures, enumerated types (enum), unions, functions
 */
#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10

enum VehicleType {
    BIKE = 1,
    CAR = 2,
    TRUCK = 3
};

enum SlotStatus {
    FREE = 0,
    OCCUPIED = 1
};

union BillingDetail {
    float hourlyRate;
    int passNumber;
};

struct ParkingSlot {
    int slotNumber;
    enum SlotStatus status;
    char plateNumber[20];
    enum VehicleType type;
    int isPassHolder; /* 1 = Monthly Pass, 0 = Hourly Visitor */
    union BillingDetail billing;
};

const char* getVehicleTypeName(enum VehicleType type) {
    switch (type) {
        case BIKE:  return "Bike";
        case CAR:   return "Car";
        case TRUCK: return "Truck";
        default:    return "Unknown";
    }
}

float getHourlyRate(enum VehicleType type) {
    switch (type) {
        case BIKE:  return 20.0f;
        case CAR:   return 50.0f;
        case TRUCK: return 100.0f;
        default:    return 0.0f;
    }
}

void initLot(struct ParkingSlot lot[], int total) {
    for (int i = 0; i < total; i++) {
        lot[i].slotNumber = i + 1;
        lot[i].status = FREE;
        lot[i].plateNumber[0] = '\0';
        lot[i].isPassHolder = 0;
        lot[i].billing.hourlyRate = 0.0f;
    }
}

int findFreeSlot(struct ParkingSlot lot[], int total) {
    for (int i = 0; i < total; i++) {
        if (lot[i].status == FREE) {
            return i;
        }
    }
    return -1;
}

int findVehicleByPlate(struct ParkingSlot lot[], int total, const char *plate) {
    for (int i = 0; i < total; i++) {
        if (lot[i].status == OCCUPIED && strcmp(lot[i].plateNumber, plate) == 0) {
            return i;
        }
    }
    return -1;
}

void parkVehicle(struct ParkingSlot lot[], int total) {
    int idx = findFreeSlot(lot, total);
    if (idx == -1) {
        printf("Parking lot is full! No free slots available.\n");
        return;
    }

    char plate[20];
    int typeChoice, passChoice;

    printf("Enter Vehicle Plate Number (no spaces, e.g., TN38AB1234): ");
    scanf(" %19s", plate);

    if (findVehicleByPlate(lot, total, plate) != -1) {
        printf("Error: Vehicle %s is already parked in the lot.\n", plate);
        return;
    }

    printf("Select Vehicle Type (1. Bike | 2. Car | 3. Truck): ");
    scanf("%d", &typeChoice);
    if (typeChoice < BIKE || typeChoice > TRUCK) {
        printf("Invalid vehicle type! Entry cancelled.\n");
        return;
    }

    printf("Monthly Pass Holder? (1. Yes | 0. No): ");
    scanf("%d", &passChoice);

    lot[idx].status = OCCUPIED;
    strcpy(lot[idx].plateNumber, plate);
    lot[idx].type = (enum VehicleType)typeChoice;
    lot[idx].isPassHolder = (passChoice == 1) ? 1 : 0;

    if (lot[idx].isPassHolder) {
        printf("Enter Monthly Pass Number: ");
        scanf("%d", &lot[idx].billing.passNumber);
    } else {
        lot[idx].billing.hourlyRate = getHourlyRate(lot[idx].type);
    }

    printf("Vehicle %s (%s) parked at Slot #%d.\n",
           lot[idx].plateNumber,
           getVehicleTypeName(lot[idx].type),
           lot[idx].slotNumber);
}

float removeVehicle(struct ParkingSlot lot[], int total) {
    char plate[20];
    printf("Enter Vehicle Plate Number to exit: ");
    scanf(" %19s", plate);

    int idx = findVehicleByPlate(lot, total, plate);
    if (idx == -1) {
        printf("Vehicle %s not found in the parking lot.\n", plate);
        return 0.0f;
    }

    float fee = 0.0f;
    printf("\n--- Parking Exit Receipt ---\n");
    printf("Slot Number  : %d\n", lot[idx].slotNumber);
    printf("Plate Number : %s\n", lot[idx].plateNumber);
    printf("Vehicle Type : %s\n", getVehicleTypeName(lot[idx].type));

    if (lot[idx].isPassHolder) {
        printf("Billing Type : Monthly Pass (#%d)\n", lot[idx].billing.passNumber);
        printf("Total Fee    : Rs. 0.00 (Covered by Pass)\n");
    } else {
        int hours;
        printf("Enter hours parked (minimum 1): ");
        scanf("%d", &hours);
        if (hours < 1) {
            hours = 1;
        }
        fee = hours * lot[idx].billing.hourlyRate;
        printf("Rate         : Rs. %.2f / hour\n", lot[idx].billing.hourlyRate);
        printf("Total Fee    : Rs. %.2f\n", fee);
    }

    lot[idx].status = FREE;
    lot[idx].plateNumber[0] = '\0';
    printf("Slot #%d is now FREE.\n", lot[idx].slotNumber);
    return fee;
}

void displayLot(struct ParkingSlot lot[], int total) {
    printf("\n%-6s %-10s %-15s %-8s %-18s\n",
           "Slot", "Status", "Plate Number", "Type", "Billing Info");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        if (lot[i].status == FREE) {
            printf("%-6d %-10s %-15s %-8s %-18s\n",
                   lot[i].slotNumber, "FREE", "-", "-", "-");
        } else if (lot[i].isPassHolder) {
            printf("%-6d %-10s %-15s %-8s Pass #%d\n",
                   lot[i].slotNumber, "OCCUPIED", lot[i].plateNumber,
                   getVehicleTypeName(lot[i].type), lot[i].billing.passNumber);
        } else {
            printf("%-6d %-10s %-15s %-8s Rs. %.2f/hr\n",
                   lot[i].slotNumber, "OCCUPIED", lot[i].plateNumber,
                   getVehicleTypeName(lot[i].type), lot[i].billing.hourlyRate);
        }
    }
}

void searchVehicle(struct ParkingSlot lot[], int total) {
    char plate[20];
    printf("Enter Vehicle Plate Number to search: ");
    scanf(" %19s", plate);

    int idx = findVehicleByPlate(lot, total, plate);
    if (idx == -1) {
        printf("Vehicle %s is not currently parked here.\n", plate);
    } else {
        printf("Found: %s (%s) is parked at Slot #%d.\n",
               lot[idx].plateNumber,
               getVehicleTypeName(lot[idx].type),
               lot[idx].slotNumber);
    }
}

void showSummary(struct ParkingSlot lot[], int total, float totalRevenue) {
    int freeCount = 0, bikes = 0, cars = 0, trucks = 0;

    for (int i = 0; i < total; i++) {
        if (lot[i].status == FREE) {
            freeCount++;
        } else if (lot[i].type == BIKE) {
            bikes++;
        } else if (lot[i].type == CAR) {
            cars++;
        } else if (lot[i].type == TRUCK) {
            trucks++;
        }
    }

    printf("\n--- Parking Lot Summary ---\n");
    printf("Total Slots     : %d\n", total);
    printf("Free Slots      : %d\n", freeCount);
    printf("Occupied Slots  : %d (Bikes: %d, Cars: %d, Trucks: %d)\n",
           total - freeCount, bikes, cars, trucks);
    printf("Total Revenue   : Rs. %.2f\n", totalRevenue);
}

void displayMenu() {
    printf("\n========================================\n");
    printf("      PARKING LOT MANAGEMENT SYSTEM     \n");
    printf("========================================\n");
    printf("1. Park a Vehicle\n");
    printf("2. Remove Vehicle & Print Receipt\n");
    printf("3. Display All Parking Slots\n");
    printf("4. Search Vehicle by Plate Number\n");
    printf("5. View Parking Summary & Revenue\n");
    printf("6. Exit\n");
    printf("----------------------------------------\n");
    printf("Enter your choice (1-6): ");
}

int main() {
    struct ParkingSlot lot[MAX_SLOTS];
    float totalRevenue = 0.0f;
    int choice;

    initLot(lot, MAX_SLOTS);

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: parkVehicle(lot, MAX_SLOTS); break;
            case 2: totalRevenue += removeVehicle(lot, MAX_SLOTS); break;
            case 3: displayLot(lot, MAX_SLOTS); break;
            case 4: searchVehicle(lot, MAX_SLOTS); break;
            case 5: showSummary(lot, MAX_SLOTS, totalRevenue); break;
            case 6: printf("Exiting Parking Lot Management System. Goodbye!\n"); break;
            default: printf("Invalid choice! Please enter 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}