#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 10

// Room structure
struct Room {
    int number;
    char guest[20];
    int occupied; // 0 = free, 1 = taken
};

// Initialize rooms as free
void initRooms(struct Room rooms[]) {
    for(int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = 100 + i + 1;
        strcpy(rooms[i].guest, "None");
        rooms[i].occupied = 0;
    }
}

// Show all rooms and status
void showRooms(struct Room rooms[]) {
    printf("Room | Guest     | Status\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        printf("%4d | %-9s | %s\n",
            rooms[i].number,
            rooms[i].guest,
            rooms[i].occupied ? "Occupied" : "Free");
    }
}

// Reserve a room if free
void reserveRoom(struct Room rooms[]) {
    int rnum;
    printf("Enter room number to reserve: ");
    scanf("%d", &rnum);
    for(int i = 0; i < MAX_ROOMS; i++) {
        if(rooms[i].number == rnum) {
            if(rooms[i].occupied) {
                printf("Room already reserved.\n");
            } else {
                printf("Enter guest name: ");
                scanf("%s", rooms[i].guest);
                rooms[i].occupied = 1;
                printf("Room reserved successfully.\n");
            }
            return;
        }
    }
    printf("Room number not found.\n");
}

// Cancel reservation for a room
void cancelRoom(struct Room rooms[]) {
    int rnum;
    printf("Enter room number to cancel: ");
    scanf("%d", &rnum);
    for(int i = 0; i < MAX_ROOMS; i++) {
        if(rooms[i].number == rnum) {
            if(rooms[i].occupied) {
                strcpy(rooms[i].guest, "None");
                rooms[i].occupied = 0;
                printf("Reservation cancelled.\n");
            } else {
                printf("Room is already free.\n");
            }
            return;
        }
    }
    printf("Room number not found.\n");
}

// Save room info to file
void saveRooms(struct Room rooms[]) {
    FILE *f = fopen("rooms.txt", "w");
    for(int i = 0; i < MAX_ROOMS; i++) {
        fprintf(f, "%d %s %d\n", rooms[i].number, rooms[i].guest, rooms[i].occupied);
    }
    fclose(f);
}

// Load room info from file
void loadRooms(struct Room rooms[]) {
    FILE *f = fopen("rooms.txt", "r");
    if(f == NULL) return; // file doesn't exist yet
    for(int i = 0; i < MAX_ROOMS; i++) {
        fscanf(f, "%d %s %d", &rooms[i].number, rooms[i].guest, &rooms[i].occupied);
    }
    fclose(f);
}

