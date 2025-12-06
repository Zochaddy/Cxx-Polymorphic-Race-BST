/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/10/2025
 zbasler@pdx.edu
 Racer.cpp
 Assignment #3
 Purpose: This file implements the Racer class hierarchy for a virtual race
          simulation. It demonstrates dynamic binding through three derived
          classes (Monster, Dog, Kid)
*/

#include "Racer.h"
#include <cstdlib>
#include <ctime>

/*
Function: Racer (default constructor)
Purpose: Initializes a Racer object with default values
Input: None
Output: None
*/
Racer::Racer() : name(""), distance_covered(0.0) {}

/*
Function: Racer (parameterized constructor)
Purpose: Initializes a Racer object with a given name
Input: racer_name
Output: None
*/
Racer::Racer(const string& racer_name): name(racer_name), distance_covered(0.0) {}

/*
Function: ~Racer (destructor)
Purpose: Virtual destructor
Input: None
Output: None
*/
Racer::~Racer() {}

/*
Function: is_ahead_of
Purpose: Compares this racer's position with another racer
Input: other
Output: Returns true if this racer is ahead, false otherwise
*/
bool Racer::is_ahead_of(const Racer& other) const
{
    return distance_covered > other.distance_covered;
}

/*
Function: reset_position
Purpose: Resets the racer's position to the starting line
Input: None
Output: Returns true on success
*/
bool Racer::reset_position()
{
    distance_covered = 0.0;
    return true;
}

string Racer::get_name() const
{
    return name;
}

/*
Function: Monster (default constructor)
Purpose: Initializes a Monster object with default values
Input: None
Output: None
*/
Monster::Monster() : Racer(), monster_type(""), nap_count(0) {}

/*
Function: Monster (parameterized constructor)
Purpose: Initializes a Monster object with name and type
Input: monster_name, type
Output: None
*/
Monster::Monster(const string& monster_name, const string& type): Racer(monster_name), monster_type(type), nap_count(0) {}

/*
Function: ~Monster (destructor)
Purpose: Deletes monsters
Input: None
Output: None
*/
Monster::~Monster() {}

/*
Function: move
Purpose: Moves the monster forward by jumping with random distance
Input: None
Output: Returns the distance moved this turn
*/
double Monster::move()
{
    double jump_distance = 10.0 + (rand() % 11);  // Random distance
    distance_covered += jump_distance;

    // 30% chance to need a nap after moving
    if(rand() % 100 < 30)
    {
        take_break();
    }

    return jump_distance;
}

/*
Function: take_break
Purpose: Monster takes a break by napping, loses random distance as penalty
Input: None
Output: Returns total number of naps taken
*/
int Monster::take_break()
{
    nap_count++;
    double distance_lost = 3.0 + (rand() % 5);  // Lose some distance
    distance_covered -= distance_lost;
    if(distance_covered < 0.0) distance_covered = 0.0;

    cout << name << " the " << monster_type << " takes a nap and loses " << distance_lost << " meters" << endl;

    return nap_count;
}

/*
Function: display_status
Purpose: Displays the current status of the monster including distance and naps
Input: None
Output: Returns 0 on success
*/
int Monster::display_status() const
{
    cout << "Monster " << name << " (" << monster_type << "): " << distance_covered << "m, Naps: " << nap_count << endl;
    return 0;
}

/*
Function: scare_nearby_racers
Purpose: Special Monster-only ability
Input: radius
Output: radius scared
*/
int Monster::scare_nearby_racers()
{
    int radius = 5 + (rand() % 16);  // Random radius 5-20 meters
    cout << name << " roars and scares all racers within " << radius << " meters!" << endl;
    return radius;
}
/*
Function: Dog (default constructor)
Purpose: Initializes a Dog object with default values
Input: None
Output: None
*/
Dog::Dog() : Racer(), breed(""), sniff_count(0) {}

/*
Function: Dog (parameterized constructor)
Purpose: Initializes a Dog object with name and breed
Input: dog_name, dog_breed
Output: None
*/
Dog::Dog(const string& dog_name, const string& dog_breed): Racer(dog_name), breed(dog_breed), sniff_count(0) {}

/*
Function: ~Dog (destructor)
Purpose: deletes dogs
Input: None
Output: None
*/
Dog::~Dog() {}

/*
Function: move
Purpose: Moves the dog forward by running with random distance
Input: None
Output: Returns the distance moved this turn
*/
double Dog::move()
{
    double run_distance = 15.0 + (rand() % 11);  // Random distance
    distance_covered += run_distance;

    // 25% chance to stop and sniff after moving
    if(rand() % 100 < 25)
    {
        take_break();
    }

    return run_distance;
}

/*
Function: take_break
Purpose: Dog takes a break by sniffing around, loses random distance as penalty
Input: None
Output: Returns total number of sniff breaks taken
*/
int Dog::take_break()
{
    sniff_count++;
    double distance_lost = 2.0 + (rand() % 4);  // Lose distance
    distance_covered -= distance_lost;

    if(distance_covered < 0.0) distance_covered = 0.0;

    cout << name << " the " << breed << " stops to sniff and loses " << distance_lost << " meters..." << endl;
    return sniff_count;
}

/*
Function: display_status
Purpose: Displays the current status of the dog including distance and sniff breaks
Input: None
Output: Returns 0 on success
*/
int Dog::display_status() const
{
    cout << "Dog " << name << " (" << breed << "): " << distance_covered << "m, Sniff breaks: " << sniff_count << endl;
    return 0;
}

/*
Function: Kid (default constructor)
Purpose: Initializes a Kid object with default values
Input: None
Output: None
*/
Kid::Kid() : Racer(), age(0), pit_stops(0) {}

/*
Function: Kid (parameterized constructor)
Purpose: Initializes a Kid object with name and age
Input: kid_name, kid_age
Output: None
*/
Kid::Kid(const string& kid_name, int kid_age): Racer(kid_name), age(kid_age), pit_stops(0) {}

/*
Function: ~Kid (destructor)
Purpose: deletes kids
Input: None
Output: None
*/
Kid::~Kid() {}

/*
Function: move
Purpose: Moves the kid forward by running with random distance, base speed increases with age
Input: None
Output: Returns the distance moved this turn (double)
*/
double Kid::move()
{
    double base_speed = 8.0 + (age * 0.5);
    double run_distance = base_speed + (rand() % 6);  // Random distance
    distance_covered += run_distance;

    // 20% chance to need a pit stop after moving
    if(rand() % 100 < 20)
    {
        take_break();
    }

    return run_distance;
}

/*
Function: take_break
Purpose: Kid takes a break at a pit stop, loses random distance as penalty
Input: None
Output: Returns total number of pit stops taken
*/
int Kid::take_break()
{
    pit_stops++;
    double distance_lost = 4.0 + (rand() % 6);  // Lose distance
    distance_covered -= distance_lost;
    if(distance_covered < 0.0) distance_covered = 0.0;

    cout << name << " (age " << age << ") needs a pit stop and loses " << distance_lost << " meters!" << endl;
    return pit_stops;
}

/*
Function: display_status
Purpose: Displays the current status of the kid including distance and pit stops
Input: None
Output: Returns 0 on success
*/
int Kid::display_status() const
{
    cout << "Kid " << name << " (age " << age << "): " << distance_covered << "m, Pit stops: " << pit_stops << endl;
    return 0;
}
