# C++ Flight Navigation Simulator

A technical demonstration of a **custom Linked List implementation** used to manage and calculate complex international flight routes.

## Key Engineering Features
* **Custom Linked List Engine:** Developed a manual linked list (`Route`) to manage airport sequences, demonstrating proficiency in pointer manipulation and dynamic memory management without using standard library containers.
* **Algorithmic Route Reversal:** Implemented an in-place reversal algorithm that re-links pointers to flip flight paths, a core data structures challenge.
* **Global Distance Engine:** Engineered a calculation system that uses geographic coordinates (Latitude/Longitude) to determine the exact mileage between international airports.
* **Dynamic Data Parsing:** Features a robust File I/O system that processes CSV-formatted airport data, dynamically allocating nodes for a global "Navigator" master list.

## Technical Engineering Highlights
* **Pointer Management:** Strictly managed `m_head` and `m_tail` pointers to maintain $O(1)$ insertions at the end of routes and efficient list traversals.
* **Trigonometric Logic:** Leveraged the Haversine-style formula for distance calculations, ensuring high-precision results across the Earth's radius.
* **Deep Memory Management:** Engineered custom destructors to ensure every dynamically allocated `Airport` node is properly deallocated, passing full Valgrind memory leak tests.
* **Operator Overloading:** Utilized friend functions and overloaded `<<` operators to provide clean, standardized output for complex objects.

## Project Structure
* **`Route.h / .cpp`**: The core Linked List implementation handling node insertion, removal, and reversal.
* **`Airport.h / .cpp`**: Defines the data node, encapsulating geographic and identifier data.
* **`Navigator.h / .cpp`**: The primary engine managing the user interface, file parsing, and distance aggregation.
* **`proj3.cpp`**: The entry point that initializes the Navigator system.

***

**Note:** This project was developed as part of the **CMSC 202: Computer Science II** curriculum at **UMBC**. While the core engine and data structures were independently developed, the initial project architecture and data files were provided as part of the coursework.
