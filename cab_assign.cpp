#include <iostream>
using namespace std;

const int maxLocations = 10;
const int infinity = 1000000000;

// Road Network
class RoadNetwork
{
    int road[maxLocations + 1][maxLocations + 1];

public:

    RoadNetwork()
    {
        for(int i = 1; i <= maxLocations; i++)
        {
            for(int j = 1; j <= maxLocations; j++)
            {
                if(i == j)
                    road[i][j] = 0;
                else
                    road[i][j] = infinity;
            }
        }
    }

    void addRoad(int start, int end, int distance)
    {
        if(start < 1 || start > maxLocations ||
           end < 1 || end > maxLocations || distance <= 0)
        {
            cout << "Invalid road details.\n";
            return;
        }

        road[start][end] = distance;
        road[end][start] = distance;

        cout << "Road added successfully.\n";
    }

    void findShortestDistances(int source, int distance[], int parent[])
    {
        int visited[maxLocations + 1];

        for(int i = 1; i <= maxLocations; i++)
        {
            distance[i] = infinity;
            visited[i] = 0;
            parent[i] = -1;
        }

        distance[source] = 0;

        for(int count = 1; count <= maxLocations; count++)
        {
            int minDistance = infinity;
            int location = -1;

            for(int i = 1; i <= maxLocations; i++)
            {
                if(visited[i] == 0 && distance[i] < minDistance)
                {
                    minDistance = distance[i];
                    location = i;
                }
            }

            if(location == -1)
                break;

            visited[location] = 1;

            for(int i = 1; i <= maxLocations; i++)
            {
                if(visited[i] == 0 && road[location][i] != infinity)
                {
                    int newDistance = distance[location] + road[location][i];

                    if(newDistance < distance[i])
                    {
                        distance[i] = newDistance;
                        parent[i] = location;
                    }
                }
            }
        }
    }

    void showRoute(int source, int destination, int parent[], int distance[])
    {
        if(distance[destination] == infinity)
        {
            cout << "Destination is not reachable.\n";
            return;
        }

        int path[maxLocations + 1];
        int count = 0;
        int location = destination;

        while(location != -1)
        {
            path[count] = location;
            count++;
            location = parent[location];
        }

        cout << "\nShortest route: ";

        for(int i = count - 1; i >= 0; i--)
        {
            cout << path[i];

            if(i != 0)
                cout << " -> ";
        }

        cout << "\nTotal journey distance: "
             << distance[destination] << "\n";
    }
};


// Customer Node
class Customer
{
public:

    string name;
    int pickup;
    int destination;
    Customer* next;

    Customer(string n, int p, int d)
    {
        name = n;
        pickup = p;
        destination = d;
        next = NULL;
    }
};


// Customer Queue
class CustomerQueue
{
    Customer* front;
    Customer* rear;

public:

    CustomerQueue()
    {
        front = NULL;
        rear = NULL;
    }

    void push(string name, int pickup, int destination)
    {
        Customer* temp = new Customer(name, pickup, destination);

        if(front == NULL)
        {
            front = rear = temp;
        }
        else
        {
            rear->next = temp;
            rear = temp;
        }

        cout << "Customer added successfully.\n";
    }

    Customer* peek()
    {
        return front;
    }

    void pop()
    {
        if(front == NULL)
            return;

        Customer* temp = front;
        front = front->next;

        if(front == NULL)
            rear = NULL;

        delete temp;
    }

    int isEmpty()
    {
        return front == NULL;
    }

    ~CustomerQueue()
    {
        while(front != NULL)
        {
            pop();
        }
    }
};


// Driver Node
class Driver
{
public:

    int id;
    int location;
    int distance;
    Driver* next;

    Driver(int driverId, int driverLocation)
    {
        id = driverId;
        location = driverLocation;
        distance = infinity;
        next = NULL;
    }
};


// Driver Linked List
class DriverPriorityQueue
{
    Driver* head;

public:

    DriverPriorityQueue()
    {
        head = NULL;
    }

    void push(int id, int location)
    {
        Driver* temp = new Driver(id, location);

        if(head == NULL)
        {
            head = temp;
            return;
        }

        Driver* p = head;

        while(p->next != NULL)
        {
            p = p->next;
        }

        p->next = temp;
    }

    Driver* pop()
    {
        if(head == NULL)
            return NULL;

        Driver* temp = head;
        head = head->next;
        temp->next = NULL;

        return temp;
    }

    int isEmpty()
    {
        return head == NULL;
    }

    void updateDistances(int distance[])
    {
        Driver* p = head;

        while(p != NULL)
        {
            p->distance = distance[p->location];
            p = p->next;
        }
    }

    void sort()
    {
        if(head == NULL)
            return;

        for(Driver* p = head; p->next != NULL; p = p->next)
        {
            for(Driver* q = p->next; q != NULL; q = q->next)
            {
                if(p->distance > q->distance)
                {
                    int tempId = p->id;
                    int tempLocation = p->location;
                    int tempDistance = p->distance;

                    p->id = q->id;
                    p->location = q->location;
                    p->distance = q->distance;

                    q->id = tempId;
                    q->location = tempLocation;
                    q->distance = tempDistance;
                }
            }
        }
    }

