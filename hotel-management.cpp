#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// Colors for terminal (makes it look nice!)
const string RESET   = "\033[0m";
const string BOLD    = "\033[1m";
const string DIM     = "\033[2m";

const string RED     = "\033[31m";
const string GREEN   = "\033[32m";
const string YELLOW  = "\033[33m";
const string BLUE    = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN    = "\033[36m";


// Constants
const double GST = 0.12; // 12% TAX

// Structure Definitions
struct Room {
    int    number;
    string type;
    double ratePerNight;
    bool   available;
};

struct Booking {
    int    id;
    int    roomNumber;
    string guestName;
    int    nights;
    double base;   
    double total;  
    bool   active;
};

vector<Room>    rooms;
vector<Booking> bookings;
int             nextId = 1;

// File input and output

void saveData() {
    ofstream rf("rooms.txt");
    if (!rf.is_open()) { cout << RED << "  Error: cannot write rooms.txt\n" << RESET; return; }
    for (const Room& r : rooms)
        rf << r.number << " " << r.type << " "
           << r.ratePerNight << " " << r.available << "\n";

    ofstream bf("bookings.txt");
    if (!bf.is_open()) { cout << RED << "  Error: cannot write bookings.txt\n" << RESET; return; }
    bf << nextId << "\n";
    for (const Booking& b : bookings)
        bf << b.id << " " << b.roomNumber << " " << b.nights << " "
           << b.base << " " << b.total << " " << b.active << " " << b.guestName << "\n";
}

void loadData() {
    ifstream rf("rooms.txt");
    if (rf.is_open()) {
        Room r;
        while (rf >> r.number >> r.type >> r.ratePerNight >> r.available)
            rooms.push_back(r);
    }

    ifstream bf("bookings.txt");
    if (bf.is_open()) {
        bf >> nextId;
        bf.ignore();
        Booking b;
        while (bf >> b.id >> b.roomNumber >> b.nights >> b.base >> b.total >> b.active) {
            getline(bf, b.guestName);
            if (!b.guestName.empty() && b.guestName[0] == ' ')
                b.guestName = b.guestName.substr(1);
            bookings.push_back(b);
        }
    }

    if (rooms.empty()) {
        rooms = {
            {101, "Single",     1500, true},
            {102, "Single",     1500, true},
            {103, "Double",     2500, true},
            {104, "Double",     2500, true},
            {201, "Deluxe",     3500, true},
            {202, "Suite",      5000, true},
            {301, "Penthouse", 10000, true},
        };
        saveData();
    }
}

// UI Design Functions (for borders and lines)
void topBar()    { cout << CYAN << "  ╔══════════════════════════════════════════════╗" << RESET << "\n"; }
void midBar()    { cout << CYAN << "  ╠══════════════════════════════════════════════╣" << RESET << "\n"; }
void botBar()    { cout << CYAN << "  ╚══════════════════════════════════════════════╝" << RESET << "\n"; }
void thinBar()   { cout << CYAN << "  ╟──────────────────────────────────────────────╢" << RESET << "\n"; }

void rowTop()    { cout << YELLOW << "  ╔═══════╦════════════╦══════════════╦═══════════╗" << RESET << "\n"; }
void rowMid()    { cout << YELLOW << "  ╠═══════╬════════════╬══════════════╬═══════════╣" << RESET << "\n"; }
void rowBot()    { cout << YELLOW << "  ╚═══════╩════════════╩══════════════╩═══════════╝" << RESET << "\n"; }
void rowDiv()    { cout << YELLOW << "  ╟───────╫────────────╫──────────────╫───────────╢" << RESET << "\n"; }



Room* findRoom(int number) {
    for (Room& r : rooms)
        if (r.number == number) return &r;
    return nullptr;
}

Booking* findActiveBooking(int id) {
    for (Booking& b : bookings)
        if (b.id == id && b.active) return &b;
    return nullptr;
}

