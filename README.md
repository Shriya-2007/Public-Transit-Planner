# Public Transit Planner — Dijkstra’s Algorithm in C

## 📌 Overview
This project implements a **Public Transit Planner** using **Dijkstra’s shortest path algorithm** and graph theory in C.  
It models an urban transit network as a weighted directed graph and computes optimal routes between stops, considering travel times, walking connections, and transfer penalties.  
The system demonstrates how fundamental data structures and algorithms can power real-world navigation tools similar to Google Maps or Citymapper.

---

## 🚀 Features
- Models transit networks as weighted directed graphs
- Parses GTFS-formatted CSV data for stops and trips
- Implements a custom binary min-heap priority queue
- Applies Dijkstra’s algorithm with lazy deletion
- Adds walking connections using the Haversine formula
- Applies transfer penalties for realistic route recommendations
- CLI interface for user queries and route display

---

## 🛠 Tech Stack
- **Language:** C (GCC/MinGW)  
- **Data Format:** GTFS CSV  
- **Core Modules:**  
  - `graph.c` → adjacency list graph  
  - `heap.c` → binary min-heap priority queue  
  - `dijkstra.c` → shortest path computation  
  - `geo.c` → Haversine distance calculation  
  - `gtfs_parser.c` → CSV parsing  
  - `main.c` → CLI interface  

---

## 📑 Data Structures
- **Adjacency List** → store outgoing edges per stop  
- **Binary Min-Heap** → priority queue for Dijkstra  
- **dist[] Array** → best known distance to each stop  
- **prev[] Array** → path reconstruction  
- **Linked List** → edge chains per stop  

---

## 📊 Complexity Analysis
- Graph Construction: `O(V + E)`  
- Walking Edge Addition: `O(V^2)`  
- Dijkstra’s Algorithm: `O((V + E) log V)`  
- Path Reconstruction: `O(V)`  

---

## 📂 Example GTFS Data
**Stops:** New Delhi Railway Station, Connaught Place, India Gate, Kashmere Gate, Rajiv Chowk, Chandni Chowk, Lajpat Nagar, Hauz Khas, Dwarka Sector 21, Noida Sector 18, Saket, Rohini East, Janakpuri West, Vaishali, IGI Airport T3.  

**Trips:** Yellow Line, Blue Line, Airport Express, Circular Route, Red Line, Blue Line East, South Delhi Route.  

---

## 📊 Output
- Computes shortest routes across a 15-stop network  
- Correctly applies walking connections and transfer penalties  
- CLI displays reconstructed path with total journey time  

---

## ⚡ Challenges Faced
- PowerShell blocking `.exe` execution → solved with `.\transit.exe`  
- Unicode rendering issues → replaced with ASCII characters  
- `M_PI` undefined in MinGW → fixed with `_USE_MATH_DEFINES`  
- Makefile incompatibility on Windows → replaced with `del` command  
- Stale heap entries → solved with lazy deletion  
- CSV parsing errors → fixed with `%63[^,]` format specifier  

---

## 🔮 Future Enhancements
- Schedule-aware routing with timetables  
- Multi-criteria optimization (fastest vs fewest transfers)  
- Integration with live GTFS feeds  
- Web interface with interactive maps  
- Real-time delay handling via GTFS-Realtime  

---

## 📌 Conclusion
This project demonstrates how **graph theory and algorithms** can be applied to real-world transit planning.  
By building all components from scratch — adjacency list graph, binary min-heap, GTFS parser, Haversine calculator, and CLI — the project highlights the power of algorithm design in systems programming and transportation informatics.

---

## 👩‍💻 Author
**Shriya Srivastava**  
Course: Design and Analysis of Algorithms (23CSE211)  
Amrita Vishwa Vidyapeetham, Nagercoil Campus  

---

## 📎 References
- Dijkstra, E. W. (1959). *A note on two problems in connexion with graphs*. Numerische Mathematik.  
- Cormen, T. H. et al. (2009). *Introduction to Algorithms*. MIT Press.  
- Google Developers. (2023). *GTFS Reference*.  
- Kernighan, B. W., & Ritchie, D. M. (1988). *The C Programming Language*.  
- Delhi Metro Rail Corporation. (2024). *DMRC Network Map*.  

---
