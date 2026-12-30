#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class StaySummary {
private:
    int nights;
    double roomCharges;
    double taxAmount;
    double totalBill;

public:
    StaySummary() : nights(0), roomCharges(0.0), taxAmount(0.0), totalBill(0.0) {}

    void setBill(int stayNights, double subtotal, double taxRate) {
        nights = stayNights;
        roomCharges = subtotal;
        taxAmount = subtotal * taxRate;
        totalBill = roomCharges + taxAmount;
    }

    int getNights() const { return nights; }
    double getTotalBill() const { return totalBill; }
};

class Guest {
private:
    int guestId;
    string name;
    string phone;

public:
    Guest() : guestId(0), name("Unknown"), phone("N/A") {}

    Guest(int id, const string& guestName, const string& contact)
        : guestId(id), name(guestName), phone(contact) {}

    int getId() const { return guestId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
};

class Room {
protected:
    int roomNumber;
    double baseRate;
    bool occupied;

public:
    static int totalRooms;

    Room() : roomNumber(0), baseRate(0.0), occupied(false) {
        totalRooms++;
    }

    Room(int number, double rate)
        : roomNumber(number), baseRate(rate), occupied(false) {
        totalRooms++;
    }

    virtual ~Room() {
        totalRooms--;
    }

    int getRoomNumber() const { return roomNumber; }
    double getBaseRate() const { return baseRate; }
    bool isOccupied() const { return occupied; }
    void setOccupied(bool status) { occupied = status; }

    virtual string getCategory() const = 0;
    virtual double calculateSubtotal(int nights) const = 0;
    virtual string serialize() const = 0;

    virtual void display() const {
        cout << "Room #" << roomNumber
             << " | Category: " << getCategory()
             << " | Rate/Night: " << fixed << setprecision(2) << baseRate
             << " | Status: " << (occupied ? "Occupied" : "Available") << "\n";
    }
};

int Room::totalRooms = 0;

class StandardRoom : public Room {
public:
    StandardRoom(int number, double rate) : Room(number, rate) {}

    string getCategory() const override { return "Standard"; }

    double calculateSubtotal(int nights) const override {
        return nights * baseRate;
    }

    string serialize() const override {
        return "STD|" + to_string(roomNumber) + "|" + to_string(baseRate) + "|" +
               to_string(occupied ? 1 : 0);
    }
};

class DeluxeRoom : public Room {
private:
    double breakfastFeePerNight;

public:
    DeluxeRoom(int number, double rate, double breakfastFee)
        : Room(number, rate), breakfastFeePerNight(breakfastFee) {}

    string getCategory() const override { return "Deluxe"; }

    double calculateSubtotal(int nights) const override {
        return nights * (baseRate + breakfastFeePerNight);
    }

    string serialize() const override {
        return "DLX|" + to_string(roomNumber) + "|" + to_string(baseRate) + "|" +
               to_string(occupied ? 1 : 0) + "|" + to_string(breakfastFeePerNight);
    }
};

class SuiteRoom : public Room {
private:
    double loungeCharge;

public:
    SuiteRoom(int number, double rate, double lounge)
        : Room(number, rate), loungeCharge(lounge) {}

    string getCategory() const override { return "Suite"; }

    double calculateSubtotal(int nights) const override {
        return (nights * baseRate) + loungeCharge;
    }

    string serialize() const override {
        return "STE|" + to_string(roomNumber) + "|" + to_string(baseRate) + "|" +
               to_string(occupied ? 1 : 0) + "|" + to_string(loungeCharge);
    }
};

class Reservation {
private:
    int reservationId;
    Guest* guest;           // Aggregation: Guest exists independently
    Room* room;             // Aggregation: Room exists independently
    StaySummary summary;    // Composition: StaySummary belongs to Reservation
    bool active;

public:
    static int totalReservations;

    Reservation() : reservationId(0), guest(nullptr), room(nullptr), active(false) {
        totalReservations++;
    }