// Header Banner
void showBanner() {
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET
         << BOLD << YELLOW << "       🏨  GRAND VISTA HOTEL & RESORTS      " << RESET
         << CYAN << "  ║" << RESET << "\n";
    thinBar();
    cout << CYAN << "  ║" << RESET
         << DIM  << "        Online Room Booking System  v1.0      "
         << CYAN << "║" << RESET << "\n";
    botBar();
    cout << "\n";
}

// Menu Function
void showMenu() {
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET
         << BOLD << "               MAIN MENU                      "
         << CYAN << "║" << RESET << "\n";
    midBar();
    cout << CYAN << "  ║" << RESET << GREEN  << "   [1]" << RESET << "  Book a Room                           " << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << RED    << "   [2]" << RESET << "  Checkout                              " << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << YELLOW << "   [3]" << RESET << "  View All Rooms                        " << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << BLUE   << "   [4]" << RESET << "  Booking History                       " << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << MAGENTA<< "   [5]" << RESET << "  Search Guest                          " << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << DIM    << "   [6]" << RESET << "  Exit                                  " << CYAN << "║" << RESET << "\n";
    botBar();
    cout << "\n" << BOLD << "  Enter choice: " << RESET;
}

// Feature 1: View Rooms
void viewRooms() {
    cout << "\n";
    rowTop();
    cout << YELLOW << "  ║" << RESET << BOLD
         << " Room  " << YELLOW << "║" << RESET << BOLD
         << " Type       " << YELLOW << "║" << RESET << BOLD
         << " Rate/Night   " << YELLOW << "║" << RESET << BOLD
         << " Status    " << YELLOW << "║" << RESET << "\n";
    rowMid();

    for (int i = 0; i < (int)rooms.size(); i++) {
        const Room& r = rooms[i];
        string statusStr;
        string statusColor;
        if (r.available) {
            statusStr   = " Available ";
            statusColor = GREEN;
        } else {
            statusStr   = " Occupied  ";
            statusColor = RED;
        }

        cout << YELLOW << "  ║" << RESET
             << " " << BOLD << CYAN << setw(5) << left << r.number << RESET
             << YELLOW << " ║" << RESET
             << " " << setw(10) << left << r.type
             << YELLOW << " ║" << RESET
             << " " << BOLD << "Rs." << setw(9) << left << fixed << setprecision(0) << r.ratePerNight << RESET
             << YELLOW << " ║" << RESET
             << statusColor << statusStr << RESET
             << YELLOW << "║" << RESET << "\n";

        if (i < (int)rooms.size() - 1) rowDiv();
    }
    rowBot();
}

// Feature 2: Book a Room
void bookRoom() {
    viewRooms();

    cout << "\n" << BOLD << "  Enter room number: " << RESET;
    int num; cin >> num; cin.ignore();

    Room* r = findRoom(num);
    if (!r)            { cout << RED << "  ✗ Room not found.\n"        << RESET; return; }
    if (!r->available) { cout << RED << "  ✗ Room is not available.\n" << RESET; return; }

    cout << BOLD << "  Guest name       : " << RESET;
    string name; getline(cin, name);

    cout << BOLD << "  Number of nights : " << RESET;
    int nights; cin >> nights; cin.ignore();
    if (nights <= 0) { cout << RED << "  ✗ Nights must be at least 1.\n" << RESET; return; }

    double base  = r->ratePerNight * nights;
    double gst   = base * GST;
    double total = base + gst;  // store base & total in Booking so checkout doesn't recalculate

    // Bill preview box
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET << BOLD << YELLOW
         << "              BOOKING PREVIEW                 "
         << RESET << CYAN << "║" << RESET << "\n";
    midBar();
    cout << CYAN << "  ║" << RESET << "  Guest       : " << BOLD << CYAN << setw(30) << left << name        << RESET << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << "  Room        : " << BOLD       << setw(30) << left << r->number   << RESET << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << "  Type        : " << BOLD       << setw(30) << left << r->type     << RESET << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << "  Rate/Night  : " << BOLD << "Rs." << setw(27) << left << fixed << setprecision(2) << r->ratePerNight << RESET << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << "  Nights      : " << BOLD       << setw(30) << left << nights      << RESET << CYAN << "║" << RESET << "\n";
    thinBar();
    cout << CYAN << "  ║" << RESET << "  Base Amount : " << "Rs." << setw(27) << left << base << RESET << CYAN << "║" << RESET << "\n";
    cout << CYAN << "  ║" << RESET << "  GST  (12%)  : " << "Rs." << setw(27) << left << gst  << RESET << CYAN << "║" << RESET << "\n";
    midBar();
    cout << CYAN << "  ║" << RESET << BOLD << GREEN
         << "  TOTAL       : Rs." << setw(27) << left << total
         << RESET << CYAN << "║" << RESET << "\n";
    botBar();

    cout << "\n" << BOLD << "  Confirm booking? (y/n): " << RESET;
    char c; cin >> c; cin.ignore();
    if (c != 'y' && c != 'Y') { cout << YELLOW << "  Booking cancelled.\n" << RESET; return; }

    cout << DIM << "  Processing your booking... Please wait...\n" << RESET;

    r->available = false;
    Booking b;
    b.id = nextId++; b.roomNumber = num; b.guestName = name;
    b.nights = nights; b.base = base; b.total = total; b.active = true;
    bookings.push_back(b);
    saveData();

    cout << "\n" << GREEN << BOLD << "  ✔ Room booked successfully!" << RESET
         << "  Booking ID: " << BOLD << CYAN << b.id << RESET << "\n\n";
}

