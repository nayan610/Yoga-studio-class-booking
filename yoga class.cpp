#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

string intToString(int num) {
    ostringstream oss;
    oss << num;
    return oss.str();
}

// 1. Custom Exceptions
class ClassFullException : public runtime_error {
public:
    ClassFullException(const string& msg) : runtime_error(msg) {}
};

class DuplicateBookingException : public runtime_error {
public:
    DuplicateBookingException(const string& msg) : runtime_error(msg) {}
};

// 2. Member Class
class Member {
private:
    string memberId;
    string name;

public:
    Member() : memberId(""), name("") {}
    Member(string id, string n) : memberId(id), name(n) {}

    string getMemberId() const { return memberId; }
    string getName() const { return name; }
};

// 3. YogaClass (Static Counter & Array of Members)
class YogaClass {
private:
    string className;
    string timeSlot;
    int capacity;
    Member attendees[50];
    int currentCount;

    static int totalBookings;

public:
    YogaClass() : className(""), timeSlot(""), capacity(0), currentCount(0) {}

    YogaClass(string name, string time, int cap)
        : className(name), timeSlot(time), capacity(cap > 50 ? 50 : cap), currentCount(0) {}

    string getClassName() const { return className; }
    string getTimeSlot() const { return timeSlot; }
    static int getTotalBookings() { return totalBookings; }

    void addBooking(const Member& member) {
        for (int i = 0; i < currentCount; i++) {
            if (attendees[i].getMemberId() == member.getMemberId()) {
                throw DuplicateBookingException(
                    member.getName() + " is already booked in " + className + " (" + timeSlot + ")"
                );
            }
        }

        if (currentCount >= capacity) {
            throw ClassFullException(
                className + " (" + timeSlot + ") is at max capacity (" + intToString(capacity) + ")"
            );
        }

        attendees[currentCount++] = member;
        totalBookings++;
    }

    bool cancelBooking(const string& memberId) {
        for (int i = 0; i < currentCount; i++) {
            if (attendees[i].getMemberId() == memberId) {
                for (int j = i; j < currentCount - 1; j++) {
                    attendees[j] = attendees[j + 1];
                }
                currentCount--;
                totalBookings--;
                return true;
            }
        }
        return false;
    }

    void printAttendees() const {
        cout << "  " << left << setw(15) << className
             << " | " << setw(10) << timeSlot
             << " | Seats: " << currentCount << "/" << capacity
             << " | Attendees: ";
        if (currentCount == 0) {
            cout << "None";
        } else {
            for (int i = 0; i < currentCount; i++) {
                cout << attendees[i].getName() << " [" << attendees[i].getMemberId() << "]";
                if (i < currentCount - 1) cout << ", ";
            }
        }
        cout << "\n";
    }
};

int YogaClass::totalBookings = 0;

// 4. Studio Class
class Studio {
private:
    YogaClass classes[10];
    int classCount;

    Member members[50];
    int memberCount;

    Member* findMember(const string& id) {
        for (int i = 0; i < memberCount; i++) {
            if (members[i].getMemberId() == id) return &members[i];
        }
        return NULL;
    }

    YogaClass* findClass(const string& name, const string& time) {
        for (int i = 0; i < classCount; i++) {
            if (classes[i].getClassName() == name && classes[i].getTimeSlot() == time) {
                return &classes[i];
            }
        }
        return NULL;
    }

public:
    Studio() : classCount(0), memberCount(0) {}

    void addClass(const YogaClass& yc) {
        if (classCount < 10) {
            classes[classCount++] = yc;
        }
    }

    void registerMember(const string& id, const string& name) {
        if (findMember(id) != NULL) {
            cout << "[ERROR] Member ID '" << id << "' already exists!\n\n";
            return;
        }
        if (memberCount < 50) {
            members[memberCount++] = Member(id, name);
            cout << "[REGISTERED] " << name << " (ID: " << id << ")\n\n";
        } else {
            cout << "[ERROR] Studio member limit reached.\n\n";
        }
    }

    void book(const string& memberId, const string& className, const string& timeSlot) {
        Member* m = findMember(memberId);
        YogaClass* yc = findClass(className, timeSlot);

        if (m == NULL) {
            cout << "[ERROR] Member ID '" << memberId << "' not found. Register the customer first.\n\n";
            return;
        }
        if (yc == NULL) {
            cout << "[ERROR] Class '" << className << "' at '" << timeSlot << "' not found.\n\n";
            return;
        }

        try {
            yc->addBooking(*m);
            cout << "[BOOKED] " << m->getName() << " -> " << className << " (" << timeSlot << ")\n";
            printSchedule();
        } catch (const DuplicateBookingException& e) {
            cout << "[EXCEPTION] DuplicateBookingException: " << e.what() << "\n\n";
        } catch (const ClassFullException& e) {
            cout << "[EXCEPTION] ClassFullException: " << e.what() << "\n\n";
        }
    }

    void cancel(const string& memberId, const string& className, const string& timeSlot) {
        YogaClass* yc = findClass(className, timeSlot);
        if (yc != NULL && yc->cancelBooking(memberId)) {
            cout << "[CANCELLED] Member " << memberId << " removed from " << className << " (" << timeSlot << ")\n";
            printSchedule();
        } else {
            cout << "[ERROR] No active booking found for Member '" << memberId << "' in that class.\n\n";
        }
    }

    void printSchedule() const {
        cout << "\n--- STUDIO SCHEDULE (Total Static Bookings: " << YogaClass::getTotalBookings() << ") ---\n";
        for (int i = 0; i < classCount; i++) {
            classes[i].printAttendees();
        }
        cout << "-------------------------------------------------------------\n\n";
    }
};

// 5. Interactive Main Function
int main() {
    Studio studio;

    // Pre-loaded Yoga Classes
    studio.addClass(YogaClass("Hatha Yoga", "08:00 AM", 2));
    studio.addClass(YogaClass("Vinyasa Flow", "10:00 AM", 3));
    studio.addClass(YogaClass("Power Yoga", "05:30 PM", 2));

    cout << "=== YOGA STUDIO MANAGEMENT SYSTEM ===\n";
    studio.printSchedule();

    int choice;
    while (true) {
        cout << "Select an Option:\n";
        cout << "1. Register New Customer (Member)\n";
        cout << "2. Book a Yoga Class\n";
        cout << "3. Cancel a Booking\n";
        cout << "4. View Current Schedule & Total Bookings\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Please enter a valid number.\n\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear newline buffer

        if (choice == 0) {
            cout << "Exiting Yoga Studio System. Goodbye!\n";
            break;
        }

        string id, name, className, timeSlot;

        switch (choice) {
            case 1:
                cout << "Enter Customer ID (e.g., M1): ";
                getline(cin, id);
                cout << "Enter Customer Name: ";
                getline(cin, name);
                studio.registerMember(id, name);
                break;

            case 2:
                cout << "Enter Customer ID: ";
                getline(cin, id);
                cout << "Enter Class Name (e.g., Hatha Yoga): ";
                getline(cin, className);
                cout << "Enter Time Slot (e.g., 08:00 AM): ";
                getline(cin, timeSlot);
                studio.book(id, className, timeSlot);
                break;

            case 3:
                cout << "Enter Customer ID: ";
                getline(cin, id);
                cout << "Enter Class Name: ";
                getline(cin, className);
                cout << "Enter Time Slot: ";
                getline(cin, timeSlot);
                studio.cancel(id, className, timeSlot);
                break;

            case 4:
                studio.printSchedule();
                break;

            default:
                cout << "[ERROR] Invalid choice. Try again.\n\n";
        }
    }

    return 0;
}
