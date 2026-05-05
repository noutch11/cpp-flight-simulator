/**
 * File: Navigator.cpp
 * Author: Brian Noutchang
 * Date: 04/02/2024
 * Desc: This file contains the definitions for the Navigator class
*/

#include "Navigator.h"

const int NUM_PORTS = 40; //total number of airports to load

// Name: Navigator (string) - Overloaded Constructor
// Desc: Creates a navigator object to manage routes
// Preconditions:  Provided with a filename of airports to load
// Postconditions: m_filename is populated with fileName
Navigator::Navigator(string fileName) {
    m_fileName = fileName;
}

// Name: Navigator (destructor)
// Desc: Deallocates all dynamic aspects of a Navigator
// Preconditions: There is an existing Navigator
// Postconditions: All airports and routes are cleared
Navigator::~Navigator(){
    //deallocate each airport in m_airports starting from last element
    for (int i = (int)m_airports.size() - 1; i >= 0; i--) {
        Airport *currAp = m_airports.at (i); //current airport in iteration
        delete currAp;
        currAp = nullptr;
    }
    //deallocate each route in m_routes starting from last element
    for (int i = (int)m_routes.size() - 1; i >= 0; i--) {
        Route *currRt = m_routes.at (i); //current route in iteration
        delete currRt;
        currRt = nullptr;
    }
    cout << "Routes removed from memory\n";

    //clear m_airports and m_routes
    cout << "Deleting Airports\n";
    cout << "Deleting Routes\n\n";
    m_airports.clear();
    m_routes.clear();

}

// Name: Start
// Desc: Loads the file and calls the main menu
// Preconditions: m_fileName is populated
// Postconditions: All ports are loaded and the main menu runs
void Navigator::Start() {
    ifstream inStream; //used to load the file
    inStream.open(m_fileName);
    //state that the file was successfully loaded
    cout << "Opened File\n";
    inStream.close();

    //call ReadFile then run MainMenu
    ReadFile();
    MainMenu();
}

// Name: ReadFile
// Desc: Reads in a file that has data about each airport
//   including code, name, city, country, degrees north and degrees west.
//   Dynamically allocates airports and stores them in m_airports
//   The vector can hold many airports.
// Preconditions: Valid file name of airports
// Postconditions: Dynamically allocates each airport
//   and enters it into m_airports
void Navigator::ReadFile() {
    ifstream inStream; //used to read from the file
    inStream.open(m_fileName);
    int count = 0; //counter for each loaded airport

    for (int i = 0; i < NUM_PORTS; i++) {
        //vars to be read in
        string code, name, city, country; //airport's code, name, city, and country
        double north, west; //airport's north and west
        string northStr, westStr; //to read the north and west as strings

        /* data file is in the format code, name, city, country, north, west
            so we need to read from the file 6 times per iteration using ',' as delimeter
        */
        getline (inStream, code, ',');
        getline (inStream, name, ',');
        getline (inStream, city, ',');
        getline (inStream, country, ',');
        getline (inStream, northStr, ',');
        getline (inStream, westStr);
        
        //convert from string to double for north and west
        north = stod (northStr);
        west = stod (westStr);

        //create a new airport out of the read data
        Airport *newAp = new Airport (code, name, city, country, north, west);
        //add the airport to the vector
        m_airports.push_back(newAp);

        count++; //increment the counter
    }

    inStream.close();
    cout << "Airports loaded: " << count << endl;
}

// Name: MainMenu
// Desc: Displays the main menu and manages exiting
// Preconditions: Populated m_airports
// Postconditions: Exits when someone chooses 5
void Navigator::MainMenu() {
    int choice; // used to choose a menu entry

    //do while for input validation and reprompting
    do {
        cout << "What would you like to do?:\n";
        cout << "1. Create New Route\n";
        cout << "2. Display Route\n";
        cout << "3. Remove Airport From Route\n";
        cout << "4. Reverse Route\n";
        cout << "5. Exit\n";

        cin >> choice;

        // execute different actions based on menu choice
        // invalid entry will state so
        switch (choice) {
            case 1: InsertNewRoute();
            break;
            case 2: DisplayRoute();
            break;
            case 3: RemoveAirportFromRoute();
            break;
            case 4: ReverseRoute();
            break;
            case 5: //exit
            break;
            default: cout << "Invalid entry\n";
        }

    } while (choice != 5);
}

