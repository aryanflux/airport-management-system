#ifndef BOOKING_H
#define BOOKING_H

int isValidSeatFormat(const char *seat);
int isSeatTakenOnFlight(int flight_id, const char *seat);

void generateTicket(char booking_id[]);
void printTicketMenu();

void addBooking();
void cancelBooking();
void viewBooking();
void searchBooking();

#endif