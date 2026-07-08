#include <stdio.h>
#include <string.h>

#include "../include/data.h"
#include "../include/flight.h"
int generateNextFlightID()
{
    if(flight_count == 0)
        return 1001;

    int maxID = flights[0].flight_id;

    for(int i = 1; i < flight_count; i++)
    {
        if(flights[i].flight_id > maxID)
            maxID = flights[i].flight_id;
    }

    return maxID + 1;
}
void addflight()
{
    if(flight_count >= MAX_FLIGHTS)
    {
        printf("Flight database is full.\n");
        return;
    }
    printf("\n===== ADD FLIGHT =====\n");

    flights[flight_count].flight_id = generateNextFlightID();

    printf("Generated Flight ID: %d\n",
       flights[flight_count].flight_id);

    
    printf("Enter Airline Name: ");
    scanf(" %[^\n]", flights[flight_count].airline_name);

    printf("Enter Source: ");
    scanf(" %[^\n]", flights[flight_count].source);

    printf("Enter Destination: ");
    scanf(" %[^\n]", flights[flight_count].destination);

    printf("Enter Departure Time: ");
    scanf(" %[^\n]", flights[flight_count].departure_time);

    printf("Enter Arrival Time: ");
    scanf(" %[^\n]", flights[flight_count].arrival_time);

    printf("Enter Total Seats: ");
    scanf("%d", &flights[flight_count].total_seats);
    flights[flight_count].available_seats = flights[flight_count].total_seats;

    printf("Enter Gate Number: ");
    scanf("%d", &flights[flight_count].gate_number);

    flights[flight_count].delay_minutes = 0;
    strcpy(flights[flight_count].status, "Scheduled");

    flight_count++;
    printf("\nFlight Added Successfully!\n");
}

void viewflight()
{
    if(flight_count == 0)
    {
        printf("\nNo flights available.\n");
        return;
    }

    printf("\n===== ALL FLIGHTS =====\n");
    for(int i = 0; i < flight_count; i++)
    {
        printf("\nFlight ID: %d\n",       flights[i].flight_id);
        printf("Airline: %s\n",           flights[i].airline_name);
        printf("Source: %s\n",            flights[i].source);
        printf("Destination: %s\n",       flights[i].destination);
        printf("Status: %s\n",            flights[i].status);
        printf("Available Seats: %d\n",   flights[i].available_seats);
    }
}

void searchflight()
{
    if(flight_count == 0)
    {
        printf("\nNo flights available.\n");
        return;
    }

    int id, found = 0;
    printf("\nEnter Flight ID to search: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            printf("\n===== FLIGHT FOUND =====\n");
            printf("Flight ID: %d\n",       flights[i].flight_id);
            printf("Airline: %s\n",          flights[i].airline_name);
            printf("Source: %s\n",           flights[i].source);
            printf("Destination: %s\n",      flights[i].destination);
            printf("Departure Time: %s\n",   flights[i].departure_time);
            printf("Arrival Time: %s\n",     flights[i].arrival_time);
            printf("Total Seats: %d\n",      flights[i].total_seats);
            printf("Available Seats: %d\n",  flights[i].available_seats);
            printf("Gate Number: %d\n",      flights[i].gate_number);
            printf("Delay Minutes: %d\n",    flights[i].delay_minutes);
            printf("Status: %s\n",           flights[i].status);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("\nFlight not found.\n");
}

void deleteFlight()
{
    if(flight_count == 0)
    {
        printf("\nNo flights available.\n");
        return;
    }

    int id, found = 0;
    printf("\nEnter Flight ID to delete: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            found = 1;

            ///checkign active bookings
            int active = 0;
            for(int j = 0; j < booking_count; j++)
            {
                if(bookings[j].flight_id == id &&
                   strcmp(bookings[j].booking_status, "Confirmed") == 0)
                {
                    active++;
                }
            }

            if(active > 0)
            {
                printf("Cannot delete: %d active booking(s) exist for this flight.\n", active);
                printf("Cancel those bookings first, or cancel the flight.\n");
                return;
            }

            //shift left
            for(int k = i; k < flight_count - 1; k++)
                flights[k] = flights[k + 1];

            flight_count--;
            printf("\nFlight %d deleted successfully.\n", id);
            break;
        }
    }

    if(found == 0)
        printf("Flight not found.\n");
}