// Feature 3: Checkout Room
void checkoutRoom() {
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET << BOLD << YELLOW
         << "               ACTIVE BOOKINGS                  "
         << RESET << CYAN << "║\n" << RESET;
    midBar();

    bool any = false;
    for (const Booking& b : bookings) {
        if (!b.active) continue;
        any = true;
        cout << CYAN << "  ║" << RESET
             << "  #" << BOLD << CYAN << setw(4) << left << b.id << RESET
             << "  Room " << BOLD << setw(5) << left << b.roomNumber << RESET
             << "  " << setw(18) << left << b.guestName
             << GREEN << "Rs." << fixed << setprecision(2) << b.total << RESET
             << "   " << CYAN << "║\n" << RESET;
    }
    if (!any) {
        cout << CYAN << "  ║" << RESET << RED
             << "          No active bookings found.             "
             << RESET << CYAN << "║\n" << RESET;
        botBar(); return;
    }
    botBar();

    cout << "\n" << BOLD << "  Enter Booking ID: " << RESET;
    int id; cin >> id; cin.ignore();

    Booking* b = findActiveBooking(id);
    if (!b) { cout << RED << "  ✗ No active booking with that ID.\n" << RESET; return; }

    Room* r = findRoom(b->roomNumber);
    double base = b->base;           // stored directly — no floating-point recalculation
    double gst  = b->total - base;

    // Final bill
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET << BOLD << YELLOW
         << "                 FINAL BILL                     "
         << RESET << CYAN << "║\n" << RESET;
    midBar();
    cout << CYAN << "  ║" << RESET << "  Booking ID  : " << BOLD << CYAN << setw(32) << left << b->id         << RESET << CYAN << "║\n" << RESET;
    cout << CYAN << "  ║" << RESET << "  Guest       : " << BOLD       << setw(32) << left << b->guestName  << RESET << CYAN << "║\n" << RESET;
    cout << CYAN << "  ║" << RESET << "  Room        : " << BOLD       << setw(32) << left << b->roomNumber << RESET << CYAN << "║\n" << RESET;
    cout << CYAN << "  ║" << RESET << "  Nights      : " << BOLD       << setw(32) << left << b->nights     << RESET << CYAN << "║\n" << RESET;
    thinBar();
    cout << CYAN << "  ║" << RESET << "  Base Amount : " << "Rs." << setw(29) << left << fixed << setprecision(2) << base       << RESET << CYAN << "║\n" << RESET;
    cout << CYAN << "  ║" << RESET << "  GST  (12%)  : " << "Rs." << setw(29) << left << gst                                   << RESET << CYAN << "║\n" << RESET;
    midBar();
    cout << CYAN << "  ║" << RESET << BOLD << GREEN
         << "  TOTAL       : Rs." << setw(29) << left << b->total
         << RESET << CYAN << "║\n" << RESET;
    botBar();

    cout << "\n" << BOLD << "  Confirm checkout? (y/n): " << RESET;
    char c; cin >> c; cin.ignore();
    if (c != 'y' && c != 'Y') { cout << YELLOW << "  Checkout cancelled.\n" << RESET; return; }

    cout << DIM << "  Processing checkout... Please wait...\n" << RESET;

    b->active = false;
    if (r) r->available = true;
    saveData();

    cout << "\n" << GREEN << BOLD << "  ✔ Checked out successfully! Thank you for staying." << RESET << "\n\n";
}

