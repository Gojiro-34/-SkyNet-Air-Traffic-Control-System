# ✈️ SkyNet — Air Traffic Control System

A console-based Air Traffic Control (ATC) simulation system built in **C++** as a Data Structures course project. SkyNet manages real-time flight tracking, airspace routing, emergency handling, and landing queues using core data structures implemented from scratch.

---

## 👥 Team Members

| Student ID | Name |
|------------|------|
| 24F-3040   | Mohammad Ahmed |
| 24F-3070   | Mohammad Ibrahim Asif |
| 24F-3025   | Huzaifa Imran |

---

## 🗂️ Project Structure

```
SkyNetProject/
├── Aircraft.h / Aircraft.cpp       # Aircraft data model
├── ATCSystem.h / ATCSystem.cpp     # Core ATC system logic
├── AVLTree.h / AVLTree.cpp         # AVL Tree — flight log storage
├── Graph.h / Graph.cpp             # Graph — airspace & route network
├── HashTable.h / HashTable.cpp     # Hash Table — flight registry
├── MinHeap.h / MinHeap.cpp         # Min Heap — priority landing queue
├── Radar.h / Radar.cpp             # Radar — real-time visualization
└── main.cpp                        # Entry point & menu system
```

---

## 🧠 Data Structures Used

| Structure | Purpose |
|-----------|---------|
| **Graph** | Models airports and waypoints as nodes; flight corridors as weighted edges. Used for route-finding (shortest/safe path). |
| **Min Heap** | Manages the landing queue by flight priority — critical and low-fuel flights land first. |
| **Hash Table** | Stores and retrieves flight records by Flight ID in O(1) average time. |
| **AVL Tree** | Maintains a balanced, ordered flight log for historical data and in-order traversal. |

---

## ⚙️ Features

### 🛫 Airspace Management
- Add airports and waypoints with grid coordinates
- Connect nodes via flight corridors (weighted edges)
- Remove nodes from the airspace graph
- Display the full airspace network

### 🛬 Flight Management
- Register new flights with ID, model, fuel level, origin, destination, and priority
- Declare flight emergencies (bumps flight to top of landing queue)
- Process landings in priority order
- Search for any flight by ID
- Find the safest route for a flight through the airspace graph

### 📡 Monitoring & Visualization
- Real-time **Radar display** showing all active aircraft on a 20×20 grid
- **Flight log** with historical records of all flights
- Airspace network display

### 💾 System Operations
- Save the entire ATC system state to a file
- Load a previously saved state to resume operations

---

## 🚀 Getting Started

### Prerequisites
- A C++ compiler (g++ recommended)
- Compatible with Windows, Linux, and macOS

### Compile

```bash
g++ -o skynet main.cpp ATCSystem.cpp Aircraft.cpp AVLTree.cpp Graph.cpp HashTable.cpp MinHeap.cpp Radar.cpp
```

### Run

```bash
./skynet        # Linux / macOS
skynet.exe      # Windows
```

---

## 🗺️ Default Airspace

The system initializes with a pre-configured airspace:

- **Airports:** JFK, LHR, DXB, HND
- **Waypoints:** WP1, WP2, WP3, WP4
- Pre-configured flight corridors connecting all nodes

---

## 🚨 Flight Priority Levels

| Priority | Level | Description |
|----------|-------|-------------|
| 1 | CRITICAL | Emergency / Hijack |
| 2 | HIGH | Low Fuel |
| 3 | MEDIUM | Commercial Flight |
| 4 | LOW | Cargo / Private |

Lower number = lands first.

---

## 📌 Course Info

**Subject:** Data Structures  
**Institution:** FAST-NUCES, Chiniot-Faisalabad Campus
