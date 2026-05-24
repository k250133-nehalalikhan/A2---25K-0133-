#include <iostream>
#include <string>
#include <limits> 

using namespace std;

// abstract class user
class user {
protected:
    string name;

public:
    user(string n = "") {
        name = n;
    }

    virtual void show() = 0;
    virtual string role() = 0;
    virtual ~user() {} // Good practice for virtual classes
};

// buyer class
class buyer : public user {
    int budget;

public:
    buyer(string n = "", int b = 0) : user(n) {
        budget = b;
    }

    void show() override {
        cout << name << " " << budget << endl;
    }

    string role() override {
        return "buyer";
    }

    int getbudget() {
        return budget;
    }
};

// extra inheritance
class premiumbuyer : public buyer {
public:
    premiumbuyer(string n = "", int b = 0) : buyer(n, b) {}
};

// seller class
class seller : public user {
public:
    seller(string n = "") : user(n) {}

    void show() override {
        cout << name << endl;
    }

    string role() override {
        return "seller";
    }
};

// admin class
class admin : public user {
public:
    admin() : user("admin") {}

    void show() override {
        cout << name << endl;
    }

    string role() override {
        return "admin";
    }
};

// abstract vehicle
class vehicle {
protected:
    string brand;
    double price;

public:
    vehicle(string b = "", double p = 0) {
        brand = b;
        price = p;
    }

    virtual void display() = 0;
    virtual string type() = 0;
    virtual ~vehicle() {}

    double getprice() {
        return price;
    }

    bool operator==(vehicle &v) {
        return price == v.price;
    }

    bool operator>(vehicle &v) {
        return price > v.price;
    }
};

// car class
class car : public vehicle {
public:
    car(string b = "", double p = 0) : vehicle(b, p) {}

    void display() override {
        cout << "car " << brand << " " << price << endl;
    }

    string type() override {
        return "car";
    }

    double operator+(car &c) {
        return price + c.price;
    }

    friend ostream &operator<<(ostream &out, car &c);
    friend istream &operator>>(istream &in, car &c);
};

ostream &operator<<(ostream &out, car &c) {
    out << c.brand << " " << c.price;
    return out;
}

istream &operator>>(istream &in, car &c) {
    cout << "Enter Brand: ";
    in >> c.brand;
    cout << "Enter Price: ";
    in >> c.price;
    return in;
}

// extra inheritance
class electriccar : public car {
public:
    electriccar(string b = "", double p = 0) : car(b, p) {}
};

// bike class
class bike : public vehicle {
public:
    bike(string b = "", double p = 0) : vehicle(b, p) {}

    void display() override {
        cout << "bike " << brand << " " << price << endl;
    }

    string type() override {
        return "bike";
    }

    double operator+(bike &b) {
        return price + b.price;
    }
};

// abstract listing
class listing {
public:
    virtual void show() = 0;
    virtual ~listing() {}
};

// derived listing
class vehiclelisting : public listing {
    vehicle *v;

public:
    vehiclelisting(vehicle *v1 = NULL) {
        v = v1;
    }

    void show() override {
        if (v != NULL) {
            v->display();
        }
    }
};

// extra inheritance
class featuredlisting : public vehiclelisting {
public:
    featuredlisting(vehicle *v1 = NULL) : vehiclelisting(v1) {}
};

// friend function example
class engine {
    int hp;

public:
    engine(int h = 100) {
        hp = h;
    }

    friend void printengine(engine e);
};

void printengine(engine e) {
    cout << "Engine HP: " << e.hp << endl;
}

// abstraction for search
class searchable {
public:
    virtual void search(double p) = 0;
    virtual ~searchable() {}
};

// market class
class market : public searchable {
    vehicle *arr[10];
    int count;

public:
    market() {
        count = 0;
    }

    void add(vehicle *v) {
        if (count < 10) {
            arr[count] = v;
            count++;
        } else {
            cout << "Market is full!" << endl;
        }
    }

