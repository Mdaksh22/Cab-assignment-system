# Ride Booking System (C++)

## Project Overview

This project is a **console-based ride-booking simulator**, similar in spirit to a simplified Uber/Ola dispatch engine, built entirely in C++ using hand-written data structures rather than the STL. The goal is to demonstrate how classic data structures — queues, sorted lists, and stacks — can be combined to model a real-world matching problem: connecting waiting customers with the nearest available driver, in the right order, while keeping a history of completed rides.

Rather than relying on `std::queue`, `std::list`, or `std::stack`, every structure (the customer queue, the driver list, and the ride history) is implemented from scratch using singly linked lists with raw pointers (`new`/`delete`). This makes the project a good demonstration of:

- **Linked list fundamentals** — node creation, pointer traversal, insertion, and deletion.
- **Queue behavior (FIFO)** — used for customers, so the first person to request a ride is the first to be served.
- **A sorted/priority list** — used for drivers, so the *closest* driver (by distance) is always served first, not just the one added earliest.
- **Stack behavior (LIFO)** — used for ride history, so the most recently completed ride is shown first.
- **Geometric distance calculation** — using the Euclidean distance formula to measure how "close" a driver is to a customer's pickup point.

At a high level, the system simulates the three core actors in a ride-hailing platform:

1. **Customers** — each with a name, a pickup location, and a destination.
2. **Drivers** — each with an ID and a current location, competing to be matched to the nearest customer.
3. **The dispatcher (`ridebook`)** — the class that ties everything together: it holds the customer queue, the driver list, and the ride history, and exposes the operations a real dispatch system would need (add a customer, add a driver, process the next ride, and view current state).

The whole program runs through a simple text menu in `main()`, looping until the user chooses to exit.

## Features

- **Customer queue (FIFO)** — customers are added in the order they request a ride and served in that same order.
- **Driver priority list** — drivers are kept sorted by distance to the current pickup point, so the closest available driver is always matched first.
- **Ride history stack (LIFO)** — completed rides are recorded and displayed most-recent-first.
- **Automatic distance recalculation** — driver distances are recomputed and re-sorted whenever a new pickup location is set.

## Core Components

| Component | Type | Purpose |
|---|---|---|
| `Point` | struct | Simple `(x, y)` coordinate |
| `euclidean()` | function | Straight-line distance between two points |
| `cNode` / `cqueue` | linked list | Customer queue (pickup + destination) |
| `driver` / `driverpqueue` | sorted linked list | Available drivers, ordered by distance |
| `ride` / `ridestk` | linked list (stack) | Log of completed rides |
| `ridebook` | class | Orchestrates the queue, driver list, and history together |

## Menu Options

```
1. Add Driver     - register a new driver with an (x, y) location
2. Add Customer   - register a customer with pickup and destination
3. Process Ride   - pop the next customer, assign the nearest driver
4. Show Drivers   - list all drivers sorted by current distance
5. Show Completed - list all completed rides
6. Exit
```

## How It Works (Detailed Walkthrough)

### 1. Adding a driver
When a driver is registered (`addDriver`), their ID and `(x, y)` location are read in, and they're inserted into `driverpqueue` — a **linked list that is always kept sorted by distance**, not just appended at the end. Internally this uses an insertion-sort pattern: the new driver is compared against existing nodes and slotted into the correct position, so the list never needs a separate sort pass right after adding someone.

### 2. Adding a customer
When a customer is registered (`addCustomer`), their name, pickup point, and destination are read in and pushed onto `cqueue` — a plain FIFO queue. Immediately afterward, `dq.updateDistances(pickup)` is called, which walks every driver currently in the system and recalculates their Euclidean distance to *this* customer's pickup point, then re-sorts the whole driver list. This keeps the driver list relevant to the newest customer, even before a ride is actually processed.

### 3. Processing a ride
This is the core matching step, and it happens in a fixed sequence inside `processRide()`:

1. **Dequeue the next customer** — `cq.pop()` removes the customer who has been waiting longest (FIFO order), just like a real queue at a taxi stand.
2. **Refresh driver distances** — since other customers or drivers may have been added in the meantime, distances are recalculated one more time specifically against *this* customer's pickup point, guaranteeing the assignment is based on current data rather than stale data from a previous customer.
3. **Dequeue the nearest driver** — `dq.pop()` removes the head of the sorted driver list, which is guaranteed to be the closest driver after the refresh in step 2.
4. **Log the ride** — the customer's name is pushed onto `ridestk`, the completed-rides history stack.
5. **Return the driver to the pool** — the driver is re-inserted into `driverpqueue`, positioned at the customer's pickup location, so they're available to be matched again on the next ride.
6. **Free memory** — the popped customer and driver node objects are deleted, since they're no longer needed once the ride has been logged.

### 4. Viewing state
- `showDrivers()` walks the driver list front to back, printing each driver's ID and current distance — since the list is kept sorted, this doubles as a "closest driver first" leaderboard.
- `showCompleted()` walks the ride-history stack top to bottom, so the most recently completed ride is always printed first.

### 5. The menu loop
`main()` is a simple infinite loop: print the menu, read a choice, and dispatch to the matching `ridebook` method. This continues until the user selects the exit option, at which point the program returns immediately (without explicitly freeing the linked-list memory — see the notes below).

## Build & Run

```bash
g++ -std=c++11 -o ridebook main.cpp
./ridebook
```

(Replace `main.cpp` with whatever filename you saved the source as.)

## Notes / Possible Improvements

- Manual memory management is used throughout (`new`/`delete`); there is no destructor cleanup for `cqueue`, `driverpqueue`, or `ridestk`, so memory is leaked when the program exits — fine for a class exercise, but worth fixing for production use.
- No input validation (e.g., non-numeric input for coordinates) is performed.
- Driver IDs aren't checked for uniqueness.
- Could be extended with fare calculation, driver ratings, or ride cancellation.

## Future Improvements

- **Use Dijkstra's algorithm for driver–customer distance.** The current system uses straight-line (`euclidean`) distance to decide the "nearest" driver, which only makes sense in an open field with no roads. In reality, distance should be measured *along the road network*, where routes can be blocked, one-way, or take an indirect path. Modeling locations as nodes in a graph (intersections) connected by weighted edges (roads) and computing the shortest path between a driver's node and the customer's pickup node with Dijkstra's algorithm would give a much more realistic "nearest driver" match. Dijkstra is the right fit here specifically because road distances are always non-negative — Bellman-Ford would only be needed if some edge weights could be negative, and A* would need a reliable heuristic (like real GPS coordinates) to beat Dijkstra, which isn't available with a plain abstract graph.
- **Fix driver relocation after a ride.** Currently a driver is placed back at the customer's *pickup* point after completing a ride, which isn't realistic — they should be moved to the customer's *destination* instead, since that's where they physically end up.
- **Replace the sorted driver linked list with a binary heap** (`priority_queue`), reducing driver insertion from O(n) to O(log n).
- **Track and display the actual route**, not just total distance, once distances are computed via Dijkstra — useful for showing a driver's path node-by-node.
- **Time-weighted / traffic-aware edges**, recomputed periodically, instead of static road distances.
- **Add destructors** to `cqueue`, `driverpqueue`, and `ridestk` to fix the memory leaks noted above.
- **Input validation and duplicate ID checks** for drivers and customers.
