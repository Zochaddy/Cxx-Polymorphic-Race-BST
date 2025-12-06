/*
 Zach Basler
 PSU ID: 977543055
 CS-302-001
 11/10/2025
 zbasler@pdx.edu
 main.cpp
 Assignment #3
 Purpose: Main driver
*/

#include "Racer.h"
#include "Tree.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(0));

    RaceManager race_manager;
    race_manager.run();

    return 0;
}
