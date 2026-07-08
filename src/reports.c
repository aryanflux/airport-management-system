#include <stdio.h>
#include <string.h>

#include "../include/data.h"
#include "../include/reports.h"
//flight summary
void reportFlightSummary()
{
    if(flight_count == 0) { printf("\nNo flights in the system.\n"); return; }

    int scheduled=0, delayed=0, boarding=0, departed=0, cancelled=0;
    for(int i = 0; i < flight_count; i++)
    {
        if     (strcmp(flights[i].status, "Scheduled") == 0) scheduled++;
        else if(strcmp(flights[i].status, "Delayed")   == 0) delayed++;
        else if(strcmp(flights[i].status, "Boarding")  == 0) boarding++;
        else if(strcmp(flights[i].status, "Departed")  == 0) departed++;
        else if(strcmp(flights[i].status, "Cancelled") == 0) cancelled++;
    }

    printf("\n===== FLIGHT SUMMARY REPORT =====\n");
    printf("Total Flights  : %d\n", flight_count);
    printf("  Scheduled    : %d\n", scheduled);
    printf("  Delayed      : %d\n", delayed);
    printf("  Boarding     : %d\n", boarding);
    printf("  Departed     : %d\n", departed);
    printf("  Cancelled    : %d\n", cancelled);
}

void reportPassengerSummary()
{
    printf("\n===== PASSENGER SUMMARY REPORT =====\n");
    printf("Total Registered Passengers: %d\n", passenger_count);
}

void reportBookingSummary()
{
    if(booking_count == 0) { printf("\nNo bookings in the system.\n"); return; }

    int confirmed=0, cancelled=0;
    for(int i = 0; i < booking_count; i++)
    {
        if     (strcmp(bookings[i].booking_status, "Confirmed") == 0) confirmed++;
        else if(strcmp(bookings[i].booking_status, "Cancelled") == 0) cancelled++;
    }

    printf("\n===== BOOKING SUMMARY REPORT =====\n");
    printf("Total Bookings : %d\n", booking_count);
    printf("  Confirmed    : %d\n", confirmed);
    printf("  Cancelled    : %d\n", cancelled);
}

void reportOccupancy()
{
    if(flight_count == 0) { printf("\nNo flights in the system.\n"); return; }

    printf("\n===== FLIGHT OCCUPANCY REPORT =====\n");
    printf("%-10s %-20s %-8s %-8s %-8s %-12s\n",
           "FlightID", "Airline", "Total", "Booked", "Avail", "Occupancy%");
    printf("----------------------------------------------------------------------\n");

    for(int i = 0; i < flight_count; i++)
    {
        int booked = flights[i].total_seats - flights[i].available_seats;
        float occ  = 0.0f;
        if(flights[i].total_seats > 0)
            occ = (booked * 100.0f) / flights[i].total_seats;

        printf("%-10d %-20s %-8d %-8d %-8d %.1f%%\n",
               flights[i].flight_id,
               flights[i].airline_name,
               flights[i].total_seats,
               booked,
               flights[i].available_seats,
               occ);
    }
}