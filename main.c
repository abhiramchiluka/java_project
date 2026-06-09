#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FLIGHTS 5
#define MAX_NAME_LEN 50

typedef struct {
    int flightNumber;
    char destination[50];
    int totalSeats;
    int availableSeats;
    float ticketPrice;
} Flight;

typedef struct {
    char passengerName[MAX_NAME_LEN];
    int flightNumber;
} Booking;

Flight flights[MAX_FLIGHTS] = {
    {101, "New York", 100, 100, 200.0},
    {102, "London", 80, 80, 250.0},
    {103, "Dubai", 90, 90, 180.0},
    {104, "Paris", 70, 70, 220.0},
    {105, "Tokyo", 75, 75, 320.0}
};

Booking bookings[100];
int bookingCount = 0;

void viewFlights() {
    printf("\nFlight Number | Destination | Available Seats | Ticket Price\n");
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("%12d | %-11s | %15d | $%.2f\n", flights[i].flightNumber, flights[i].destination, flights[i].availableSeats, flights[i].ticketPrice);
    }
}

void bookTicket() {
    int flightNum, i, seatFound = 0;
    char name[MAX_NAME_LEN];

    printf("\nEnter flight number to book: ");
    scanf("%d", &flightNum);
    for (i = 0; i < MAX_FLIGHTS; i++) {
        if (flights[i].flightNumber == flightNum) {
            seatFound = 1;
            if (flights[i].availableSeats > 0) {
                printf("Enter passenger name: ");
                scanf("%s", name);
                strcpy(bookings[bookingCount].passengerName, name);
                bookings[bookingCount].flightNumber = flightNum;
                bookingCount++;
                flights[i].availableSeats--;
                printf("Booking successful! Flight Number %d\n", flightNum);
            } else {
                printf("Sorry, no seats available on Flight Number %d.\n", flightNum);
            }
            break;
        }
    }
    if (!seatFound)
        printf("Flight Number not found.\n");
}

void cancelBooking() {
    int flightNum, found = 0;
    char name[MAX_NAME_LEN];
    printf("\nEnter passenger name: ");
    scanf("%s", name);
    printf("Enter flight number: ");
    scanf("%d", &flightNum);
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].flightNumber == flightNum && strcmp(bookings[i].passengerName, name) == 0) {
            found = 1;
            for (int j = 0; j < MAX_FLIGHTS; j++)
                if (flights[j].flightNumber == flightNum)
                    flights[j].availableSeats++;
            for (int k = i; k < bookingCount - 1; k++)
                bookings[k] = bookings[k + 1];
            bookingCount--;
            printf("Booking cancelled for %s on Flight Number %d.\n", name, flightNum);
            break;
        }
    }
    if (!found)
        printf("Booking not found.\n");
}

void viewBookings() {
    printf("\nCurrent Bookings:\n");
    for (int i = 0; i < bookingCount; i++)
        printf("Passenger: %s | Flight Number: %d\n", bookings[i].passengerName, bookings[i].flightNumber);
}

int main() {
    int choice;
    do {
        printf("\n== Airline Reservation System ==\n");
        printf("1. View Available Flights\n2. Book a Flight\n3. Cancel Booking\n4. View All Bookings\n5. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: viewFlights(); break;
            case 2: bookTicket(); break;
            case 3: cancelBooking(); break;
            case 4: viewBookings(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 5);
return 0;
}