// Name: ChooseRoute
// Desc: Allows user to choose a specific route to work with
//   by displaying numbered list
// Preconditions: Populated m_routes
// Postconditions: Returns the index of the selected route minus 1
int Navigator::ChooseRoute() {
    int choice; //used to choose a route
    //input validation
    do {
        cout << "What route would you like to use?\n";
        //iterate through the vector of routes
        for (int i = 0; i < (int)m_routes.size(); i++) {
            cout << i+1 << ". " << m_routes.at(i)->GetName() << endl;
        }
        cin >> choice;
    } while (choice < 1 || choice > (int)m_routes.size());

    return choice - 1;
}

// Name: InsertNewRoute
// Desc: Dynamically allocates a new route with the user selecting
//   each airport in the route. Each route can have a minimum of two
//   airports. Will not allow a one airport route.
//   Checks for min of two valid airports (1-40)
//   Route named using Route's UpdateName.
//   For example, Baltimore to Boston
//   Once route is created, inserted into m_routes.
// Preconditions: Populated m_routes
// Postconditions: Inserts a new route into m_routes
void Navigator::InsertNewRoute() {
    //display each available airport
    DisplayAirports();

    int counter = 0; //counter for number of airports added
    int choice; //used to enter a choice

    Route *newRoute = new Route (); //create a new route

    //input validation do while
    do {
        cout << "Enter the number of the airport to add to your Route: (-1 to end)\n";
        cin >> choice;

        // state if choice is out of bounds
        if ((choice < 1 && choice != -1) || choice > (int)m_airports.size())
            cout << "Invalid airport number - Try again\n";
        // don't let user exit before choosing at least two airports
        else if (choice == -1 && counter < ROUTE_MIN)
            cout << "You must add a minimum of two airports.\n";
        // if a valid choice is made, build the route
        else if (choice != -1) {
            Airport *myAp = m_airports.at(choice - 1); //the chosen airport
            //add the chosen airport to the route (UpdateName is called in InsertEnd)
            newRoute->InsertEnd(myAp->GetCode(), myAp->GetName(), myAp->GetCity(), myAp->GetCountry(),
                                myAp->GetNorth(), myAp->GetWest());

            //increment the counter
            counter++;
        }
    } while (choice != -1 || counter < ROUTE_MIN);

    cout << "Done building a new route named " << newRoute->GetName() << endl << endl;
    //add new route to the vector
    m_routes.push_back(newRoute);
}

// Name: DisplayAirports
// Desc: Displays each airport in m_airports
// Preconditions: At least one airport is in m_airports
// Postconditions: Displays all airports.
//  Uses overloaded << provided in Airport.h
void Navigator::DisplayAirports() {
    for (int i = 0; i < (int)m_airports.size(); i++) {
        cout << i+1 << " - " << *m_airports.at(i) << endl;
    }
}

// Name: DisplayRoute
// Desc: Using ChooseRoute, displays a numbered list of all routes.
//    If no routes, indicates that there are no routes to display
//    User selects a route from list to display
//    Displays numbered list of each airport in route
//    Displays total miles of a route using RouteDistance
// Preconditions: Routes has more than one airport
// Postconditions: Displays all airports in a route and
//    the total miles of the route
void Navigator::DisplayRoute() {
    //indicate if no routes in the vector
    if (m_routes.size() < 1)
        cout << "No routes to display\n";
    else {
        //get the user to choose a route
        int choice = ChooseRoute();
        Route *myRt = m_routes.at(choice);
        cout << myRt->GetName() << endl;

        //display the airports in the route
        myRt->DisplayRoute();
        //get the distance of the route
        double dist = RouteDistance (myRt);
        cout << "The total miles of this route is " << dist << " miles\n\n";
    }
}

