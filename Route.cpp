/*
 * File: Route.cpp
 * Author: Brian Noutchang
 * Date: 04/02/2024
 * Desc: This file contains the definition for the Route class
        A route is a linked list that uses airports as nodes
*/

#include "Route.h"

// Name: Route() - Default Constructor
// Desc: Used to build a new Route (linked list) make up of airports
// Preconditions: None
// Postconditions: Creates a new Route where m_head and m_tail
//   point to nullptr and size = 0
Route::Route() {
    m_name = "Test";
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
}

// Name: SetName(string)
// Desc: Sets the name of the route (usually first
//   airport to last airport)
// Preconditions: None
// Postconditions: Sets name of route
void Route::SetName(string name) {
    m_name = name;
}

// Name: ~Route() - Destructor
// Desc: Used to destruct a strand of Route
// Preconditions: There is an existing Route strand with at least
//   one airport
// Postconditions: Route is deallocated (including all
//   dynamically allocated airports) to have no memory leaks!
Route::~Route() {
    Airport *curr = m_head; //current node in iteration
    
    //iterate through whole list and destruct
    while (curr != nullptr) {
        m_head = curr; //set m_head to current node in iteration
        curr = curr->GetNext(); //move to next node
        delete m_head; //delete m_head
    }

    //reset the member variables
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
}

// Name: InsertEnd (string, string, double double)
// Desc: Creates a new airport using the data passed to it.
//   Inserts the new airport at the end of the route
// Preconditions: Takes in a Airport
//                Requires a Route
// Postconditions: Adds the new airport to the end of a route
void Route::InsertEnd(string code, string name, string city, string country, double north, double west) {
    Airport *ap = new Airport (code, name, city, country, north, west); //create a new airport from the given data

    //special case if route is empty, set both head and tail to point to the new airport
    if (m_size == 0) {
        m_head = ap;
        m_tail = ap;
    } else {
        //set the new airport as the new tail
        m_tail->SetNext (ap);
        m_tail = ap;
    }

    //increment size and update route name
    m_size++;
    UpdateName();
}

// Name: RemoveAirport(int index)
// Desc: Removes a airport from the route at the index provided
//   Hint: Special cases (first airport, last airport, middle airport)
// Preconditions: Index must be less than the size of the route
//   Cannot make route less than two airports. If the route has
//   two or fewer airports, fails.
// Postconditions: Name may be updated. Size is reduced.
//   Route has one less airport.
void Route::RemoveAirport(int airport) {
    //only remove if index is in bounds and there are more than two airports
    if (airport < m_size && m_size > 2) {
        //special case: first airport
        if (airport == 0)
        {
            Airport *temp = m_head; //temp pointer to store m_head then delete it
            m_head = m_head->GetNext();
            delete temp;
            temp = nullptr;
        }
        //special case: last airport
        else if (airport == m_size - 1)
        {
            Airport *curr = m_head; //pointer to iterate through list of airports
            //iterate until the node just before the tail
            for (int i = 0; i < airport-1; i++)
                curr = curr->GetNext();
            
            Airport *temp = m_tail; //temp pointer to store m_tail then delete it
            //set current node to become new tail
            curr->SetNext(nullptr);
            m_tail = curr;
            delete temp;
            temp = nullptr;
        }
        //special case: middle airport
        else {
            Airport *curr = m_head; //pointer to iterate through list of airports
            //iterate until the node just before the specified index
            for (int i = 0; i < airport-1; i++)
                curr = curr->GetNext();

            Airport *temp = curr->GetNext(); //temp pointer to store chosen airport then delete it
            //current node's m_next will take over the deleted node's m_next
            curr->SetNext (temp->GetNext());
            delete temp;
            temp = nullptr;
        }

        //decrement size and update route name
        m_size--;
        UpdateName();
    }
}

// Name: GetName()
// Desc: Returns the name of the route (Usually starting
//  airport to last airport)
//  For example: Baltimore to Boston
// Preconditions: Requires a Route
// Postconditions: Returns m_name;
string Route::GetName() {
    return m_name;
}

// Name: UpdateName()
// Desc: Updates m_name based on the name of the first airport
//   in the route and the last airport in the route
//       For example: Baltimore to Boston
// Preconditions: Requires a Route with at least two airports
// Postconditions: Returns m_name;
string Route::UpdateName() {
    SetName(m_head->GetName() + " to " + m_tail->GetName());
    return m_name;
}

// Name: GetSize()
// Desc: Returns the number of airports in a route
// Preconditions: Requires a Route
// Postconditions: Returns m_size;
int Route::GetSize() {
    return m_size;
}

// Name: ReverseRoute
// Desc: Reverses a route
// Preconditions: Reverses the Route
// Postconditions: Route is reversed in place; nothing returned
void Route::ReverseRoute() {
    Airport *curr = m_head; //current route in iteration
    Airport *next = nullptr; //next route in iteration
    Airport *prev = nullptr; //previous route in iteration;

    //iterate until end of the list
    while (curr != nullptr) {
        next = curr->GetNext();
        curr->SetNext (prev);

        //move pointers
        prev = curr;
        curr = next;
    }

    //update m_head and m_tail after reversing
    Airport *temp = m_head;
    m_head = m_tail;
    m_tail = temp;
}

// Name: GetData (int)
// Desc: Returns an airport at a specific index
// Preconditions: Requires a Route
// Postconditions: Returns the airport from specific item
Airport* Route::GetData(int index) {
    Airport *curr = m_head; //current point in iteration
    //iterate until specified index
    for (int i = 0; i < index; i++)
        curr = curr->GetNext();

    return curr;
}

// Name: DisplayRoute
// Desc: Displays all of the airports in a route
// Preconditions: Requires a Route
// Postconditions: Displays all of the airports in a route
// Formatted: Baltimore, Maryland (N39.209 W76.517)
void Route::DisplayRoute() {
    int counter = 1;
    Airport *curr = m_head; //current point in iteration
    //iterate until end of the list
    while (curr != nullptr) {
        cout << "- " << counter << ". " << *curr << " (N" << curr->GetNorth() << " W" << curr->GetWest() << ")" << endl;
        curr = curr->GetNext();
        counter++;
    }
}