    void display()
    {
        if(head == NULL)
        {
            cout << "No available drivers.\n";
            return;
        }

        Driver* p = head;

        cout << "\nAvailable Drivers:\n";

        while(p != NULL)
        {
            cout << "Driver ID: " << p->id
                 << " | Location: " << p->location
                 << " | Distance: ";

            if(p->distance == infinity)
                cout << "Not calculated";
            else
                cout << p->distance;

            cout << "\n";

            p = p->next;
        }
    }

    ~DriverPriorityQueue()
    {
        while(head != NULL)
        {
            Driver* temp = head;
            head = head->next;
            delete temp;
        }
    }
};


// Main Ride Booking System
class RideBookingSystem
{
    CustomerQueue customerQueue;
    DriverPriorityQueue driverQueue;
    RoadNetwork roadNetwork;

public:

    void addRoad(int start, int end, int distance)
    {
        roadNetwork.addRoad(start, end, distance);
    }

    void addDriver(int id, int location)
    {
        if(location < 1 || location > maxLocations)
        {
            cout << "Invalid driver location.\n";
            return;
        }

        driverQueue.push(id, location);

        cout << "Driver added successfully.\n";
    }

    void addCustomer(string name, int pickup, int destination)
    {
        if(pickup < 1 || pickup > maxLocations ||
           destination < 1 || destination > maxLocations)
        {
            cout << "Invalid location.\n";
            return;
        }

        customerQueue.push(name, pickup, destination);
    }

    void processRide()
    {
        if(customerQueue.isEmpty())
        {
            cout << "No customers waiting.\n";
            return;
        }

        if(driverQueue.isEmpty())
        {
            cout << "No available drivers.\n";
            return;
        }

        Customer* customer = customerQueue.peek();

        int distance[maxLocations + 1];
        int parent[maxLocations + 1];

        roadNetwork.findShortestDistances(
            customer->pickup, distance, parent
        );

        // Check whether the customer's destination is reachable.
        if(distance[customer->destination] == infinity)
        {
            cout << "Customer destination is not reachable.\n";
            return;
        }

        // Calculate distances of all available drivers.
        driverQueue.updateDistances(distance);

        // Arrange drivers based on their distances.
        driverQueue.sort();

        // Select the nearest driver.
        Driver* selectedDriver = driverQueue.pop();

        if(selectedDriver == NULL ||
           selectedDriver->distance == infinity)
        {
            if(selectedDriver != NULL)
                driverQueue.push(selectedDriver->id,
                                 selectedDriver->location);

            delete selectedDriver;

            cout << "No driver can reach the customer.\n";
            return;
        }

        cout << "\nRide Assigned Successfully!\n";
        cout << "Customer Name: " << customer->name << "\n";
        cout << "Driver ID: " << selectedDriver->id << "\n";
        cout << "Driver Location: " << selectedDriver->location << "\n";
        cout << "Distance to Customer: "
             << selectedDriver->distance << "\n";

        // Display customer's shortest journey route.
        roadNetwork.showRoute(
            customer->pickup,
            customer->destination,
            parent,
            distance
        );

        // Complete the ride.
        customerQueue.pop();

        // Update driver's location to the destination.
        selectedDriver->location = customer->destination;
        selectedDriver->distance = infinity;

        // Add driver back to the available list.
        driverQueue.push(selectedDriver->id, selectedDriver->location);

        delete selectedDriver;

        cout << "\nRide completed. Driver is available again.\n";
    }

    void showDrivers()
    {
        driverQueue.display();
    }
};


// Main Function
int main()
{
    RideBookingSystem system;

    int choice;

    do
    {
        cout << "\n===== RIDE BOOKING SYSTEM =====\n";
        cout << "1. Add Road\n";
        cout << "2. Add Driver\n";
        cout << "3. Add Customer\n";
        cout << "4. Process Ride\n";
        cout << "5. Show Available Drivers\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if(choice == 1)
        {
            int start, end, distance;

            cout << "Enter starting location: ";
            cin >> start;

            cout << "Enter ending location: ";
            cin >> end;

            cout << "Enter road distance: ";
            cin >> distance;

            system.addRoad(start, end, distance);
        }

        else if(choice == 2)
        {
            int id, location;

            cout << "Enter driver ID: ";
            cin >> id;

            cout << "Enter driver location: ";
            cin >> location;

            system.addDriver(id, location);
        }

        else if(choice == 3)
        {
            string name;
            int pickup, destination;

            cout << "Enter customer name: ";
            cin >> name;

            cout << "Enter pickup location: ";
            cin >> pickup;

            cout << "Enter destination: ";
            cin >> destination;

            system.addCustomer(name, pickup, destination);
        }

        else if(choice == 4)
        {
            system.processRide();
        }

        else if(choice == 5)
        {
            system.showDrivers();
        }

        else if(choice == 6)
        {
            cout << "Exiting system.\n";
        }

        else
        {
            cout << "Invalid choice.\n";
        }

    }
    while(choice != 6);

    return 0;
}
