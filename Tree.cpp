/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/10/2025
 zbasler@pdx.edu
 Tree.cpp
 Assignment #3
 Purpose: Implementation of Binary Search Tree for storing racers
*/

#include "Tree.h"
#include <iostream>

using namespace std;

/*
Function: Node (default constructor)
Purpose: Initializes a Node with null values
Input: None
Output: None
*/
Node::Node() : racer(nullptr), left(nullptr), right(nullptr) {}

/*
Function: Node (parameterized constructor)
Purpose: Initializes a Node with a racer pointer
Input: racer_ptr
Output: None
*/
Node::Node(Racer* racer_ptr) : racer(racer_ptr), left(nullptr), right(nullptr) {}

/*
Function: ~Node (destructor)
Purpose: Deletes the racer object stored in the node
Input: None
Output: None
*/
Node::~Node()
{
    delete racer;
}

/*
Function: get_racer
Purpose: Returns pointer to the racer stored in this node
Input: None
Output: Returns Racer pointer
*/
Racer* Node::get_racer() const
{
    return racer;
}

/*
Function: get_left
Purpose: Returns pointer to left child node
Input: None
Output: Returns Node pointer
*/
Node* Node::get_left() const
{
    return left;
}

/*
Function: get_right
Purpose: Returns pointer to right child node
Input: None
Output: Returns Node pointer
*/
Node* Node::get_right() const
{
    return right;
}

/*
Function: set_racer
Purpose: Sets the racer pointer for this node
Input: racer_ptr
Output: None
*/
void Node::set_racer(Racer* racer_ptr)
{
    racer = racer_ptr;
}

/*
Function: set_left
Purpose: Sets the left child pointer
Input: left_ptr
Output: None
*/
void Node::set_left(Node* left_ptr)
{
    left = left_ptr;
}

/*
Function: set_right
Purpose: Sets the right child pointer
Input: right_ptr
Output: None
*/
void Node::set_right(Node* right_ptr)
{
    right = right_ptr;
}

/*
Function: Tree (constructor)
Purpose: Initializes an empty tree
Input: None
Output: None
*/
Tree::Tree() : root(nullptr) {}

/*
Function: ~Tree (destructor)
Purpose: Removes all nodes from the tree
Input: None
Output: None
*/
Tree::~Tree()
{
    remove_all();
}

/*
Function: insert
Purpose: Inserts a new racer into the tree
Input: racer_ptr
Output: Returns true on success, false on failure
*/
bool Tree::insert(Racer* racer_ptr)
{
    if (!racer_ptr)
    {
        throw invalid_argument("Cannot insert null racer");
    }

    try
    {
        root = insert_recursive(root, racer_ptr);
        return true;
    }

    catch (const exception& e)
    {
        delete racer_ptr;
        throw;
    }
}

/*
Function: insert_recursive
Purpose: Recursively inserts a racer into the BST by name
Input: current, racer_ptr
Output: Returns pointer to the root of subtree
*/
Node* Tree::insert_recursive(Node* current, Racer* racer_ptr)
{
    // Base case
    if (!current)
    {
        return new Node(racer_ptr);
    }

    string new_name = racer_ptr->get_name();
    string current_name = current->get_racer()->get_name();

    if (new_name < current_name)
    {
        current->set_left(insert_recursive(current->get_left(), racer_ptr));
    }

    else if (new_name > current_name)
    {
        current->set_right(insert_recursive(current->get_right(), racer_ptr));
    }

    else
    {
        throw runtime_error("Duplicate racer name: " + new_name);
    }

    return current;
}

/*
Function: display
Purpose: Displays all racers in the tree in alphabetical order
Input: None
Output: Returns the number of racers displayed
*/
int Tree::display() const
{
    if (!root)
    {
        cout << "No racers registered!" << endl;
        return 0;
    }

    return display_recursive(root);
}

/*
Function: display_recursive
Purpose: Recursively displays racers using in-order traversal
Input: current
Output: Returns the count of racers displayed
*/
int Tree::display_recursive(Node* current) const
{
    if (!current)
    {
        return 0;
    }

    int count = 0;
    count += display_recursive(current->get_left());
    current->get_racer()->display_status();
    count++;
    count += display_recursive(current->get_right());

    return count;
}

/*
Function: remove
Purpose: Removes a racer from the tree by name
Input: name
Output: Returns true on success (throws exception if not found)
*/
bool Tree::remove(const string& name)
{
    if (!root)
    {
        throw runtime_error("Cannot remove from empty tree");
    }

    root = remove_recursive(root, name);
    return true;
}

/*
Function: remove_recursive
Purpose: Recursively removes a racer from the BST
Input: current, name
Output: Returns pointer to the root of subtree
*/
Node* Tree::remove_recursive(Node* current, const string& name)
{
    if (!current)
    {
        throw runtime_error("Racer not found: " + name);
    }

    string current_name = current->get_racer()->get_name();

    if (name < current_name)
    {
        current->set_left(remove_recursive(current->get_left(), name));
    }
    else if (name > current_name)
    {
        current->set_right(remove_recursive(current->get_right(), name));
    }
    else
    {
        // Found the node to remove

        // Case 1: No children
        if (!current->get_left() && !current->get_right())
        {
            delete current;
            return nullptr;
        }
        // Case 2: One child (right)
        else if (!current->get_left())
        {
            Node* temp = current->get_right();
            delete current;
            return temp;
        }
        // Case 3: One child (left)
        else if (!current->get_right())
        {
            Node* temp = current->get_left();
            delete current;
            return temp;
        }
        // Case 4: Two children
        else
        {
            Node* min_node = find_min(current->get_right());

            Racer* temp_racer = current->get_racer();
            current->set_racer(min_node->get_racer());
            min_node->set_racer(temp_racer);

            current->set_right(remove_recursive(current->get_right(), min_node->get_racer()->get_name()));
        }
    }

    return current;
}

/*
Function: find_min
Purpose: Finds the node with minimum value (leftmost node)
Input: current
Output: Returns pointer to node with minimum value
*/
Node* Tree::find_min(Node* current)
{
    if (!current)
    {
        return nullptr;
    }

    if (!current->get_left())
    {
        return current;
    }

    return find_min(current->get_left());
}

/*
Function: remove_all
Purpose: Removes all nodes from the tree
Input: None
Output: Returns the number of nodes removed
*/
int Tree::remove_all()
{
    return remove_all_recursive(root);
}

/*
Function: remove_all_recursive
Purpose: Recursively removes all nodes using post-order traversal
Input: current
Output: Returns the count of nodes removed
*/
int Tree::remove_all_recursive(Node*& current)
{
    if (!current)
    {
        return 0;
    }

    Node* left_child = current->get_left();
    Node* right_child = current->get_right();

    int count = 0;
    count += remove_all_recursive(left_child);
    count += remove_all_recursive(right_child);

    delete current;
    current = nullptr;
    count++;

    return count;
}

/*
Function: get_root
Purpose: Returns pointer to root node for external traversal
Input: None
Output: Returns pointer to root Node
*/
Node* Tree::get_root() const
{
    return root;
}