// Feature 4: Booking History
void viewHistory() {
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET << BOLD << YELLOW
         << "              BOOKING HISTORY                   "
         << RESET << CYAN << "║\n" << RESET;
    midBar();

    if (bookings.empty()) {
        cout << CYAN << "  ║" << RESET << DIM
             << "            No bookings recorded.               "
             << RESET << CYAN << "║\n" << RESET;
        botBar(); return;
    }

    for (int i = 0; i < (int)bookings.size(); i++) {
        const Booking& b = bookings[i];
        string statusStr  = b.active ? " Active " : " Done   ";
        string statusClr  = b.active ? GREEN : DIM;

        cout << CYAN << "  ║" << RESET
             << "  #" << BOLD << CYAN << setw(4) << left << b.id << RESET
             << "  Room " << BOLD << setw(4) << left << b.roomNumber << RESET
             << "  " << setw(14) << left << b.guestName
             << setw(3) << right << b.nights << " nts"
             << "  Rs." << BOLD << fixed << setprecision(2) << setw(9) << right << b.total << RESET
             << "  " << statusClr << BOLD << statusStr << RESET
             << CYAN << "║\n" << RESET;

        if (i < (int)bookings.size() - 1) thinBar();
    }
    botBar();
    cout << "\n";
}

// Feature 5: Search Guest
// A simple new feature to easily find guests!
void searchGuest() {
    cout << "\n";
    topBar();
    cout << CYAN << "  ║" << RESET << BOLD << YELLOW
         << "              SEARCH GUEST                      "
         << RESET << CYAN << "║\n" << RESET;
    midBar();

    cout << "\n" << BOLD << "  Enter Guest Name to Search: " << RESET;
    string searchName;
    getline(cin, searchName);

    bool found = false;
    cout << "\n" << BOLD << "  Search Results:\n" << RESET;
    for (int i = 0; i < (int)bookings.size(); i++) {
        const Booking& b = bookings[i];
        // We use .find() so even partial names will match
        if (b.guestName.find(searchName) != string::npos) {
            found = true;
            string status = b.active ? (GREEN + "Active" + RESET) : (DIM + "Checked Out" + RESET);
            
            cout << "  👤 Guest: " << BOLD << b.guestName << RESET 
                 << " | 🛏️  Room: " << b.roomNumber 
                 << " | 💰 Total: Rs." << b.total 
                 << " | Status: " << status << "\n";
        }
    }
    
    if (!found) {
        cout << RED << "  No guest found with that name.\n" << RESET;
    }
    cout << "\n";
}

// Main Program
int main() {
    loadData();
    showBanner();

    int choice;
    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cout << RED << "  Invalid input.\n" << RESET;
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // clear full bad input
            continue;
        }
        cin.ignore();

        switch (choice) {
            case 1: bookRoom();     break;
            case 2: checkoutRoom(); break;
            case 3: viewRooms();    break;
            case 4: viewHistory();  break;
            case 5: searchGuest();  break;
            case 6:
                cout << "\n" << GREEN << BOLD
                     << "  Thank you for choosing Grand Vista Hotel. Goodbye!"
                     << RESET << "\n\n";
                return 0;
            default:
                cout << RED << "  Invalid choice. Please enter 1-6.\n" << RESET;
        }
    }
}