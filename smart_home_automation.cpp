#include <iostream>
#include <string>
using namespace std;

class user;
class room;
class device;

class device {
protected:
    int    id;
    string name;
    bool   status; // true = ON, false = OFF

    static int deviceIDCounter;

public:
    
    device(string deviceName) : name(deviceName), status(false) {
        id = ++deviceIDCounter; // auto-increment unique ID
    }

    virtual ~device() {}

    // Turn device ON
    void turnON() {
        status = true;
        cout << "  [ON]  " << name << " is now ON.\n";
    }

    // Turn device OFF
    void turnOFF() {
        status = false;
        cout << "  [OFF] " << name << " is now OFF.\n";
    }

    bool getStatus() const { return status; }
    int  getID()     const { return id; }
    string getName() const { return name; }

    virtual void showInfo()    const = 0;
    virtual void customControl() = 0;

    
    bool operator==(const device& other) const {
        return this->id == other.id;
    }

    friend ostream& operator<<(ostream& os, const device& d) {
        os << "  [ID:" << d.id << "] " << d.name
            << " | Status: " << (d.status ? "ON" : "OFF");
        return os;
    }
};

// Initialize static counter outside the class (required in C++)
int device::deviceIDCounter = 0;


class light : public device {
    int brightness; // 0–100%

public:
   
    light(string n) : device(n), brightness(50) {}

    void setBrightness(int b) {
        if (b < 0 || b > 100) {
            cout << "  [!] Brightness must be 0-100.\n";
            return;
        }
        brightness = b;
        cout << "  [*] " << name << " brightness set to " << brightness << "%\n";
    }

    void showInfo() const override {
        cout << "  [Light]  ID:" << id << " | " << name
            << " | " << (status ? "ON" : "OFF")
            << " | Brightness: " << brightness << "%\n";
    }

    void customControl() override {
        int b;
        cout << "  Enter brightness (0-100): ";
        cin >> b;
        setBrightness(b);
    }
};


class fan : public device {
    int speed; // 1–5

public:
    fan(string n) : device(n), speed(1) {}

    void setSpeed(int s) {
        if (s < 1 || s > 5) {
            cout << "  [!] Speed must be 1-5.\n";
            return;
        }
        speed = s;
        cout << "  [*] " << name << " speed set to " << speed << "\n";
    }

    void showInfo() const override {
        cout << "  [Fan]    ID:" << id << " | " << name
            << " | " << (status ? "ON" : "OFF")
            << " | Speed: " << speed << "/5\n";
    }

    void customControl() override {
        int s;
        cout << "  Enter fan speed (1-5): ";
        cin >> s;
        setSpeed(s);
    }
};


class AC : public device {
    float temp; // target temperature in Celsius

public:
    AC(string n) : device(n), temp(24.0f) {}

    void setTemperature(float t) {
        if (t < 16.0f || t > 30.0f) {
            cout << "  [!] Temperature must be between 16 and 30 C.\n";
            return;
        }
        temp = t;
        cout << "  [*] " << name << " temperature set to " << temp << "C\n";
    }

    void showInfo() const override {
        cout << "  [AC]     ID:" << id << " | " << name
            << " | " << (status ? "ON" : "OFF")
            << " | Temp: " << temp << "C\n";
    }

    void customControl() override {
        float t;
        cout << "  Enter temperature (16-30 C): ";
        cin >> t;
        setTemperature(t);
    }
};


class fridge : public device {
    float temp; // internal temperature in Celsius

public:
    fridge(string n) : device(n), temp(4.0f) {}

    void setTemp(float t) {
        if (t < -5.0f || t > 10.0f) {
            cout << "  [!] Fridge temp must be between -5 and 10 C.\n";
            return;
        }
        temp = t;
        cout << "  [*] " << name << " internal temp set to " << temp << "C\n";
    }

    void showInfo() const override {
        cout << "  [Fridge] ID:" << id << " | " << name
            << " | " << (status ? "ON" : "OFF")
            << " | Internal Temp: " << temp << "C\n";
    }

    void customControl() override {
        float t;
        cout << "  Enter fridge temperature (-5 to 10 C): ";
        cin >> t;
        setTemp(t);
    }
};


class doorlock : public device {
    bool locked;

public:
    doorlock(string n) : device(n), locked(true) {}