// Name: RouteDistance
// Desc: Calculates the total distance of a route
//    Goes from airport 1 to airport 2 then airport 2 to airport 3
//    and repeats for length of route.
//    Calculates the distance using CalcDistance (provided)
//    Aggregates the total and returns the total in miles
// Preconditions: Populated route with more than one airport
// Postconditions: Returns the total miles between all airports in a route
double Navigator::RouteDistance(Route* myRt) {
    double distance = 0;
    // iterate from first airport until second-to-last airport
    for (int i = 0; i < myRt->GetSize() - 1; i++) {
        // get the current airport in iteration and the one next to it
        Airport *ap1 = myRt->GetData(i);
        Airport *ap2 = myRt->GetData(i+1);
        
        //calculate distance between this two airports and add to total distance
        distance += CalcDistance (ap1->GetNorth(), ap1->GetWest(), ap2->GetNorth(), ap2->GetWest());
    }

    return distance;
}

// Name: RemoveAirportFromRoute()
// Desc: Using ChooseRoute, displays a numbered list of all routes.
//    User selects one of the routes to remove an airport from.
//    Displays a numbered list of all airports in selected route.
//    User selects airport to remove from list.
//    Each route has a minimum of two airports (will not allow).
//    Removes airport from route if more than two.
//    If first or last airport removed,
//    updates name of route using UpdateName
// Preconditions: Route has more than one airport
// Postconditions: Displays updated route with removed airport
//    and new name
void Navigator::RemoveAirportFromRoute() {
    //indicate if no routes in the vector
    if (m_routes.size() < 1)
        cout << "No routes to remove airports\n";
    else {
        //get user to choose a route (will also be used to choose an airport)
        int choice = ChooseRoute();
        Route *myRt = m_routes.at(choice); //the chosen route

        //return if chosen route only has two airports
        if (myRt->GetSize() == ROUTE_MIN) {
            cout << "Route cannot have less than two airports.\n\n";
            return;
        }

        cout << myRt->GetName() << endl;
        //display the airports in the route
        myRt->DisplayRoute();

        bool invalid; //flag to reprompt for an invalid choice
        //do while for input validation
        do {
            invalid = false; //reset flag

            cout << "Which airport would you like to remove?: ";
            cin >> choice;

            //indicate for invalid entry
            if (choice < 1 || choice > myRt->GetSize()) {
                cout << "Invalid entry\n";
                invalid = true;
            } else {
                string rtName = myRt->GetName(); //get the name of the route before it is updated
                //remove the airport at chosen index (UpdateName is called in RemoveAirport)
                myRt->RemoveAirport(choice - 1);

                //display updated route
                cout << rtName << endl;
                myRt->DisplayRoute();
                cout << "Route named " << myRt->GetName() << " updated\n\n";
            }
        } while (invalid);
    }
}

// Name: ReverseRoute
// Desc: Using ChooseRoute, users chooses route and the route is reversed
//   If no routes in m_routes, indicates no routes available to reverse
//   Updates route name using UpdateName
//   For example, Baltimore to Boston becomes Boston to Baltimore
// Preconditions: Populated m_routes
// Postconditions: Reverses a specific route by reversing the airports
//   in place. Must move airports, cannot just change data in airports.
void Navigator::ReverseRoute() {
    //indicate if no routes in the vector
    if (m_routes.size() < 1)
        cout << "No routes to reverse\n";
    else {
        //ask user to choose a route
        int choice = ChooseRoute();
        Route *myRt = m_routes.at(choice); //the chosen route

        //reverse the route then indicate so with updated name
        myRt->ReverseRoute();
        cout << "Done reversing Route " << myRt->UpdateName() << endl << endl;
    }
}