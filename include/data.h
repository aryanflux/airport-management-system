#ifndef DATA_H
#define DATA_H

#define MAX_FLIGHTS 100
#define MAX_PASSENGERS 100
#define MAX_BOOKINGS 100
#define DATA_FILE "data/airport.dat"

typedef struct {
    int flight_id;
    char airline_name[30];
    char source[30];
    char destination[50];
    char departure_time[30];
    char arrival_time[30];
    int total_seats;
    int available_seats;
    int gate_number;
    int delay_minutes;
    char status[20];
} flight;

typedef struct {
    char booking_id[10];
    char passenger_id[10];
    int flight_id;
    char seat_number[10];
    char booking_status[20];
} booking;

typedef struct {
    char passenger_id[10];
    char name[50];
    int age;
    char phone_number[15];
    char email[50];
    char passport_number[20];
} passenger;

extern flight flights[MAX_FLIGHTS];
extern passenger passengers[MAX_PASSENGERS];
extern booking bookings[MAX_BOOKINGS];

extern int flight_count;
extern int passenger_count;
extern int booking_count;

#endif