int main() {
    struct Room rooms[MAX_ROOMS];
    int choice;
    initRooms(rooms);
    loadRooms(rooms);

    do {
        printf("\n1) Show rooms\n2) Reserve\n3) Cancel\n4) Exit\nChoose: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: showRooms(rooms); break;
            case 2: reserveRoom(rooms); break;
            case 3: cancelRoom(rooms); break;
            case 4: saveRooms(rooms); printf("Data saved. Bye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while(choice != 4);

    return 0;
}




// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>

// #define MAX_ROOMS 10

// // Struct to hold room information
// struct Room {
//     int roomNumber;
//     char guestName[50];
//     int isOccupied;  // 0 = free, 1 = occupied
// };

// // Function prototypes
// void initRooms(struct Room rooms[]);
// void displayRooms(struct Room rooms[]);
// void reserveRoom(struct Room rooms[]);
// void cancelReservation(struct Room rooms[]);
// void searchReservation(struct Room rooms[]);
// void saveToFile(struct Room rooms[]);
// void loadFromFile(struct Room rooms[]);

// int main() {
//     struct Room rooms[MAX_ROOMS];
//     int choice;
    
//     initRooms(rooms);
//     loadFromFile(rooms);  // Load previous data
    
//     do {
//         printf("\n=== Hotel Reservation System ===\n");
//         printf("1. View all rooms\n");
//         printf("2. Reserve a room\n");
//         printf("3. Cancel reservation\n");
//         printf("4. Search reservation\n");
//         printf("5. Exit\n");
//         printf("Enter choice: ");
//         scanf("%d", &choice);
        
//         switch(choice) {
//             case 1: displayRooms(rooms); break;
//             case 2: reserveRoom(rooms); break;
//             case 3: cancelReservation(rooms); break;
//             case 4: searchReservation(rooms); break;
//             case 5: saveToFile(rooms); printf("Data saved. Goodbye!\n"); break;
//             default: printf("Invalid choice!\n");
//         }
//     } while(choice != 5);
    
//     return 0;
// }

// // Initialize all rooms as free
// void initRooms(struct Room rooms[]) {
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         rooms[i].roomNumber = i + 101;
//         strcpy(rooms[i].guestName, "Free");
//         rooms[i].isOccupied = 0;
//     }
// }

// // Display all rooms status
// void displayRooms(struct Room rooms[]) {
//     printf("\nRoom No | Guest Name     | Status\n");
//     printf("--------|----------------|--------\n");
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         printf("%7d | %-14s | %s\n", 
//                rooms[i].roomNumber, 
//                rooms[i].guestName, 
//                rooms[i].isOccupied ? "Occupied" : "Free");
//     }
// }

// // Reserve a free room
// void reserveRoom(struct Room rooms[]) {
//     int roomNum;
//     printf("Enter room number to reserve (101-110): ");
//     scanf("%d", &roomNum);
    
//     int found = 0;
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         if(rooms[i].roomNumber == roomNum) {
//             if(rooms[i].isOccupied) {
//                 printf("Room already occupied!\n");
//             } else {
//                 printf("Enter guest name: ");
//                 scanf("%s", rooms[i].guestName);
//                 rooms[i].isOccupied = 1;
//                 printf("Room reserved successfully!\n");
//             }
//             found = 1;
//             break;
//         }
//     }
//     if(!found) printf("Room not found!\n");
// }

// // Cancel reservation
// void cancelReservation(struct Room rooms[]) {
//     int roomNum;
//     printf("Enter room number to cancel: ");
//     scanf("%d", &roomNum);
    
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         if(rooms[i].roomNumber == roomNum) {
//             strcpy(rooms[i].guestName, "Free");
//             rooms[i].isOccupied = 0;
//             printf("Reservation cancelled!\n");
//             return;
//         }
//     }
//     printf("Room not found or already free!\n");
// }

// // Search by guest name
// void searchReservation(struct Room rooms[]) {
//     char name[50];
//     printf("Enter guest name to search: ");
//     scanf("%s", name);
    
//     int found = 0;
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         if(strcmp(rooms[i].guestName, name) == 0 && rooms[i].isOccupied) {
//             printf("Found: Room %d - %s\n", rooms[i].roomNumber, rooms[i].guestName);
//             found = 1;
//         }
//     }
//     if(!found) printf("No reservation found for %s\n", name);
// }

// // Save rooms to file
// void saveToFile(struct Room rooms[]) {
//     FILE *file = fopen("rooms.txt", "w");
//     if(file == NULL) {
//         printf("Error opening file!\n");
//         return;
//     }
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         fprintf(file, "%d %s %d\n", 
//                 rooms[i].roomNumber, rooms[i].guestName, rooms[i].isOccupied);
//     }
//     fclose(file);
// }

// // Load rooms from file
// void loadFromFile(struct Room rooms[]) {
//     FILE *file = fopen("rooms.txt", "r");
//     if(file == NULL) return;  // No file yet
    
//     for(int i = 0; i < MAX_ROOMS; i++) {
//         fscanf(file, "%d %s %d", 
//                &rooms[i].roomNumber, rooms[i].guestName, &rooms[i].isOccupied);
//     }
//     fclose(file);
// }




