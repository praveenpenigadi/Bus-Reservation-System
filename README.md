# Bus Reservation System

A command-line based bus reservation system built in C++ that allows users to reserve seats on buses with gender-based seating constraints.

## Features

- **Bus Management**: Install and manage multiple buses with route information
- **Seat Reservation**: Reserve seats on available buses with automatic seat allocation
- **Gender-Based Constraints**: Prevents male passengers from sitting adjacent to female passengers
- **Seat Layout**: Visual representation of bus seating arrangement (8 rows × 4 columns = 32 seats)
- **Ticket Confirmation**: Generate confirmation tickets upon successful booking
- **Bus Search**: View all available buses and their details
- **Time Validation**: 24-hour format time validation for arrival and departure times

## System Requirements

- C++11 or higher
- Linux/Unix or Windows with a C++ compiler (g++, clang, etc.)

## Installation & Setup

### Compile
```bash
g++ -std=c++11 main.cpp -o bus_reservation
```

### Run
```bash
./bus_reservation
```

## Usage

### Main Menu Options

1. **Install New Bus**
   - Add a new bus to the system
   - Provide: Bus number, driver name, arrival time (HH:MM), departure time (HH:MM), source, and destination
   - Maximum of 10 buses can be added to the system

2. **Reserve Seat**
   - Enter the bus number to reserve a seat on
   - Select a seat number (1-32)
   - Enter passenger details (name and gender)
   - System validates gender constraints and confirms the reservation
   - Receives a ticket confirmation with all booking details

3. **Show Bus Details**
   - View the seating layout of a specific bus
   - Shows which seats are occupied (M for Male, F for Female) and available seats
   - Visual layout displays all 32 seats in a 2-2 configuration

4. **Show Available Buses**
   - Lists all buses currently in the system
   - Displays: Bus number, route, driver, arrival time, and departure time

5. **Exit**
   - Gracefully exit the application

## Time Format

All times must be entered in **24-hour format** as `HH:MM`:
- **Valid examples**: 06:30, 14:45, 23:59, 00:00
- **Invalid examples**: 6:30, 2:45 PM, 25:00

## Gender-Based Seating Constraint

The system enforces the following rule:
- **Male passengers cannot sit adjacent to female passengers**
- Seats are arranged in pairs: (0-1) on the left and (2-3) on the right of each row
- When a male tries to book a seat next to an occupied female seat, the reservation is rejected

## Bus Layout

```
        Driver [D]

Left Pair        Right Pair
[01] M/F/Empty   [02] M/F/Empty
[03] M/F/Empty   [04] M/F/Empty
[05] M/F/Empty   [06] M/F/Empty
[07] M/F/Empty   [08] M/F/Empty
[09] M/F/Empty   [10] M/F/Empty
[11] M/F/Empty   [12] M/F/Empty
[13] M/F/Empty   [14] M/F/Empty
[15] M/F/Empty   [16] M/F/Empty
```
*Each bus has 8 rows × 4 columns = 32 total seats*

## Preloaded Buses

The system comes with 5 pre-configured South Indian buses:

| Bus No | Driver  | From         | To           | Arrival | Departure |
|--------|---------|--------------|--------------|---------|-----------|
| 1023   | Ravi    | Hyderabad    | Bangalore    | 06:30   | 14:15     |
| 2045   | Kiran   | Chennai      | Coimbatore   | 07:00   | 12:45     |
| 3087   | Manoj   | Kochi        | Trivandrum   | 09:00   | 13:30     |
| 4109   | Suresh  | Bangalore    | Mysore       | 05:45   | 08:30     |
| 5196   | Arun    | Vijayawada   | Tirupati     | 10:00   | 16:30     |

## Example Workflow

```
=== Bus Reservation System ===
1. Install New Bus
2. Reserve Seat
3. Show Bus Details
4. Show Available Buses
5. Exit
Enter your choice: 4

Available Buses:
1. Bus No: 1023 | From: Hyderabad | To: Bangalore | Driver: Ravi | Arr: 06:30 | Dep: 14:15
2. Bus No: 2045 | From: Chennai | To: Coimbatore | Driver: Kiran | Arr: 07:00 | Dep: 12:45
...

Enter your choice: 2
Enter bus number: 1023
Enter seat number (1-32): 5
Enter passenger name: John Doe
Enter gender (M/F): M

====== TICKET CONFIRMATION ======
Passenger Name : John Doe
Gender         : Male
Seat Number    : 5
Bus Number     : 1023
Driver         : Ravi
Route          : Hyderabad -> Bangalore
Arrival Time   : 06:30
Departure Time : 14:15
=================================
```

## Code Structure

### Data Structures
- **Passenger Struct**: Stores passenger name and gender
- **Bus Class**: Manages bus information and seat allocation

### Key Functions
- `isValidTimeFormat()`: Validates time in HH:MM format
- `isAdjacentFemale()`: Checks for adjacent female passengers
- `Bus::install()`: Adds a new bus with user input
- `Bus::manualInstall()`: Internal function to preload buses
- `Bus::allotSeat()`: Reserve a seat on a bus
- `Bus::show()`: Display bus layout
- `Bus::available()`: List all buses
- `preloadBuses()`: Initialize system with default buses

## Limitations & Future Enhancements

### Current Limitations
- Maximum 10 buses in the system
- No persistent storage (data lost on program exit)
- No seat cancellation or modification
- Limited search functionality
- Basic command-line interface

### Possible Enhancements
- Database integration for persistent storage
- Cancellation and modification of existing bookings
- Advanced search and filtering options
- Graphical User Interface (GUI)
- Payment integration
- Multiple user roles (admin, customer, driver)
- Booking history and reports
- Email/SMS ticket confirmation
- Dynamic pricing based on availability

## License

This project is open source and available for educational purposes.

## Author

[Praveen Penigadi](https://github.com/praveenpenigadi)

---

For questions or suggestions, feel free to open an issue or contribute to the project!
