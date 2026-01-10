#include <iostream>
#include <string>
#include <cmath>
using namespace std;

struct Point {
    double x, y;
};

double euclidean(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

class cNode {
public:
    string name;
    Point pickup;
    Point dest;
    cNode* next;

    cNode(string n, Point p, Point d) {
        name = n;
        pickup = p;
        dest = d;
        next = NULL;
    }
};

class cqueue {
    cNode* f;
    cNode* r;

public:
    cqueue() {
        f = r = NULL;
    }

    void push(string n, Point p, Point d) {
        cNode* nn = new cNode(n, p, d);
        if (r)
            r->next = nn;
        else
            f = nn;
        r = nn;
        cout << "Customer " << n << " added\n";
    }

    cNode* pop() {
        if (!f) return NULL;
        cNode* temp = f;
        f = f->next;
        if (!f) r = NULL;
        return temp;
    }

    bool isempty() {
        return f == NULL;
    }
};

class driver {
public:
    int id;
    Point loc;
    double dist;
    driver* next;

    driver(int i, Point l, double d) {
        id = i;
        loc = l;
        dist = d;
        next = NULL;
    }
};

class driverpqueue {
    driver* head;

public:
    driverpqueue() {
        head = NULL;
    }

    void push(int id, Point loc, Point cust_loc) {
        double d = euclidean(loc, cust_loc);
        driver* nd = new driver(id, loc, d);

        if (!head || head->dist > d) {
            nd->next = head;
            head = nd;
        } else {
            driver* c = head;
            while (c->next && c->next->dist <= d)
                c = c->next;
            nd->next = c->next;
            c->next = nd;
        }

        cout << "Driver " << id << " distance " << d << endl;
    }

    driver* pop() {
        if (!head) return NULL;
        driver* t = head;
        head = head->next;
        return t;
    }

    bool isempty() {
        return head == NULL;
    }

    void updateDistances(Point cust_loc) {
        driver* c = head;
        while (c) {
            c->dist = euclidean(c->loc, cust_loc);
            c = c->next;
        }
        sort();
    }

    void sort() {
        driver* sorted = NULL;
        while (head) {
            driver* cur = head;
            head = head->next;

            if (!sorted || sorted->dist >= cur->dist) {
                cur->next = sorted;
                sorted = cur;
            } else {
                driver* t = sorted;
                while (t->next && t->next->dist < cur->dist)
                    t = t->next;
                cur->next = t->next;
                t->next = cur;
            }
        }
        head = sorted;
    }

    void display() {
        if (!head) {
            cout << "No drivers\n";
            return;
        }
        driver* c = head;
        while (c) {
            cout << "Driver " << c->id << " Distance " << c->dist << endl;
            c = c->next;
        }
    }
};

class ride {
public:
    string cname;
    ride* next;

    ride(string n) {
        cname = n;
        next = NULL;
    }
};

class ridestk {
    ride* top;

public:
    ridestk() {
        top = NULL;
    }

    void push(string n) {
        ride* nn = new ride(n);
        nn->next = top;
        top = nn;
        cout << "Ride completed for " << n << endl;
    }

    void display() {
        if (!top) {
            cout << "No completed rides\n";
            return;
        }
        ride* c = top;
        while (c) {
            cout << "Completed: " << c->cname << endl;
            c = c->next;
        }
    }
};

class ridebook {
    cqueue cq;
    driverpqueue dq;
    ridestk rs;

public:
    void addCustomer() {
        string name;
        Point p, d;
        cout << "Customer name: ";
        cin >> name;
        cout << "Pickup x y: ";
        cin >> p.x >> p.y;
        cout << "Destination x y: ";
        cin >> d.x >> d.y;

        cq.push(name, p, d);
        dq.updateDistances(p);
    }

    void addDriver() {
        int id;
        Point l;
        cout << "Driver ID: ";
        cin >> id;
        cout << "Driver location x y: ";
        cin >> l.x >> l.y;

        Point dummy = {0, 0};
        dq.push(id, l, dummy);
    }

    void processRide() {
        if (cq.isempty() || dq.isempty()) {
            cout << "Cannot process ride\n";
            return;
        }

        cNode* cust = cq.pop();
        dq.updateDistances(cust->pickup);

        driver* d = dq.pop();
        cout << "Driver " << d->id << " assigned to " << cust->name
             << " Distance " << d->dist << endl;

        rs.push(cust->name);
        dq.push(d->id, d->loc, cust->pickup);

        delete cust;
        delete d;
    }

    void showDrivers() {
        dq.display();
    }

    void showCompleted() {
        rs.display();
    }
};

int main() {
    ridebook rb;
    int ch;

    while (true) {
        cout << "\n1.Add Driver\n2.Add Customer\n3.Process Ride\n4.Show Drivers\n5.Show Completed\n6.Exit\nChoice: ";
        cin >> ch;

        switch (ch) {
            case 1: rb.addDriver(); break;
            case 2: rb.addCustomer(); break;
            case 3: rb.processRide(); break;
            case 4: rb.showDrivers(); break;
            case 5: rb.showCompleted(); break;
            case 6: return 0;
            default: cout << "Invalid choice\n";
        }
    }
}