    void lock() {
        locked = true;
        cout << "  [*] " << name << " is now LOCKED.\n";
    }

    void unlock() {
        locked = false;
        cout << "  [*] " << name << " is now UNLOCKED.\n";
    }

    void showInfo() const override {
        cout << "  [Lock]   ID:" << id << " | " << name
            << " | " << (status ? "ON" : "OFF")
            << " | " << (locked ? "LOCKED" : "UNLOCKED") << "\n";
    }

    void customControl() override {
        int ch;
        cout << "  1. Lock   2. Unlock — Choice: ";
        cin >> ch;
        if (ch == 1) lock();
        else         unlock();
    }
};

class room {
    string  name;
    device* devices[20]; // array of base-class pointers
    int     deviceCount;

public:
    room() : deviceCount(0) {}

    room(string n) : name(n), deviceCount(0) {}

    ~room() {
        for (int i = 0; i < deviceCount; i++) {
            delete devices[i]; // free each device from heap
        }
    }

    string getName() const { return name; }

    void setName(string n) { name = n; }

    void addDevice() {
        if (deviceCount >= 20) {
            cout << "  [!] Room is full (max 20 devices).\n";
            return;
        }

        cout << "\n  Select device type:\n"
            << "   1. Light\n   2. Fan\n   3. AC\n"
            << "   4. Fridge\n   5. Door Lock\n"
            << "  Choice: ";
        int ch; cin >> ch;

        cout << "  Enter device name: ";
        string dname; cin >> dname;

        device* newDev = nullptr;

        // We create different objects but store them as device*
        // This is UPCASTING (child pointer → base class pointer)
        switch (ch) {
        case 1: newDev = new light(dname);    break;
        case 2: newDev = new fan(dname);      break;
        case 3: newDev = new AC(dname);       break;
        case 4: newDev = new fridge(dname);   break;
        case 5: newDev = new doorlock(dname); break;
        default:
            cout << "  [!] Invalid choice.\n";
            return;
        }

        devices[deviceCount++] = newDev;
        cout << "  [+] Device '" << dname << "' added! (ID:" << newDev->getID() << ")\n";
    }

    void removeDevice() {
        if (deviceCount == 0) {
            cout << "  [!] No devices to remove.\n";
            return;
        }
        showDevices();
        cout << "  Enter device ID to remove: ";
        int rid; cin >> rid;

        for (int i = 0; i < deviceCount; i++) {
            if (devices[i]->getID() == rid) {
                delete devices[i]; // free heap memory
                // shift remaining devices left
                for (int j = i; j < deviceCount - 1; j++)
                    devices[j] = devices[j + 1];
                deviceCount--;
                cout << "  [-] Device removed.\n";
                return;
            }
        }
        cout << "  [!] Device ID not found.\n";
    }

    void showDevices() const {
        if (deviceCount == 0) {
            cout << "  [!] No devices in this room.\n";
            return;
        }
        cout << "\n  --- Devices in [" << name << "] ---\n";
        for (int i = 0; i < deviceCount; i++) {
            devices[i]->showInfo();
        }
    }

    void controlDevice() {
        if (deviceCount == 0) {
            cout << "  [!] No devices.\n";
            return;
        }
        showDevices();
        cout << "  Enter device ID to control: ";
        int cid; cin >> cid;

        for (int i = 0; i < deviceCount; i++) {
            if (devices[i]->getID() == cid) {
                cout << "  1. Turn ON  2. Turn OFF  3. Custom Setting\n"
                    << "  Choice: ";
                int ch; cin >> ch;
                if (ch == 1) devices[i]->turnON();
                else if (ch == 2) devices[i]->turnOFF();
                else if (ch == 3) devices[i]->customControl();
                return;
            }
        }
        cout << "  [!] Device ID not found.\n";
    }
};


class user {
    string username;
    string password;

    static int totalUsers;

public:
    user() {}

    user(string u, string p) : username(u), password(p) {
        totalUsers++;
    }

    string getUsername() const { return username; }

    bool checkPassword(string p) const {
        return password == p;
    }

    void setUsername(string u) { username = u; }
    void setPassword(string p) { password = p; }

    static int getTotalUsers() { return totalUsers; }

    void signup(string username, string password) {
        this->username = username;
        this->password = password;
        totalUsers++;
        cout << "  [+] Account created for: " << this->username << "\n";
    }
};