    void showall() {
        if (count == 0) cout << "No listings available." << endl;
        for (int i = 0; i < count; i++) {
            arr[i]->display();
        }
    }

    void search(double p) override {
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (arr[i]->getprice() <= p) {
                arr[i]->display();
                found = true;
            }
        }
        if (!found) cout << "No vehicles found under this price." << endl;
    }
};

// MAIN WITH FULL MENU
int main() {
    car cars[5];
    bike bikes[5];
    int carcount = 0;
    int bikecount = 0;

    market m;
    buyer b1("sara", 500000);
    seller s1("ali");
    admin a1;

    int choice = -1;

    while (choice != 0) {
        cout << "\n--- MENU ---" << endl;
        cout << "1 add car\n2 add bike\n3 show all listings\n4 update car price\n5 compare cars\n6 add car prices" << endl;
        cout << "7 print engine\n8 show cars\n9 search by price\n10 show bikes\n11 show buyer\n12 show seller" << endl;
        cout << "13 show admin\n14 check equal price\n15 input car using >>\n16 output car using <<\n17 show roles" << endl;
        cout << "18 polymorphism test\n0 exit" << endl;
        cout << "Enter Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        if (choice == 1) {
            if (carcount < 5) {
                string b; double p;
                cout << "Enter Brand: "; cin >> b;
                cout << "Enter Price: "; cin >> p;
                cars[carcount] = car(b, p);
                m.add(&cars[carcount]);
                carcount++;
            } else cout << "Car limit reached!" << endl;
        }
        else if (choice == 2) {
            if (bikecount < 5) {
                string b; double p;
                cout << "Enter Brand: "; cin >> b;
                cout << "Enter Price: "; cin >> p;
                bikes[bikecount] = bike(b, p);
                m.add(&bikes[bikecount]);
                bikecount++;
            } else cout << "Bike limit reached!" << endl;
        }
        else if (choice == 3) {
            m.showall();
        }
        else if (choice == 4) {
            int i; double p;
            cout << "Enter Car Index (0-4): "; cin >> i;
            cout << "Enter New Price: "; cin >> p;
            if (i >= 0 && i < carcount) {
                cars[i] = car("updated", p);
            } else cout << "Invalid index." << endl;
        }
        else if (choice == 5) {
            if (carcount >= 2) cout << "Is Car 1 more expensive than Car 2? (1=Yes): " << (cars[0] > cars[1]) << endl;
            else cout << "Need at least 2 cars." << endl;
        }
        else if (choice == 6) {
            if (carcount >= 2) cout << "Total Price: " << (cars[0] + cars[1]) << endl;
            else cout << "Need at least 2 cars." << endl;
        }
        else if (choice == 7) {
            engine e(150);
            printengine(e);
        }
        else if (choice == 8) {
            for (int i = 0; i < carcount; i++) cars[i].display();
        }
        else if (choice == 9) {
            double p;
            cout << "Enter Max Price: "; cin >> p;
            m.search(p);
        }
        else if (choice == 10) {
            for (int i = 0; i < bikecount; i++) bikes[i].display();
        }
        else if (choice == 11) b1.show();
        else if (choice == 12) s1.show();
        else if (choice == 13) a1.show();
        else if (choice == 14) {
            if (carcount >= 2) cout << "Are prices equal? (1=Yes): " << (cars[0] == cars[1]) << endl;
            else cout << "Need at least 2 cars." << endl;
        }
        else if (choice == 15) {
            if (carcount < 5) {
                cin >> cars[carcount];
                m.add(&cars[carcount]);
                carcount++;
            }
        }
        else if (choice == 16) {
            if (carcount > 0) cout << cars[0] << endl;
            else cout << "No cars available." << endl;
        }
        else if (choice == 17) {
            cout << b1.role() << "\n" << s1.role() << "\n" << a1.role() << endl;
            user *u;
            u = &b1; u->show();
            u = &s1; u->show();
            u = &a1; u->show();
        }
    }

    return 0;
}