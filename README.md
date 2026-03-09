# 🏨 Grand Vista Hotel & Resorts — Online Room Booking System

> **Case Study 181 — C++ Console Application**  
> A fully functional, terminal-based hotel room booking system built in C++ with coloured UI, file persistence, GST billing, and booking history.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Data Structures](#data-structures)
- [How to Compile & Run](#how-to-compile--run)
- [Application Flow](#application-flow)
  - [1. Banner & Main Menu](#1-banner--main-menu)
  - [2. View All Rooms](#2-view-all-rooms)
  - [3. Book a Room](#3-book-a-room)
  - [4. Booking History](#4-booking-history)
  - [5. Checkout](#5-checkout)
  - [6. Exit](#6-exit)
- [Key Code Concepts](#key-code-concepts)
- [File Persistence](#file-persistence)
- [GST Billing Logic](#gst-billing-logic)

---

## Overview

**Grand Vista Hotel & Resorts** is a console-based C++ application that simulates an online room booking system for a hotel. It allows users to browse available rooms, book them by entering guest details, generate an itemised bill with GST, check out, and view a complete booking history — all from an interactive terminal interface.

The application uses **ANSI escape codes** for coloured output and **Unicode box-drawing characters** to render clean, bordered UI panels directly in the terminal. All data is saved to text files so bookings survive between sessions.

---

## Features

| Feature                 | Description                                                                |
| ----------------------- | -------------------------------------------------------------------------- |
| 🏠 Room Listing         | View all rooms with type, rate per night, and live availability status     |
| 📝 Room Booking         | Enter guest name, select room, specify nights — get instant bill preview   |
| 💰 GST Billing          | Automatically computes 12% GST and shows base amount + tax breakdown       |
| ✅ Checkout             | Select active booking by ID, view final bill, confirm checkout             |
| 📜 Booking History      | View all past and current bookings with status (Active / Done)             |
| 💾 File Persistence     | All rooms and bookings are saved to `.txt` files on disk                   |
| 🎨 Coloured Terminal UI | ANSI colours and box-drawing characters for a clean, readable interface    |
| 🛡️ Input Validation     | Handles invalid menu inputs, non-existent rooms, and negative night values |

---

## Project Structure

```
cpp-project/
├── hotel-management.cpp   # Main source file (all code)
├── rooms.txt              # Auto-generated: stores room data
├── bookings.txt           # Auto-generated: stores booking records
└── readme-images/         # Screenshots used in this README
```

> **Note:** `rooms.txt` and `bookings.txt` are automatically created on first run. You do not need to create them manually.

---

## Data Structures

Two `struct` types hold all the data:

```cpp
struct Room {
    int    number;        // Room number (e.g. 101, 202)
    string type;          // "Single", "Double", "Deluxe", "Suite", "Penthouse"
    double ratePerNight;  // Cost per night in rupees
    bool   available;     // true = available, false = occupied
};

struct Booking {
    int    id;            // Unique booking ID (auto-incremented)
    int    roomNumber;    // Which room was booked
    string guestName;     // Name entered by user
    int    nights;        // Number of nights
    double base;          // Amount before GST
    double total;         // Final amount including 12% GST
    bool   active;        // true = currently checked in, false = checked out
};
```

These are stored in global `vector<Room>` and `vector<Booking>` containers and loaded from / saved to text files.

---

## How to Compile & Run

### Requirements

- A C++ compiler supporting **C++17** or later (e.g. `clang++` or `g++`)
- A terminal that supports **ANSI escape codes** (macOS Terminal, Linux bash, Windows Terminal)

### Compile

```bash
clang++ -std=c++17 hotel-management.cpp -o hotel
```

or with `g++`:

```bash
g++ -std=c++17 hotel-management.cpp -o hotel
```

### Run

```bash
./hotel
```

That's it! The program starts immediately, loads any existing data, and shows the banner + main menu.

---

## Application Flow

### 1. Banner & Main Menu

When the program starts, it displays the hotel banner followed by the interactive main menu. Each menu option is colour-coded for quick identification.

![Banner and Main Menu](readme-images/img1.png)

The main loop runs continuously until the user selects **[5] Exit**. Invalid inputs are caught and the user is re-prompted.

```cpp
int main() {
    loadData();     // Load rooms and bookings from files
    showBanner();   // Display hotel header

    int choice;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        cin.ignore();
        switch (choice) {
            case 1: bookRoom();     break;
            case 2: checkoutRoom(); break;
            case 3: viewRooms();    break;
            case 4: viewHistory();  break;
            case 5: return 0;
        }
    }
}
```

---

### 2. View All Rooms

Option **[3]** displays all 7 hotel rooms in a formatted table. Each room shows its number, type, nightly rate, and live availability status — green for **Available**, red for **Occupied**.

**All rooms available (fresh start):**

![All Rooms Available](readme-images/img2.png)

**After a booking (Room 202 marked Occupied):**

![Room 202 Occupied](readme-images/img5.png)

```cpp
// Availability is displayed with colour based on the boolean flag
if (r.available) {
    statusStr   = " Available ";
    statusColor = GREEN;
} else {
    statusStr   = " Occupied  ";
    statusColor = RED;
}
```

---

### 3. Book a Room

Option **[1]** first shows the room table, then asks the user to:

1. Enter a **room number**
2. Enter the **guest name**
3. Enter the **number of nights**

It then shows a **Booking Preview** with the full bill breakdown before asking for confirmation.

![Booking Form and Preview](readme-images/img3.png)

Once confirmed with `y`, the booking is saved and a success message with the **Booking ID** is shown:

![Booking Success](readme-images/img4.png)

```cpp
double base  = r->ratePerNight * nights;
double gst   = base * GST;          // GST = 0.12 (12%)
double total = base + gst;

// Stored in Booking so checkout can read it directly
b.base  = base;
b.total = total;
```

---

### 4. Booking History

Option **[4]** shows all bookings ever recorded — both active and completed. Status is shown in **green** for Active and **dimmed** for Done.

**Active booking:**

![Booking History Active](readme-images/img6.png)

**After checkout (status changes to Done):**

![Booking History Done](readme-images/img8.png)

---

### 5. Checkout

Option **[2]** lists all currently active bookings. The user enters a **Booking ID** to select their booking. The system displays the **Final Bill** and asks for checkout confirmation.

![Checkout and Final Bill](readme-images/img7.png)

On confirmation:

- The booking's `active` flag is set to `false`
- The room's `available` flag is set back to `true`
- Data is saved to disk

```cpp
b->active = false;          // Mark booking as done
if (r) r->available = true; // Free up the room
saveData();                 // Persist to files
```

---

### 6. Exit

Option **[5]** prints a farewell message and cleanly exits the program with return code `0`.

![Exit Screen](readme-images/img9.png)

---

## Key Code Concepts

### ANSI Colour Constants

Instead of using `#define` macros (which have no type safety), the project uses `constexpr` string constants:

```cpp
// Good practice — typed, compiler-visible constants
constexpr const char* RED   = "\033[31m";
constexpr const char* GREEN = "\033[32m";
constexpr const char* RESET = "\033[0m";   // Resets all formatting

// Usage:
cout << GREEN << "Success!" << RESET << "\n";
```

### Finding a Room by Number

A linear search through the `rooms` vector returns a **pointer** to the room, or `nullptr` if not found:

```cpp
Room* findRoom(int number) {
    for (Room& r : rooms)
        if (r.number == number) return &r;
    return nullptr;
}
```

### Finding an Active Booking

```cpp
Booking* findActiveBooking(int id) {
    for (Booking& b : bookings)
        if (b.id == id && b.active) return &b;
    return nullptr;
}
```

---

## File Persistence

The system reads and writes two plain-text files so that all data persists between runs:

### `rooms.txt` format

```
101 Single 1500 1
102 Single 1500 1
202 Suite 5000 0
...
```

Each line: `roomNumber type ratePerNight available(0/1)`

### `bookings.txt` format

```
3
1 202 3 15000 16800 0 Danish
...
```

First line: next available booking ID. Each subsequent line: `id roomNumber nights base total active(0/1) guestName`

On startup, `loadData()` reads these files. If `rooms.txt` doesn't exist yet, the 7 default rooms are seeded automatically:

```cpp
if (rooms.empty()) {
    rooms = {
        {101, "Single",    1500,  true},
        {102, "Single",    1500,  true},
        {103, "Double",    2500,  true},
        {201, "Deluxe",    3500,  true},
        {202, "Suite",     5000,  true},
        {301, "Penthouse", 10000, true},
    };
    saveData();
}
```

---

## GST Billing Logic

A `const double GST = 0.12` constant defines the 12% GST rate. The base amount and total are calculated at booking time and stored directly in the `Booking` struct — this avoids any floating-point precision errors that would occur if the base were reverse-calculated from the total at checkout.

```cpp
const double GST = 0.12;

// At booking time:
double base  = ratePerNight * nights;
double gst   = base * GST;
double total = base + gst;

// At checkout — read directly, no recalculation needed:
double base = b->base;
double gst  = b->total - base;
```

**Example for Room 202 (Suite) — 3 Nights:**
| Item | Amount |
|---|---|
| Rate per Night | Rs. 5,000 |
| Nights | 3 |
| Base Amount | Rs. 15,000 |
| GST (12%) | Rs. 1,800 |
| **Total** | **Rs. 16,800** |

---

_Grand Vista Hotel & Resorts — Case Study 181 | C++ Project_
