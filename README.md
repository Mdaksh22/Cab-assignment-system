# Ride Booking System (C++)

A console-based ride-booking simulator written in C++. It manages customers, drivers, and completed rides using custom linked-list data structures (no STL containers).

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

## How a Ride Is Processed

1. The next customer is popped from the front of the queue.
2. Driver distances are recalculated relative to that customer's pickup point.
3. The nearest driver is popped from the sorted driver list and assigned.
4. The ride is pushed onto the completed-rides stack.
5. The driver is re-inserted into the driver list, now positioned at the customer's pickup point (ready for the next ride).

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
