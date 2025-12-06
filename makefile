# Zach Basler
# PSU ID: 977543055
# CS-302-001
# 11/10/2025
# Makefile for Assignment #3

CC=g++
FLAGS=-std=c++11 -g -Wall
OBJS=main.o Racer.o Tree.o RaceManager.o
DEPS=Racer.h Tree.h RaceManager.h

%.o: %.cpp $(DEPS)
	$(CC) -c -o $@ $< $(FLAGS)

race: $(OBJS)
	$(CC) -o $@ $^ $(FLAGS)

clean:
	rm -f *.o race
