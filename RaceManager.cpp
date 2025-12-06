/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/10/2025
 zbasler@pdx.edu
 RaceManager.cpp
 Assignment #3
 Purpose: Implementation of RaceManager driver class for managing the race
*/

#include "Tree.h"
#include <iostream>

using namespace std;

/*
Function: RaceManager (constructor)
Purpose: Initializes the race manager
Input: None
Output: None
*/
RaceManager::RaceManager() : winner(nullptr) {}

/*
Function: ~RaceManager (destructor)
Purpose: Cleans up the race manager
Input: None
Output: None
*/
RaceManager::~RaceManager()
{
    // Tree destructor handles cleanup
}

/*
Function: run
Purpose: Main menu loop for the race manager
Input: None
Output: None
*/
void RaceManager::run()
{
    int choice = 0;

    cout << "THANKSGIVING RACE" << endl;

    while (choice != 6)
    {
        display_menu();
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(100, '\n');

        try
        {
            if (choice == 1)
            {
                register_racer_menu();
            }
            else if (choice == 2)
            {
                display_racers();
            }
            else if (choice == 3)
            {
                remove_racer_menu();
            }
            else if (choice == 4)
            {
               int laps;
               cout << "How many laps? ";
               cin >> laps;
               run_race(laps);
            }
            else if (choice == 5)
            {
              announce_winner();
            }
            else if (choice == 6)
            {
                cleanup();
                cout << "Thanks for racing!" << endl;
            }
            else
            {
                cout << "Invalid choice!" << endl;
            }
        }
        catch (const exception& e)
        {
            cerr << "Error: " << e.what() << endl;
        }

        cout << endl;
    }
}

/*
Function: display_menu
Purpose: Displays the main menu options
Input: None
Output: None
*/
void RaceManager::display_menu()
{
    cout << "\nMENU" << endl;
    cout << "1. Register Racer" << endl;
    cout << "2. Display All Racers" << endl;
    cout << "3. Remove Racer" << endl;
    cout << "4. Run Race" << endl;
    cout << "5. Announce Winner" << endl;
    cout << "6. Exit" << endl;
}

/*
Function: register_racer_menu
Purpose: Handles the racer registration submenu
Input: None
Output: None
*/
void RaceManager::register_racer_menu()
{
    cout << "\nRegister Racer:" << endl;
    cout << "1. Monster\n2. Dog\n3. Kid" << endl;
    cout << "Choose type: ";
    int type;
    cin >> type;
    cin.ignore(100, '\n');

    string name;
    cout << "Enter name: ";
    getline(cin, name);

    if (type == 1)
    {
        string monster_type;
        cout << "Enter monster type (Werewolf/Vampire/Demon/etc): ";
        getline(cin, monster_type);
        register_racer(new Monster(name, monster_type));
    }
    else if (type == 2)
    {
        string breed;
        cout << "Enter breed: ";
        getline(cin, breed);
        register_racer(new Dog(name, breed));
    }
    else if (type == 3)
    {
        int age;
        cout << "Enter age: ";
        cin >> age;
        register_racer(new Kid(name, age));
    }
    else
    {
        cout << "Invalid type!" << endl;
    }
}

/*
Function: register_racer
Purpose: Registers a racer for the race by inserting into tree
Input: racer
Output: None
*/
void RaceManager::register_racer(Racer* racer)
{
    try
    {
        race_tree.insert(racer);
        cout << racer->get_name() << " registered successfully!" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Registration failed: " << e.what() << endl;
        throw;
    }
}

/*
Function: display_racers
Purpose: Displays all registered racers in alphabetical order
Input: None
Output: None
*/
void RaceManager::display_racers() const
{
    cout << "\nREGISTERED RACERS (Alphabetical)" << endl;
    race_tree.display();
}

/*
Function: run_race
Purpose: Runs the race for specified number of laps
Input: num_laps
Output: None
*/
void RaceManager::run_race(int num_laps)
{
    cout << "\nTHE RACE BEGINS!" << endl;
    cout << "Racing for " << num_laps << " laps!\n" << endl;

    for (int lap = 1; lap <= num_laps; lap++)
    {
        cout << "LAP " << lap << endl;

        race_lap_recursive(race_tree.get_root());
        cout << "\nCurrent Standings:" << endl;
        race_tree.display();
        cout << endl;
    }
    cout << "RACE COMPLETE!" << endl;
}

/*
Function: race_lap_recursive
Purpose: Recursively traverses tree and calls move() on each racer
         Also uses RTTI to check for monsters and make them roar
Input: current
Output: None
*/
void RaceManager::race_lap_recursive(Node* current)
{
    if (!current)
    {
        return;
    }
    race_lap_recursive(current->get_left());
    current->get_racer()->move();

    // RTTI
    Monster* monster = dynamic_cast<Monster*>(current->get_racer());
    if (monster)
    {
        // 40% chance for monster to roar during this lap
        if (rand() % 100 < 40)
        {
            monster->scare_nearby_racers();
        }
    }
    race_lap_recursive(current->get_right());
}

/*
Function: find_and_set_winner
Purpose: Finds the racer with the most distance and sets as winner
Input: None
Output: None
*/
void RaceManager::find_and_set_winner()
{
    try
    {
        winner = find_winner_recursive(race_tree.get_root(), nullptr);
        if (!winner)
        {
            throw runtime_error("No racers found in tree!");
        }
    }
    catch (const exception& e)
    {
        cerr << "Error finding winner: " << e.what() << endl;
        winner = nullptr;
    }
}

/*
Function: find_winner_recursive
Purpose: Recursively finds the racer with maximum distance
Input: current, current_winner
Output: Returns pointer to Racer with most distance
*/
Racer* RaceManager::find_winner_recursive(Node* current, Racer* current_winner) const
{
    if (!current)
    {
        return current_winner;
    }

    current_winner = find_winner_recursive(current->get_left(), current_winner);

    if (!current_winner)
    {
        current_winner = current->get_racer();
    }
    else if (current->get_racer()->is_ahead_of(*current_winner))
    {
        current_winner = current->get_racer();
    }

    current_winner = find_winner_recursive(current->get_right(), current_winner);

    return current_winner;
}

/*
Function: announce_winner
Purpose: Announces and displays the race winner
Input: None
Output: None
*/
void RaceManager::announce_winner()
{
    find_and_set_winner();

    if (!winner)
    {
        cout << "No winner could be determined!" << endl;
        return;
    }

    cout << "\nTHE WINNER IS: " << winner->get_name() << endl;
    winner->display_status();
}

/*
Function: cleanup
Purpose: Removes all racers from the tree and cleans up memory
Input: None
Output: None
*/
void RaceManager::cleanup()
{
    cout << "\nCleanup" << endl;
    int removed = race_tree.remove_all();
    winner = nullptr;
    cout << "Removed " << removed << " racers from tree!" << endl;
}

/*
Function: remove_racer
Purpose: Calls the remove function and removing by name
Input: None
Output: Racer removed, or exception
*/
void RaceManager::remove_racer_menu()
{
    string name;
    cout << "Enter racer name to remove: ";
    getline(cin, name);

    try
    {
        race_tree.remove(name);
        cout << name << " has been removed from the race!" << endl;
    }
    catch (const exception& e)
    {
        cerr << "Removal failed: " << e.what() << endl;
    }
}
