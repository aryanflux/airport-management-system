#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "../include/data.h"
#include "../include/booking.h"

void generateNextBookingID(char id[])
{
    int max = 0;
    for(int i = 0; i < booking_count; i++)
    {
        int number;

        if(sscanf(bookings[i].booking_id, "BK%d", &number) == 1)
        {
            if(number > max)
                max = number;
        }
    }

    snprintf(id, 10, "BK%04d", max + 1);
}

int isValidSeatFormat(const char *seat)
{
    int len = strlen(seat);
    if(len < 2 || len > 3)
        return 0;

    //first char has to be a letter
    if(!isalpha(seat[0]))
        return 0;

    //rest are digits
    for(int i = 1; i < len; i++)
    {
        if(!isdigit(seat[i]))
            return 0;
    }

    //checks if the numeric part is>=1
    int num = atoi(seat + 1);
    if(num < 1)
        return 0;

    return 1;
}
int isSeatTakenOnFlight(int flight_id, const char *seat)
{
    for(int i = 0; i < booking_count; i++)
    {
        if(bookings[i].flight_id == flight_id &&
           strcmp(bookings[i].booking_status, "Confirmed") == 0 &&
           strcmp(bookings[i].seat_number, seat) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void addBooking()
{
    if(booking_count >= MAX_BOOKINGS)
    {
        printf("Booking database is full.\n");
        return;
    }

    int passengerFound = 0, flightFound = 0, flightIndex = -1;

    printf("\n===== ADD BOOKING =====\n");

    generateNextBookingID(bookings[booking_count].booking_id);

    printf("Generated Booking ID: %s\n",
       bookings[booking_count].booking_id);

    printf("Enter Passenger ID: ");
    scanf("%9s", bookings[booking_count].passenger_id);

    for(int i = 0; i < passenger_count; i++)
    {
        if(strcmp(passengers[i].passenger_id,
          bookings[booking_count].passenger_id) == 0){
            passengerFound = 1;
            break;
                }}

    if(passengerFound == 0)
    {
        printf("Passenger not found.\n");
        return;
    }

    printf("Enter Flight ID: ");
    scanf("%d", &bookings[booking_count].flight_id);

    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == bookings[booking_count].flight_id)
        {
            flightFound  = 1;
            flightIndex  = i;
            break;
        }
    }

    if(flightFound == 0)
    {
        printf("Flight not found.\n");
        return;
    }

    if(strcmp(flights[flightIndex].status, "Cancelled") == 0)
    {
        printf("Flight is cancelled. Cannot book.\n");
        return;
    }

    if(flights[flightIndex].available_seats <= 0)
    {
        printf("No seats available on this flight.\n");
        return;
    }

    //seat number validation
    char seat[10];
    int seatOk = 0;

    while(!seatOk)
    {
        printf("Enter Seat Number (e.g. A1, B12): ");
        scanf("%9s", seat);

        //converting to upper case
        seat[0] = toupper(seat[0]);

        if(!isValidSeatFormat(seat))
        {
            printf("Invalid format. Use a letter followed by a number (e.g. A1, C5, F20).\n");
            continue;
        }

        if(isSeatTakenOnFlight(bookings[booking_count].flight_id, seat))
        {
            printf("Seat %s is already taken on this flight. Choose another.\n", seat);
            continue;
        }

        seatOk = 1;
    }

    strcpy(bookings[booking_count].seat_number, seat);
    strcpy(bookings[booking_count].booking_status, "Confirmed");
    flights[flightIndex].available_seats--;
    booking_count++;

    printf("\nBooking Created Successfully!\n");

    /* Offer to print ticket immediately */
    char ch;
    printf("Print ticket now? (y/n): ");
    scanf(" %c", &ch);
    if(ch == 'y' || ch == 'Y')
        generateTicket(bookings[booking_count - 1].booking_id);
}
void cancelBooking()
{
    if(booking_count == 0)
    {
        printf("No bookings available.\n");
        return;
    }

    char id[10], found = 0;
    printf("\nEnter Booking ID to cancel: ");
    scanf("%9s", id);

    for(int i = 0; i < booking_count; i++)
    {
        if(strcmp(bookings[i].booking_id, id) == 0)
        {
            found = 1;

            if(strcmp(bookings[i].booking_status, "Cancelled") == 0)
            {
                printf("Booking is already cancelled.\n");
                return;
            }

            /* Return seat to flight */
            for(int j = 0; j < flight_count; j++)
            {
                if(flights[j].flight_id == bookings[i].flight_id)
                {
                    flights[j].available_seats++;
                    break;
                }
            }

            strcpy(bookings[i].booking_status, "Cancelled");
            printf("Booking cancelled successfully.\n");
            return;
        }
    }

    if(found == 0)
        printf("Booking not found.\n");
}
void viewBooking()
{
    if(booking_count == 0)
    {
        printf("\nNo bookings available.\n");
        return;
    }

    printf("\n===== ALL BOOKINGS =====\n");
    for(int i = 0; i < booking_count; i++)
    {
        printf("\nBooking ID: %s\n",     bookings[i].booking_id);
        printf("Passenger ID: %s\n",    bookings[i].passenger_id);
        printf("Flight ID: %d\n",       bookings[i].flight_id);
        printf("Seat Number: %s\n",     bookings[i].seat_number);
        printf("Booking Status: %s\n",  bookings[i].booking_status);
    }
}
void searchBooking()
{
    if(booking_count == 0)
    {
        printf("\nNo bookings available.\n");
        return;
    }

    char id[10], found = 0;
    printf("\nEnter Booking ID: ");
    scanf("%9s", id);

    for(int i = 0; i < booking_count; i++)
    {
        if(strcmp(bookings[i].booking_id, id) == 0)
        {
            printf("\n===== BOOKING FOUND =====\n");
            printf("Booking ID: %s\n",bookings[i].booking_id);
            printf("Passenger ID: %s\n",bookings[i].passenger_id);
            printf("Flight ID: %d\n",  bookings[i].flight_id);
            printf("Seat Number: %s\n", bookings[i].seat_number);
            printf("Booking Status: %s\n",bookings[i].booking_status);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("\nBooking not found.\n");
}

void printTicketMenu()
{
    if(booking_count == 0)
    {
        printf("\nNo bookings available.\n");
        return;
    }

    char id[10];
    printf("\nEnter Booking ID to print ticket: ");
    scanf("%9s", id);
    generateTicket(id);
}

void generateTicket(char booking_id[])
{
    int bIdx = -1, pIdx = -1, fIdx = -1;
//find booking
    for(int i = 0; i < booking_count; i++)
    {
        if(strcmp(bookings[i].booking_id, booking_id) == 0)
        {
            bIdx = i;
            break;
        }
    }

    if(bIdx == -1)
    {
        printf("Booking not found.\n");
        return;
    }

    if(strcmp(bookings[bIdx].booking_status, "Cancelled") == 0)
    {
        printf("Cannot generate ticket: booking is cancelled.\n");
        return;
    }

//find passenger
    for(int i = 0; i < passenger_count; i++)
    {
        if(strcmp(passengers[i].passenger_id,
          bookings[bIdx].passenger_id) == 0)
        {
            pIdx = i;
            break;
        }
    }

//find flight    
    for(int i = 0; i < flight_count; i++)
    {
        if(flights[i].flight_id == bookings[bIdx].flight_id)
        {
            fIdx = i;
            break;
        }
    }

    printf("\n");
    printf("************************************************************\n");
    printf("*                  BOARDING PASS / TICKET                  *\n");
    printf("************************************************************\n");
    printf("* Booking ID   : %-41s *\n", bookings[bIdx].booking_id);
    printf("* Status       : %-41s *\n", bookings[bIdx].booking_status);
    printf("*----------------------------------------------------------*\n");

    if(pIdx != -1)
    {
        printf("* Passenger    : %-41s *\n", passengers[pIdx].name);
        printf("* Passport No  : %-41s *\n", passengers[pIdx].passport_number);
        printf("* Phone        : %-41s *\n", passengers[pIdx].phone_number);
    }
    else
    {
        printf("* Passenger ID : %-41s *\n", bookings[bIdx].passenger_id);
    }

    printf("*----------------------------------------------------------*\n");

    if(fIdx != -1)
    {
        printf("* Airline      : %-41s *\n", flights[fIdx].airline_name);
        printf("* Flight ID    : %-41d *\n", flights[fIdx].flight_id);
        printf("* From         : %-41s *\n", flights[fIdx].source);
        printf("* To           : %-41s *\n", flights[fIdx].destination);
        printf("* Departure    : %-41s *\n", flights[fIdx].departure_time);
        printf("* Arrival      : %-41s *\n", flights[fIdx].arrival_time);
        printf("* Gate         : %-41d *\n", flights[fIdx].gate_number);

        if(flights[fIdx].delay_minutes > 0)
            printf("* Delay        : %-41d *\n", flights[fIdx].delay_minutes);

        printf("* Flight Status: %-41s *\n", flights[fIdx].status);
    }
    else
    {
        printf("* Flight ID    : %-41d *\n", bookings[bIdx].flight_id);
    }

    printf("*----------------------------------------------------------*\n");
    printf("* Seat Number  : %-41s *\n", bookings[bIdx].seat_number);
    printf("************************************************************\n");
    printf("*            Have a safe and pleasant journey!             *\n");
    printf("************************************************************\n");
}