    Reservation(int resId, Guest* g, Room* r, int nights)
        : reservationId(resId), guest(g), room(r), active(true) {
        totalReservations++;
        double subtotal = (room != nullptr) ? room->calculateSubtotal(nights) : 0.0;
        summary.setBill(nights, subtotal, 0.12);
        if (room != nullptr) {
            room->setOccupied(true);
        }
    }

    ~Reservation() {
        totalReservations--;
    }

    int getId() const { return reservationId; }
    bool isActive() const { return active; }

    void checkOut() {
        active = false;
        if (room != nullptr) {
            room->setOccupied(false);
        }
    }

    void display() const {
        cout << "Res #" << reservationId
             << " | Guest: " << (guest ? guest->getName() : "N/A")
             << " | Room: " << (room ? to_string(room->getRoomNumber()) : "N/A")
             << " | Nights: " << summary.getNights()
             << " | Bill: " << fixed << setprecision(2) << summary.getTotalBill()
             << " | Status: " << (active ? "Checked-In" : "Checked-Out") << "\n";
    }
};

int Reservation::totalReservations = 0;

class Hotel {
private:
    static const int MAX_GUESTS = 50;
    static const int MAX_ROOMS = 50;
    static const int MAX_RESERVATIONS = 100;

    Guest guests[MAX_GUESTS];
    int guestCount;

    Room* rooms[MAX_ROOMS];
    int roomCount;

    Reservation reservations[MAX_RESERVATIONS];
    int reservationCount;

    Guest* findGuest(int id) {
        for (int i = 0; i < guestCount; i++) {
            if (guests[i].getId() == id) {
                return &guests[i];
            }
        }
        return nullptr;
    }

    int findRoomIndex(int roomNo) const {
        for (int i = 0; i < roomCount; i++) {
            if (rooms[i] != nullptr && rooms[i]->getRoomNumber() == roomNo) {
                return i;
            }
        }
        return -1;
    }

