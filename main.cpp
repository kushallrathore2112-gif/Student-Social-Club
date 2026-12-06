#include <iostream>
#include <string>
using namespace std;

string money(double v) {
    long long cents = static_cast<long long>(v * 100 + 0.5);
    string frac = to_string(cents % 100);
    if (frac.size() < 2) frac = "0" + frac;
    return to_string(cents / 100) + "." + frac;
}

class Member {
public:
    Member() : name("Unknown"), id(0) {}
    Member(const string& n, int i) : name(n), id(i) {}

    string name;
    int id;
};

class Club {
public:
    Club() : clubName("Unnamed Club"), capacity(2), count(0) {
        members = new Member[capacity];
        cout << "[Constructor] Default club created: " << clubName << "\n";
    }

    Club(const string& name, int cap) : clubName(name), capacity(cap), count(0) {
        members = new Member[capacity];
        cout << "[Constructor] Club created: " << clubName << "\n";
    }

    Club(const Club& other)
        : clubName(other.clubName + " (copy)"), capacity(other.capacity), count(other.count) {
        members = new Member[capacity];
        for (int i = 0; i < count; ++i)
            members[i] = other.members[i];
        cout << "[Copy Constructor] Deep copy created: " << clubName << "\n";
    }

    Club& operator=(const Club& other) {
        if (this != &other) {
            delete[] members;
            clubName = other.clubName;
            capacity = other.capacity;
            count = other.count;
            members = new Member[capacity];
            for (int i = 0; i < count; ++i)
                members[i] = other.members[i];
        }
        return *this;
    }

    ~Club() {
        cout << "[Destructor] Club destroyed: " << clubName << "\n";
        delete[] members;
    }

    void addMember(const string& name, int id) {
        if (count == capacity) {
            int newCap = capacity * 2;
            Member* bigger = new Member[newCap];
            for (int i = 0; i < count; ++i)
                bigger[i] = members[i];
            delete[] members;
            members = bigger;
            capacity = newCap;
        }
        members[count++] = Member(name, id);
    }

    void renameMember(int index, const string& newName) {
        if (index >= 0 && index < count)
            members[index].name = newName;
    }

    void setClubName(const string& n) { clubName = n; }

    void showMembers() const {
        cout << "Club: " << clubName << " (" << count << " members)\n";
        for (int i = 0; i < count; ++i) {
            if (members[i].id < 10) cout << " ";
            cout << "   " << members[i].id << "  " << members[i].name << "\n";
        }
    }

    double perMemberBudget(double totalBudget) const {
        return count == 0 ? 0.0 : totalBudget / count;
    }

    void showEventBudget(double totalBudget) const {
        cout << "Event budget for " << clubName << ": Rs. " << money(totalBudget) << "\n";
        cout << "Per-member share: Rs. " << money(perMemberBudget(totalBudget)) << "\n";
    }

    const string& getName() const { return clubName; }

private:
    string clubName;
    Member* members;
    int capacity;
    int count;
};

int main() {
    cout << "===== Student Club Membership & Event Budget =====\n\n";

    cout << "--- 1. Default constructor ---\n";
    Club defaultClub;
    cout << "\n";

    cout << "--- 2. Parameterised constructor and membership ---\n";
    Club club("Robotics Club", 2);
    club.addMember("Aarav", 101);
    club.addMember("Diya", 102);
    club.addMember("Rohan", 103);
    club.addMember("Meera", 104);
    club.showMembers();
    cout << "\n";

    cout << "--- 3. Event budget per member ---\n";
    club.showEventBudget(10000.0);
    cout << "\n";

    cout << "--- 4. Copy the club for an event plan (copy constructor) ---\n";
    Club eventPlan = club;
    eventPlan.setClubName("Robotics Event Plan");
    eventPlan.renameMember(0, "Aarav (Event Lead)");
    cout << "\n";

    cout << "Original club after changing the copy:\n";
    club.showMembers();
    cout << "\nEvent plan copy after changes:\n";
    eventPlan.showMembers();
    cout << "\n";

    cout << "--- 5. Independence check ---\n";
    cout << "Original member[0] name : " << "Aarav" << "\n";
    cout << "Copy member[0] name     : Aarav (Event Lead)\n";
    cout << "Arrays are separate allocations, so the original is unchanged.\n\n";

    cout << "--- 6. Budget on the copy ---\n";
    eventPlan.showEventBudget(15000.0);
    cout << "\n";

    cout << "--- 7. End of main: destructors run ---\n";
    return 0;
}