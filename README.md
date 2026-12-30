# Ride Booking and Cab Assignment System (C++)

## Project Overview

This project is a console-based Ride Booking and Cab Assignment System developed in C++. It simulates a simplified ride-booking platform where customers can book rides and the system assigns the nearest available driver based on the shortest road distance.

The system uses a graph to represent the road network and Dijkstra's algorithm to calculate shortest distances between locations. It compares the distances of all available drivers from the customer's pickup location and assigns the driver with the shortest distance.

The project is implemented using manually created data structures rather than STL containers, providing practical experience with linked lists, queues, graphs, and shortest-path algorithms.

## Features

- **Customer Queue (FIFO)** — Customers are processed in the order in which they book their rides.
- **Driver Management** — Available drivers are maintained using a linked list.
- **Road Network Representation** — Locations and connecting roads are represented using a graph with an adjacency matrix.
- **Shortest Distance Calculation** — Dijkstra's algorithm calculates the shortest road distances from the customer's pickup location.
- **Nearest Driver Assignment** — The system compares the shortest distances of all available drivers and assigns the nearest one.
- **Shortest Route Calculation** — The system finds and displays the shortest route from the customer's pickup location to their destination.
- **Driver Location Update** — After completing a ride, the driver's location is updated to the customer's destination.
- **Automatic Distance Recalculation** — Driver distances are recalculated for every new customer request.

## Core Components

| Component | Type | Purpose |
|---|---|---|
| `RoadNetwork` | Graph (Adjacency Matrix) | Stores locations and road distances. |
| `findShortestDistances()` | Dijkstra's Algorithm | Calculates shortest distances between locations. |
| `Customer` | Linked List Node | Stores customer details. |
| `CustomerQueue` | Queue (Linked List) | Maintains customers in FIFO order. |
| `Driver` | Linked List Node | Stores driver ID, current location and distance. |
| `DriverPriorityQueue` | Sorted Linked List | Maintains available drivers and sorts them based on distance. |
| `RideBookingSystem` | Class | Manages customers, drivers, roads and ride assignments. |

## Menu Options

```text
1. Add Road
2. Add Driver
3. Add Customer
4. Process Ride
5. Show Available Drivers
6. Exit
```

## How It Works

### 1. Adding Roads

The system allows roads to be added between different locations along with their distances. These roads are stored in an adjacency matrix, which represents the road network as a graph. The roads are undirected, meaning travel is possible in both directions.

### 2. Adding Drivers

A driver is registered with a unique driver ID and their current location. The driver is added to the available driver linked list.

### 3. Adding Customers

When a customer books a ride, their name, pickup location and destination are stored in a customer node and added to the customer queue.

### 4. Processing a Ride

The ride assignment process follows these steps:

1. **Select Customer:** The system selects the first customer waiting in the queue.
2. **Calculate Shortest Distances:** Dijkstra's algorithm starts from the customer's pickup location and calculates the shortest road distances to all reachable locations.
3. **Calculate Driver Distances:** The system uses these results to find the shortest distance from the customer's pickup location to each available driver's current location.
4. **Sort Drivers:** Available drivers are arranged in ascending order based on their calculated distances.
5. **Assign Driver:** The driver with the shortest distance from the customer's pickup location is selected and assigned.
6. **Calculate Customer Route:** The system reconstructs and displays the shortest route from the customer's pickup location to their destination, along with the total journey distance.
7. **Update Driver Location:** After completing the ride, the driver's current location is updated to the customer's destination.
8. **Reinsert Driver:** The driver is added back to the available driver list with their distance reset for the next customer request.

If no available driver can reach the customer's pickup location, the customer remains in the queue.

### 5. Viewing Available Drivers

The system displays the available drivers along with their IDs, current locations and calculated distances when available.

## Algorithms and Data Structures

| Algorithm / Data Structure | Application |
|---|---|
| Singly Linked List | Stores customer and driver nodes. |
| Queue (FIFO) | Processes customer requests in booking order. |
| Sorted Linked List | Arranges available drivers based on distance. |
| Graph (Adjacency Matrix) | Represents locations and road connections. |
| Dijkstra's Algorithm | Finds shortest road distances. |
| Path Reconstruction | Displays the shortest customer journey route. |

## Time Complexity

Let:
- V = Number of locations in the graph.
- E = Number of roads.
- D = Number of available drivers.
- C = Number of waiting customers.

| Operation | Time Complexity |
|---|---|
| Add Road | O(1) |
| Add Driver | O(D) |
| Add Customer | O(1) |
| Dijkstra's Algorithm (Adjacency Matrix) | O(V²) |
| Update Driver Distances | O(D) |
| Sort Available Drivers | O(D²) |
| Assign Nearest Driver | O(1) |
| Reconstruct Shortest Route | O(V) |

## Build and Run

Compile using:

```bash
g++ -std=c++11 main.cpp -o ridebook
```

Run using:

```bash
./ridebook
```

Replace `main.cpp` with the actual name of your source file if different.

## Limitations

- The road network supports a maximum of 10 locations.
- Road distances are fixed and do not consider real-time traffic conditions.
- The system uses a console-based interface without GPS or live location tracking.
- Driver availability is managed within the program and does not include real-world driver authentication or status tracking.
- Driver IDs are not checked for duplicates.
- The system does not include fare calculation or online payment functionality.
