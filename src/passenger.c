
#include <stdio.h>
#include <string.h>

#include "../include/data.h"
#include "../include/passenger.h"

void generateNextPassengerID(char id[])
{
    int max = 0;

    for(int i = 0; i < passenger_count; i++)
    {
        int number;

        if(sscanf(passengers[i].passenger_id, "PS%d", &number) == 1)
        {
            if(number > max)
                max = number;
        }
    }

    snprintf(id, 10, "PS%03d", max + 1);
}

void addPassenger()
{
    if(passenger_count >= MAX_PASSENGERS)
    {
        printf("Passenger database is full.\n");
        return;
    }

    printf("\n===== ADD PASSENGER =====\n");

generateNextPassengerID(passengers[passenger_count].passenger_id);

printf("Generated Passenger ID: %s\n",
       passengers[passenger_count].passenger_id);

    printf("Enter Name: ");
    scanf(" %[^\n]", passengers[passenger_count].name);

    printf("Enter Age: ");
    scanf("%d", &passengers[passenger_count].age);

    printf("Enter Phone Number: ");
    scanf("%s", passengers[passenger_count].phone_number);

    printf("Enter Email: ");
    scanf("%s", passengers[passenger_count].email);

    printf("Enter Passport Number: ");
    scanf("%s", passengers[passenger_count].passport_number);

    passenger_count++;
    printf("\nPassenger Added Successfully!\n");
}

void viewPassenger()
{
    if(passenger_count == 0)
    {
        printf("No passengers available.\n");
        return;
    }

    for(int i = 0; i < passenger_count; i++)
    {
        printf("\nPassenger ID: %s\n",  passengers[i].passenger_id);
        printf("Name: %s\n",            passengers[i].name);
        printf("Age: %d\n",             passengers[i].age);
        printf("Passport: %s\n",        passengers[i].passport_number);
    }
}

void searchPassenger()
{
    char id[10], found = 0;
    printf("Enter Passenger ID: ");
    scanf("%9s", id);

    for(int i = 0; i < passenger_count; i++)
    {
        if(strcmp(passengers[i].passenger_id, id) == 0)
        {
            printf("\nPassenger Found!\n");
            printf("Name: %s\n",  passengers[i].name);
            printf("Age: %d\n",   passengers[i].age);
            printf("Phone: %s\n", passengers[i].phone_number);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("Passenger not found.\n");
}

void deletePassenger()
{
    if(passenger_count == 0)
    {
        printf("\nNo passengers available.\n");
        return;
    }

    char id[10], found = 0;
    printf("\nEnter Passenger ID to delete: ");
    scanf("%9s", id);

    for(int i = 0; i < passenger_count; i++)
    {
        if(strcmp(passengers[i].passenger_id, id) == 0)
        {
            found = 1;

            //checks active bookings
            int active = 0;
            for(int j = 0; j < booking_count; j++)
            {
                if(strcmp(bookings[j].passenger_id, id) == 0 &&
                    strcmp(bookings[j].booking_status, "Confirmed") == 0)
                {
                    active++;
                        }
            }

            if(active > 0)
            {
                printf("Cannot delete: passenger has %d active booking(s).\n", active);
                printf("Cancel those bookings first.\n");
                return;
            }

            //shift array left
            for(int k = i; k < passenger_count - 1; k++)
                passengers[k] = passengers[k + 1];

            passenger_count--;
            printf("\nPassenger %s deleted successfully.\n", id);
            break;
        }
    }
    if(found == 0)
        printf("Passenger not found.\n");
}