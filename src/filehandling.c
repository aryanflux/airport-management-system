#include <stdio.h>

#include "../include/data.h"
#include "../include/filehandling.h"
//file handling
void saveData()
{
    FILE *fp = fopen(DATA_FILE, "wb");
    if(fp == NULL)
    {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    fwrite(&flight_count,sizeof(int),     1, fp);
    fwrite(flights,     sizeof(flight),  flight_count, fp);

    fwrite(&passenger_count, sizeof(int),1,fp);
    fwrite(passengers,sizeof(passenger), passenger_count, fp);

    fwrite(&booking_count,sizeof(int),     1, fp);
    fwrite(bookings,sizeof(booking), booking_count,  fp);

    fclose(fp);
    printf("\nData saved successfully to %s\n", DATA_FILE);
}

void loadData()
{
    FILE *fp = fopen(DATA_FILE, "rb");
    if(fp == NULL)
    {
        //this is the first run(no file yet)
        return;
    }

    fread(&flight_count,    sizeof(int), 1, fp);
    fread(flights,          sizeof(flight),flight_count,fp);

    fread(&passenger_count, sizeof(int), 1, fp);
    fread(passengers,       sizeof(passenger), passenger_count, fp);

    fread(&booking_count,   sizeof(int),1,fp);
    fread(bookings,         sizeof(booking), booking_count,  fp);

    fclose(fp);
    printf("data loaded from %s\n", DATA_FILE);
    printf("  flights: %d | passengers: %d | bookings: %d\n",
           flight_count, passenger_count, booking_count);
}
