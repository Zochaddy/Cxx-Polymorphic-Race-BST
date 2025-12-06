/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/10/2025
 zbasler@pdx.edu
 Tree.h
 Assignment #3
 Purpose: Binary Search Tree for storing racers organized by name plus race manager class
*/

#ifndef TREE_H
#define TREE_H

#include "Racer.h"
#include <string>
#include <stdexcept>

using namespace std;

// Node class
class Node
{
public:
    Node();
    Node(Racer* racer_ptr);
    ~Node();

    Racer* get_racer() const;
    Node* get_left() const;
    Node* get_right() const;
    void set_racer(Racer* racer_ptr);
    void set_left(Node* left_ptr);
    void set_right(Node* right_ptr);

private:
    Racer* racer;
    Node* left;
    Node* right;
};

// Binary Search Tree class
class Tree
{
public:
    Tree();
    ~Tree();

    bool insert(Racer* racer_ptr);
    bool remove(const string& name);
    int display() const;
    int remove_all();

    Node* get_root() const;

private:
    Node* root;

    Node* insert_recursive(Node* current, Racer* racer_ptr);
    Node* remove_recursive(Node* current, const string& name);
    int display_recursive(Node* current) const;
    int remove_all_recursive(Node*& current);
    Node* find_min(Node* current);
};

// RaceManager class
class RaceManager
{
public:
    RaceManager();
    ~RaceManager();

    void run();

private:
    Tree race_tree;
    Racer* winner;

    void display_menu();
    void register_racer_menu();
    void register_racer(Racer* racer);
    void display_racers() const;
    void run_race(int num_laps);
    void announce_winner();
    void cleanup();
    void remove_racer_menu();

    void race_lap_recursive(Node* current);
    Racer* find_winner_recursive(Node* current, Racer* current_winner) const;
    void find_and_set_winner();
};
#endif
