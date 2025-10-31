#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Flight {
    int flight_no;
    char source[30];
    char destination[30];
    int seats;
} f;

struct Passenger {
    char name[30];
    int age;
    int flight_no;
} p;

void addFlight() {
    FILE *fp = fopen("flights.txt", "a");
    printf("Enter flight number, source, destination, seats: ");
    scanf("%d %s %s %d", &f.flight_no, f.source, f.destination, &f.seats);
    fwrite(&f, sizeof(f), 1, fp);
    fclose(fp);
    printf("Flight added successfully!\n");
}

void viewFlights() {
    FILE *fp = fopen("flights.txt", "r");
    printf("\n--- Flight List ---\n");
    while (fread(&f, sizeof(f), 1, fp))
        printf("Flight %d | %s → %s | Seats: %d\n", f.flight_no, f.source, f.destination, f.seats);
    fclose(fp);
}

void bookTicket() {
    int flight_no;
    FILE *fp = fopen("flights.txt", "r+");
    FILE *bp = fopen("bookings.txt", "a");

    printf("Enter flight number to book: ");
    scanf("%d", &flight_no);

    while (fread(&f, sizeof(f), 1, fp)) {
        if (f.flight_no == flight_no && f.seats > 0) {
            printf("Enter passenger name and age: ");
            scanf("%s %d", p.name, &p.age);
            p.flight_no = flight_no;
            fwrite(&p, sizeof(p), 1, bp);
            f.seats--;
            fseek(fp, -sizeof(f), SEEK_CUR);
            fwrite(&f, sizeof(f), 1, fp);
            printf("Ticket booked successfully!\n");
            fclose(fp);
            fclose(bp);
            return;
        }
    }

    printf("Flight not found or no seats left.\n");
    fclose(fp);
    fclose(bp);
}

void viewBookings() {
    FILE *bp = fopen("bookings.txt", "r");
    printf("\n--- Passenger List ---\n");
    while (fread(&p, sizeof(p), 1, bp))
        printf("Name: %s | Age: %d | Flight: %d\n", p.name, p.age, p.flight_no);
    fclose(bp);
}

int main() {
    int choice;
    while (1) {
        printf("\n\n--- Airline Management System ---\n");
        printf("1. Add Flight\n2. View Flights\n3. Book Ticket\n4. View Bookings\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addFlight(); break;
            case 2: viewFlights(); break;
            case 3: bookTicket(); break;
            case 4: viewBookings(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}