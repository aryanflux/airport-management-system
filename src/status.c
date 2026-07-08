#include <stdio.h>
#include <string.h>

#include "../include/data.h"
#include "../include/status.h"
void updateDelay()
{
    if(flight_count == 0) { printf("\nNo flights available.\n"); return; }

    int id, delay, found = 0;
    printf("\nEnter Flight ID: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            found = 1;
            if(strcmp(flights[i].status, "Cancelled") == 0)
                { printf("Cannot update delay: flight is cancelled.\n"); return; }
            if(strcmp(flights[i].status, "Departed") == 0)
                { printf("Cannot update delay: flight has already departed.\n"); return; }

            printf("Enter delay in minutes: ");
            scanf("%d", &delay);
            if(delay < 0) { printf("Delay cannot be negative.\n"); return; }

            flights[i].delay_minutes = delay;
            strcpy(flights[i].status, delay > 0 ? "Delayed" : "Scheduled");

            printf("\nFlight %d is now %s", id, flights[i].status);
            if(delay > 0) printf(" by %d minutes", delay);
            printf(".\n");
            break;
        }
    }
    if(!found) printf("Flight not found.\n");
}

void cancelFlight()
{
    if(flight_count == 0) { printf("\nNo flights available.\n"); return; }

    int id, found = 0;
    printf("\nEnter Flight ID to cancel: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            found = 1;
            if(strcmp(flights[i].status, "Cancelled") == 0)
                { printf("Flight is already cancelled.\n"); return; }
            if(strcmp(flights[i].status, "Departed") == 0)
                { printf("Cannot cancel: flight has already departed.\n"); return; }

            strcpy(flights[i].status, "Cancelled");

            int affected = 0;
            for(int j = 0; j < booking_count; j++)
            {
                if(bookings[j].flight_id == id &&
                   strcmp(bookings[j].booking_status, "Confirmed") == 0)
                {
                    strcpy(bookings[j].booking_status, "Cancelled");
                    affected++;
                }
            }

            printf("\nFlight %d has been cancelled.\n", id);
            if(affected > 0)
                printf("%d booking(s) were automatically cancelled.\n", affected);
            break;
        }
    }
    if(!found) printf("Flight not found.\n");
}

void boardFlight()
{
    if(flight_count == 0) { printf("\nNo flights available.\n"); return; }

    int id, found = 0;
    printf("\nEnter Flight ID to set Boarding: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            found = 1;
            if(strcmp(flights[i].status, "Cancelled") == 0)
                { printf("Cannot board: flight is cancelled.\n"); return; }
            if(strcmp(flights[i].status, "Departed") == 0)
                { printf("Flight has already departed.\n"); return; }

            strcpy(flights[i].status, "Boarding");
            printf("\nFlight %d status set to Boarding.\n", id);
            break;
        }
    }
    if(!found) printf("Flight not found.\n");
}

void departFlight()
{
    if(flight_count == 0) { printf("\nNo flights available.\n"); return; }

    int id, found = 0;
    printf("\nEnter Flight ID to set Departed: ");
    scanf("%d", &id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == id)
        {
            found = 1;
            if(strcmp(flights[i].status, "Cancelled") == 0)
                { printf("Cannot depart: flight is cancelled.\n"); return; }
            if(strcmp(flights[i].status, "Departed") == 0)
                { printf("Flight has already departed.\n"); return; }

            strcpy(flights[i].status, "Departed");
            printf("\nFlight %d status set to Departed.\n", id);
            break;
        }
    }
    if(!found) printf("Flight not found.\n");
}

void viewFlightStatus()
{
    if(flight_count == 0) { printf("\nNo flights available.\n"); return; }

    printf("\n===== FLIGHT STATUS BOARD =====\n");
    printf("%-10s %-20s %-15s %-15s %-12s %-10s\n",
           "FlightID", "Airline", "Source", "Destination", "Status", "Delay(min)");
    printf("--------------------------------------------------------------------------------\n");

    for(int i = 0; i < flight_count; i++)
    {
        printf("%-10d %-20s %-15s %-15s %-12s %-10d\n",
               flights[i].flight_id,
               flights[i].airline_name,
               flights[i].source,
               flights[i].destination,
               flights[i].status,
               flights[i].delay_minutes);
    }
}
