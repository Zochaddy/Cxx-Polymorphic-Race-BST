/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/4/2025
 zbasler@pdx.edu
 Racer.h
 Assignment #3
 Purpose: This file defines the Racer class hierarchy
*/

#ifndef RACER_H
#define RACER_H

#include <string>
#include <iostream>

using namespace std;

//ABC
class Racer
{
public:
    Racer();
    Racer(const string& racer_name);
    virtual ~Racer();

    // Pure virtual functions
    virtual double move() = 0;
    virtual int take_break() = 0;
    virtual int display_status() const = 0;

    // Virtual functions
    virtual bool is_ahead_of(const Racer& other) const;
    virtual bool reset_position();
    virtual string get_name() const;

protected:
    string name;
    double distance_covered;
};

//Monster Class
class Monster : public Racer
{
public:
    Monster();
    Monster(const string& monster_name, const string& type);
    ~Monster();

    double move();
    int take_break();
    int display_status() const;

    //RTTI
    int scare_nearby_racers();

protected:
    string monster_type;
    int nap_count;
};

//Dog Class
class Dog : public Racer
{
public:
    Dog();
    Dog(const string& dog_name, const string& dog_breed);
    ~Dog();

    double move();
    int take_break();
    int display_status() const;

protected:
    string breed;
    int sniff_count;
};

//Kid Class
class Kid : public Racer
{
public:
    Kid();
    Kid(const string& kid_name, int kid_age);
    ~Kid();

    double move();
    int take_break();
    int display_status() const;

protected:
    int age;
    int pit_stops;
};

#endif
