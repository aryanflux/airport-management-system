#include <stdio.h>

#include "../include/data.h"
#include "../include/flight.h"
#include "../include/passenger.h"
#include "../include/booking.h"
#include "../include/status.h"
#include "../include/reports.h"
#include "../include/filehandling.h"
void flightManagementMenu()
{
    int choice;
    do {
        printf("\n===== FLIGHT MANAGEMENT =====\n");
        printf("1. Add Flight\n");
        printf("2. View Flights\n");
        printf("3. Search Flight\n");
        printf("4. Delete Flight\n");
        printf("5. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addflight();    break;
            case 2: viewflight();   break;
            case 3: searchflight(); break;
            case 4: deleteFlight(); break;
            case 5: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while(choice != 5);
}

void passengerManagementMenu()
{
    int choice;
    do {
        printf("\n===== PASSENGER MANAGEMENT =====\n");
        printf("1. Add Passenger\n");
        printf("2. View Passengers\n");
        printf("3. Search Passenger\n");
        printf("4. Delete Passenger\n");
        printf("5. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addPassenger();    break;
            case 2: viewPassenger();   break;
            case 3: searchPassenger(); break;
            case 4: deletePassenger(); break;
            case 5: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while(choice != 5);
}

void bookingmanagementmenu()
{
    int choice;
    do {
        printf("\n===== BOOKING MANAGEMENT =====\n");
        printf("1. Add Booking\n");
        printf("2. View Bookings\n");
        printf("3. Search Booking\n");
        printf("4. Cancel Booking\n");
        printf("5. Print Ticket\n");
        printf("6. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addBooking();      break;
            case 2: viewBooking();     break;
            case 3: searchBooking();   break;
            case 4: cancelBooking();   break;
            case 5: printTicketMenu(); break;
            case 6: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while(choice != 6);
}

void flightStatusMenu()
{
    int choice;
    do {
        printf("\n===== FLIGHT STATUS =====\n");
        printf("1. View All Flight Statuses\n");
        printf("2. Set Delay\n");
        printf("3. Cancel Flight\n");
        printf("4. Set Boarding\n");
        printf("5. Set Departed\n");
        printf("6. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: viewFlightStatus(); break;
            case 2: updateDelay();      break;
            case 3: cancelFlight();     break;
            case 4: boardFlight();      break;
            case 5: departFlight();     break;
            case 6: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while(choice != 6);
}

void reportsMenu()
{
    int choice;
    do {
        printf("\n===== REPORTS =====\n");
        printf("1. Flight Summary\n");
        printf("2. Passenger Summary\n");
        printf("3. Booking Summary\n");
        printf("4. Flight Occupancy\n");
        printf("5. Back\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: reportFlightSummary();   break;
            case 2: reportPassengerSummary();break;
            case 3: reportBookingSummary();  break;
            case 4: reportOccupancy();       break;
            case 5: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while(choice != 5);
}
int main()
{
    loadData();//loads saved data as soon as code runs

    int choice = 0;
    do {
        printf("\n======================================================\n");
        printf("\n               AIRPORT MANAGEMENT SYSTEM              \n");
        printf("\n======================================================\n");
        printf("\n1. Flight Management\n");
        printf("2. Passenger Management\n");
        printf("3. Booking Management\n");
        printf("4. Flight Status\n");
        printf("5. Reports\n");
        printf("6. Save Data\n");
        printf("7. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: flightManagementMenu();    break;
            case 2: passengerManagementMenu(); break;
            case 3: bookingmanagementmenu();   break;
            case 4: flightStatusMenu();        break;
            case 5: reportsMenu();             break;
            case 6: saveData();                break;
            case 7: saveData(); printf("Exiting..\n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 7);

    return 0;
}