int user::totalUsers = 0;

class smartHome {
    user  users[10];
    room  rooms[10];
    int   userCount;
    int   roomCount;
    int   loggedInIndex; // index of currently logged-in user (-1 = none)

public:
    smartHome() : userCount(0), roomCount(0), loggedInIndex(-1) {}

    void signup() {
        if (userCount >= 10) {
            cout << "  [!] Max users reached.\n";
            return;
        }
        string uname, pass;
        cout << "  Enter username: "; cin >> uname;

        // Check if username already exists
        for (int i = 0; i < userCount; i++) {
            if (users[i].getUsername() == uname) {
                cout << "  [!] Username already taken.\n";
                return;
            }
        }

        cout << "  Enter password: "; cin >> pass;
        users[userCount++].signup(uname, pass);
    }

    bool login() {
        string uname, pass;
        cout << "  Enter username: "; cin >> uname;
        cout << "  Enter password: "; cin >> pass;

        for (int i = 0; i < userCount; i++) {
            if (users[i].getUsername() == uname && users[i].checkPassword(pass)) {
                loggedInIndex = i;
                cout << "  [✓] Welcome, " << uname << "!\n";
                return true;
            }
        }
        cout << "  [!] Invalid credentials.\n";
        return false;
    }

    void logout() {
        cout << "  [✓] Logged out successfully.\n";
        loggedInIndex = -1;
    }

   
    // ROOM MANAGEMENT
 
    void addRoom() {
        if (roomCount >= 10) {
            cout << "  [!] Max rooms reached.\n";
            return;
        }
        cout << "  Enter room name: ";
        string rname; cin >> rname;
        rooms[roomCount++].setName(rname);
        cout << "  [+] Room '" << rname << "' added!\n";
    }

    void showRooms() const {
        if (roomCount == 0) {
            cout << "  [!] No rooms added yet.\n";
            return;
        }
        cout << "\n  --- Rooms in Your Smart Home ---\n";
        for (int i = 0; i < roomCount; i++) {
            cout << "  [" << (i + 1) << "] " << rooms[i].getName() << "\n";
        }
    }

    void manageRoom() {
        if (roomCount == 0) {
            cout << "  [!] No rooms yet. Add a room first.\n";
            return;
        }
        showRooms();
        cout << "  Select room number: ";
        int idx; cin >> idx;
        if (idx < 1 || idx > roomCount) {
            cout << "  [!] Invalid room.\n";
            return;
        }

        room& r = rooms[idx - 1]; // reference to selected room
        int choice;
        do {
            cout << "\n  === Room: " << r.getName() << " ===\n"
                << "  1. Add Device\n"
                << "  2. Remove Device\n"
                << "  3. Show Devices\n"
                << "  4. Control a Device\n"
                << "  0. Back\n"
                << "  Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: r.addDevice();     break;
            case 2: r.removeDevice();  break;
            case 3: r.showDevices();   break;
            case 4: r.controlDevice(); break;
            case 0: break;
            default: cout << "  [!] Invalid.\n";
            }
        } while (choice != 0);
    }

   
    void mainMenu() {
        int choice;
        do {
            cout << "\n╔══════════════════════════════╗\n"
                << "║    SMART HOME MAIN MENU      ║\n"
                << "╠══════════════════════════════╣\n"
                << "║  1. Add Room                 ║\n"
                << "║  2. Show Rooms               ║\n"
                << "║  3. Manage a Room            ║\n"
                << "║  0. Logout                   ║\n"
                << "╚══════════════════════════════╝\n"
                << "  Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: addRoom();    break;
            case 2: showRooms();  break;
            case 3: manageRoom(); break;
            case 0: logout();     break;
            default: cout << "  [!] Invalid choice.\n";
            }
        } while (choice != 0);
    }

    void run() {
        int choice;
        cout << "\n======================================\n"
            << "   SMART HOME AUTOMATION SYSTEM\n"
            << "======================================\n";
        do {
            cout << "\n  1. Sign Up\n  2. Login\n  0. Exit\n  Choice: ";
            cin >> choice;

            switch (choice) {
            case 1: signup(); break;
            case 2:
                if (login()) mainMenu();
                break;
            case 0:
                cout << "  Goodbye!\n";
                break;
            default:
                cout << "  [!] Invalid.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    smartHome home;
    home.run();
    return 0;
}

