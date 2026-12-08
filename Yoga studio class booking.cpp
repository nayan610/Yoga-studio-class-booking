#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <sstream>

using namespace std;

// Helper for C++98 compatibility (replaces std::to_string)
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
    Member attendees[50]; // Fixed-size array of objects (safe, no pointer issues)
    int currentCount;

    // Static member counting total active bookings across all classes
    static int totalBookings;

public:
    YogaClass() : className(""), timeSlot(""), capacity(0), currentCount(0) {}

    YogaClass(string name, string time, int cap)
        : className(name), timeSlot(time), capacity(cap > 50 ? 50 : cap), currentCount(0) {}

    string getClassName() const { return className; }
    string getTimeSlot() const { return timeSlot; }
    static int getTotalBookings() { return totalBookings; }

    void addBooking(const Member& member) {
        // Check for duplicate booking
        for (int i = 0; i < currentCount; i++) {
            if (attendees[i].getMemberId() == member.getMemberId()) {
                throw DuplicateBookingException(
                    member.getName() + " is already booked in " + className + " (" + timeSlot + ")"
                );
            }
        }

        // Check for capacity limit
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

// Initialize static member outside the class
int YogaClass::totalBookings = 0;

// 4. Studio Class (Stores Classes & Members in Arrays)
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
        if (memberCount < 50) {
            members[memberCount++] = Member(id, name);
            cout << "[REGISTER] " << name << " (" << id << ")\n";
        }
    }

    void book(const string& memberId, const string& className, const string& timeSlot) {
        Member* m = findMember(memberId);
        YogaClass* yc = findClass(className, timeSlot);

        if (m == NULL || yc == NULL) {
            cout << "[ERROR] Invalid Member or Class.\n\n";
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
            cout << "[ERROR] Booking not found for cancellation.\n\n";
        }
    }

    void printSchedule() const {
        cout << "--- STUDIO SCHEDULE (Total Static Bookings: " << YogaClass::getTotalBookings() << ") ---\n";
        for (int i = 0; i < classCount; i++) {
            classes[i].printAttendees();
        }
        cout << "-------------------------------------------------------------\n\n";
    }
};

// 5. Main Execution
int main() {
    Studio studio;

    // 1. Store Classes in Array
    studio.addClass(YogaClass("Hatha Yoga", "08:00 AM", 2));
    studio.addClass(YogaClass("Vinyasa Flow", "10:00 AM", 3));

    // 2. Register Members
    studio.registerMember("M1", "Aarav");
    studio.registerMember("M2", "Priya");
    studio.registerMember("M3", "Rohan");
    cout << "\n";

    // 3. Run Booking, Exception & Cancellation Scenarios
    studio.book("M1", "Hatha Yoga", "08:00 AM");   // Valid (Static Total: 1)
    studio.book("M2", "Hatha Yoga", "08:00 AM");   // Valid (Static Total: 2 - Full)
    studio.book("M1", "Hatha Yoga", "08:00 AM");   // Throws DuplicateBookingException
    studio.book("M3", "Hatha Yoga", "08:00 AM");   // Throws ClassFullException
    studio.cancel("M1", "Hatha Yoga", "08:00 AM"); // Cancels & prints schedule (Static Total: 1)
    studio.book("M3", "Hatha Yoga", "08:00 AM");   // Valid (Static Total: 2)
    studio.book("M1", "Vinyasa Flow", "10:00 AM"); // Valid (Static Total: 3)

    return 0;
}