    int readInt(const string& prompt) const {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid integer.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    double readDouble(const string& prompt) const {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

public:
    Hotel() : guestCount(0), roomCount(0), reservationCount(0) {
        guests[guestCount++] = Guest(1, "Daniyal Siddiqui", "0300-5551122");
        guests[guestCount++] = Guest(2, "Maryam Khalid", "0322-7778899");
    }

    ~Hotel() {
        for (int i = 0; i < roomCount; i++) {
            delete rooms[i];
            rooms[i] = nullptr;
        }
    }

    void addRoom() {
        if (roomCount >= MAX_ROOMS) {
            cout << "Room capacity reached.\n";
            return;
        }

        int roomNo = readInt("Room Number: ");
        if (roomNo <= 0 || findRoomIndex(roomNo) != -1) {
            cout << "Invalid or duplicate room number.\n";
            return;
        }

        double rate = readDouble("Base Rate per Night: ");
        if (rate <= 0.0) {
            cout << "Rate must be positive.\n";
            return;
        }

        cout << "1. Standard  2. Deluxe  3. Suite\n";
        int type = readInt("Choice: ");
        if (type == 1) {
            rooms[roomCount++] = new StandardRoom(roomNo, rate);
        } else if (type == 2) {
            double bf = readDouble("Breakfast Fee/Night: ");
            if (bf < 0.0) {
                cout << "Fee cannot be negative.\n";
                return;
            }
            rooms[roomCount++] = new DeluxeRoom(roomNo, rate, bf);
        } else if (type == 3) {
            double lounge = readDouble("Lounge Charge: ");
            if (lounge < 0.0) {
                cout << "Charge cannot be negative.\n";
                return;
            }
            rooms[roomCount++] = new SuiteRoom(roomNo, rate, lounge);
        } else {
            cout << "Invalid room type.\n";
            return;
        }
        cout << "Room added.\n";
    }

    void listRooms() const {
        if (roomCount == 0) {
            cout << "No rooms configured.\n";
            return;
        }
        for (int i = 0; i < roomCount; i++) {
            rooms[i]->display();
        }
    }

    void bookReservation() {
        if (reservationCount >= MAX_RESERVATIONS) {
            cout << "Reservation capacity reached.\n";
            return;
        }

        int resId = readInt("Reservation ID: ");
        int guestId = readInt("Guest ID (1/2): ");
        int roomNo = readInt("Room Number: ");
        int nights = readInt("Nights: ");

        Guest* g = findGuest(guestId);
        int rIdx = findRoomIndex(roomNo);
        if (g == nullptr || rIdx == -1 || nights <= 0) {
            cout << "Invalid guest, room, or night count.\n";
            return;
        }
        if (rooms[rIdx]->isOccupied()) {
            cout << "Room is already occupied.\n";
            return;
        }

        reservations[reservationCount++] = Reservation(resId, g, rooms[rIdx], nights);
        cout << "Reservation confirmed.\n";
    }

    void checkOutGuest() {
        int resId = readInt("Reservation ID for check-out: ");
        for (int i = 0; i < reservationCount; i++) {
            if (reservations[i].getId() == resId) {
                reservations[i].checkOut();
                cout << "Guest checked out.\n";
                return;
            }
        }
        cout << "Reservation not found.\n";
    }

    void listReservations() const {
        if (reservationCount == 0) {
            cout << "No reservations found.\n";
            return;
        }
        for (int i = 0; i < reservationCount; i++) {
            reservations[i].display();
        }
    }

    void saveRooms(const string& filename = "hotel_rooms.txt") const {
        ofstream out(filename.c_str());
        if (!out) {
            cout << "Failed to open file.\n";
            return;
        }
        out << roomCount << "\n";
        for (int i = 0; i < roomCount; i++) {
            out << rooms[i]->serialize() << "\n";
        }
        out.close();
        cout << "Saved to " << filename << ".\n";
    }

    void loadRooms(const string& filename = "hotel_rooms.txt") {
        ifstream in(filename.c_str());
        if (!in) return;

        for (int i = 0; i < roomCount; i++) {
            delete rooms[i];
            rooms[i] = nullptr;
        }
        roomCount = 0;

        int count = 0;
        if (!(in >> count)) return;
        in.ignore(10000, '\n');

        for (int i = 0; i < count && roomCount < MAX_ROOMS; i++) {
            string line;
            if (!getline(in, line)) break;

            string parts[5];
            int idx = 0;
            string cur = "";
            for (size_t c = 0; c < line.size(); c++) {
                if (line[c] == '|') {
                    if (idx < 5) parts[idx++] = cur;
                    cur = "";
                } else {
                    cur += line[c];
                }
            }
            if (idx < 5) parts[idx] = cur;

            string type = parts[0];
            int roomNo = stoi(parts[1]);
            double rate = stod(parts[2]);
            bool occ = (stoi(parts[3]) == 1);

            Room* r = nullptr;
            if (type == "STD") r = new StandardRoom(roomNo, rate);
            else if (type == "DLX") r = new DeluxeRoom(roomNo, rate, stod(parts[4]));
            else if (type == "STE") r = new SuiteRoom(roomNo, rate, stod(parts[4]));

            if (r != nullptr) {
                r->setOccupied(occ);
                rooms[roomCount++] = r;
            }
        }
        in.close();
    }

    void run() {
        loadRooms();
        while (true) {
            cout << "\n1. Add Room\n"
                 << "2. List Rooms\n"
                 << "3. Book Reservation\n"
                 << "4. Check-Out Guest\n"
                 << "5. List Reservations\n"
                 << "6. Save Rooms\n"
                 << "0. Exit\n";
            int choice = readInt("Choice: ");

            if (choice == 1) addRoom();
            else if (choice == 2) listRooms();
            else if (choice == 3) bookReservation();
            else if (choice == 4) checkOutGuest();
            else if (choice == 5) listReservations();
            else if (choice == 6) saveRooms();
            else if (choice == 0) {
                saveRooms();
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    Hotel hotel;
    hotel.run();
    return 0;
}
