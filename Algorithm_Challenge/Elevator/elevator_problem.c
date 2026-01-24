/****************************************************************************
	[Project] Controls Technical Interview
*****************************************************************************
	[Lead developer] Rachel Harris, rharris at dephy dot com.
	[Contributors] 
*****************************************************************************
	[This file] elevator_problem: Moves an elevator through a building to get 
	people to the correct floor in the least amount of time. 
****************************************************************************
	[Created] 2022-11-07 | rharris | Initial creation
****************************************************************************/

//****************************************************************************
// Include(s)
//****************************************************************************
#include "elevator_problem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//****************************************************************************
// Variable(s)
//****************************************************************************
struct building_s myBuilding;

//****************************************************************************
// Private Function Prototype(s):
//****************************************************************************
static void initBuilding(void);
static int8_t setNextElevatorStop(struct building_s building);
static void moveElevator(struct elevator_s * elevator);
static void stopElevator(struct building_s * building);
static void drawBuilding(struct building_s building, int8_t door_status);
static void drawFloor(struct floor_s floor, int8_t floorNumber, struct elevator_s elevator, int8_t doorStatus);
static void drawElevator(struct elevator_s elevator, int8_t doorStatus);
static void delay(int16_t ms);

// This function finds a floor along the travel direction where a passenger awaits who is also going in the same direction.
static int8_t getIntermediateStoppingFloor(struct building_s building, int8_t direction, int8_t capacity, int8_t next_stop);


//****************************************************************************
// Functions You (the Interviewee) Should Edit:
//****************************************************************************

//Returns the floor the elevator should STOP at next
//To stop at a floor means to open the doors and let passengers on and off. It 
//is possible to pass through a floor without stopping there.
//Note: The output should be a number between 0 and (BUILDING_HEIGHT-1), inclusive

// 1 is up and -1 is down, arbitrarily chosen
int8_t direction = 1;

static int8_t setNextElevatorStop(struct building_s building)
{	
	
	int8_t next_stop;

	// Get some values and arrays for easy access
	int8_t current_floor = building.elevator.currentFloor;
	int8_t *passengers = building.elevator.passengers;

	// we can only go down from the top
	if(current_floor == BUILDING_HEIGHT-1){
		direction = -1;
	}
	
	 // we can only go up from the bottom
	if(current_floor == 0){
		direction = 1;
	}
 
	// Check capacity of the elevator. capacity = 0 when the elevator is full
	int8_t capacity = 0;
	for(int8_t p = 0; p < ELEVATOR_MAX_CAPACITY; p++){
		if(passengers[p] == -1){
			capacity += 1;
		}
	}
	// Not the most elegant implementation but the while loop ensures that if a direction flip is necessary, we go through
	// the appropriate code block at least once. e.g. if in line 129 we determined that the direction should be switched to 1, the code block at line 87 would obviously not execute without this loop. Perhaps a better way to do this would be using recursion?

	int8_t i = 0;
	while(i < 2){
	// check if anyone on the elevator has a destination above the current floor of the elevator
	if(direction==1){
		
		next_stop = BUILDING_HEIGHT-1; // default next_stop
		
		int8_t up_flag = 0; // flag to store if anyone is moving up
		int8_t f = current_floor + 1; // start looking for destinations one above the current floor

		while(((direction==1) && (f <= next_stop)) || ((direction==-1) && (f >= next_stop))){
			for(int8_t p = 0; p < ELEVATOR_MAX_CAPACITY; p++){
				if(passengers[p] == f){
					next_stop = f;
					up_flag = 1;
					// this means there is a passenger on the elevator that wants to go above the current floor
				}
				}
				f+=direction;
			}
		// if you have no capacity, and no passenger wants to go up, just change directions, no point continuing	
		if(up_flag == 0 && capacity == 0){
			direction = -1;
		}

		}

	// check if anyone on the elevator has a destination below
	if(direction==-1){
		next_stop = 0;
		int8_t down_flag = 0;
		int8_t f = current_floor - 1; // start looking for destinations one below the current floor

		// for(int8_t f = current_floor - 1; f >= next_stop ; f--)
		while(((direction==1) && (f <= next_stop)) || ((direction==-1) && (f >= next_stop))){
			for(int8_t p = 0 ;p < ELEVATOR_MAX_CAPACITY; p++){
				if(passengers[p] == f){
					next_stop = f;
					down_flag = 1;
					// this means there is a passenger on the elevator that wants to go below the current floor
				}
			}
			f+=direction;
		}
		if(down_flag == 0 && capacity == 0){
			direction = 1;
		}
	}
	i++;
}
	

	// check if there is someone you can pick up on the way (if you have capacity)
	next_stop = getIntermediateStoppingFloor(building, direction, capacity, next_stop);
	
	return next_stop;
}

static int8_t getIntermediateStoppingFloor(struct building_s building, int8_t direction, int8_t capacity, int8_t next_stop)
{		
	
	// Get the current floor
	int8_t f = building.elevator.currentFloor;
	// Do the rest only if we have capacity
	if(capacity > 0){
		
		while(((direction==1) && (f < next_stop)) || ((direction==-1) && (f > next_stop))){
			int8_t *destinations = building.floors[f].departures;
			for(int8_t j = 0; j < 2; j++){
				// Destinations should not be -1, and the range is dependent on direction
				if((direction==1 && destinations[j] > f) || (direction==-1 && destinations[j] < f) && (destinations[j] != -1)){
					next_stop = f;
				}
			}
			f+=direction;
		}
	}
	return next_stop;
}

//****************************************************************************
//YOU CAN REVIEW THE CODE BELOW BUT DO NOT EDIT IT UNLESS YOU'RE 3000% SURE 
//THERE'S A BUG IN MY CODE! (which admittedly, is possible)
//****************************************************************************


//****************************************************************************
// Public function(s):
//****************************************************************************

//Main function to run the elevator simulation
void main(void)
{
	//Seed my random number generator
	srand(10);//time(0));

	//Initialize the building
	initBuilding();

	//Draw the initial state of the building, with elevator doors closed
	system("clear");
	drawBuilding(myBuilding,1);
	fflush(stdout);
	delay(1000);

	//Run the elevator for a set period of time
	for(int8_t i = 0; i < 60; i++)
	{
		//Choose the next floor to stop at
		myBuilding.elevator.nextStop = setNextElevatorStop(myBuilding);

		//Move the elevator closer to the next stop
		moveElevator(&myBuilding.elevator);

		//Draw the building, with elevator doors closed
		system("clear");
		drawBuilding(myBuilding,1);
		fflush(stdout);
		delay(1000);

		//If necessary, stop the elevator to let people on/off
		if(myBuilding.elevator.currentFloor == myBuilding.elevator.nextStop)
		{
			//Redraw the building, with elevator doors open
			system("clear");
			drawBuilding(myBuilding,0);
			fflush(stdout);
			delay(1000);
			i++;

			//Let people on/off the elevator
			stopElevator(&myBuilding);

			//Redraw the building, with elevator doors open, showing the change
			system("clear");
			drawBuilding(myBuilding,0);
			fflush(stdout);
			delay(1000);
			i++;

			//Redraw the building, with elevator doors closed
			system("clear");
			drawBuilding(myBuilding,1);
			fflush(stdout);
			delay(1000);
			i++;
		}

		//Check if all people have been taken to their correct floors
		int8_t numPeopleAtDestination = 0;
		for(int8_t f = 0; f < BUILDING_HEIGHT; f++)
		{
			numPeopleAtDestination += myBuilding.floors[f].arrivals;
		}

		if(numPeopleAtDestination == 10)
		{
			printf("SUCCESS: You got all the people through! The total time was: %i seconds!\n", i);
			return;
		}
	}

	//If the animation time's out, let them know their score.
	int8_t numPeopleAtDestination = 0;
	for(int8_t f = 0; f < BUILDING_HEIGHT; f++)
	{
		numPeopleAtDestination += myBuilding.floors[f].arrivals;
	}
	printf("FAIL: You ran out of time. You got %i/10 people through in 60 seconds.\n", numPeopleAtDestination);
}

//****************************************************************************
// Private function(s):
//****************************************************************************
static void initBuilding(void)
{
	memset(&myBuilding, -1, sizeof(struct building_s));

	myBuilding.elevator.currentFloor = rand() % BUILDING_HEIGHT;
	myBuilding.elevator.nextStop = myBuilding.elevator.currentFloor;

	for(int8_t f = 0; f < BUILDING_HEIGHT; f++)
	{
		for(int8_t j = 0; j < 2; j++)
		{
			int destination = rand() % BUILDING_HEIGHT;
			while(destination == f)
			{
				destination = rand() % BUILDING_HEIGHT;
			}
			myBuilding.floors[f].departures[j] = destination;
		}
		myBuilding.floors[f].arrivals = 0;
	}
}

static void moveElevator(struct elevator_s * elevator)
{
	if(elevator->nextStop < elevator->currentFloor)
	{
		elevator->currentFloor--;
	}
	else if(elevator->nextStop > elevator->currentFloor)
	{
		elevator->currentFloor++;
	}
}

static void stopElevator(struct building_s * building)
{
	//Let out anyone who needs to get off
	for(int8_t i = 0; i < ELEVATOR_MAX_CAPACITY; i++)
	{
		if(building->elevator.passengers[i] == building->elevator.currentFloor) 
		{
			building->floors[building->elevator.currentFloor].arrivals++;
			building->elevator.passengers[i] = -1;
		}
	}

	//Let in anyone who needs to get on, but only if capacity allows
	for(int8_t i = 0; i < ELEVATOR_MAX_CAPACITY; i++)
	{
		if(building->elevator.passengers[i] == -1) 
		{
			for(int8_t j = 0; j < 2; j++)
			{
				if(building->floors[building->elevator.currentFloor].departures[j] != -1)
				{
					building->elevator.passengers[i] = building->floors[building->elevator.currentFloor].departures[j];
					building->floors[building->elevator.currentFloor].departures[j] = -1;
					break;
				}
			}
		}
	}
}

static void drawBuilding(struct building_s building, int8_t doorStatus)
{
	printf("          DEPARTURES|     |ARRIVALS\n");

	for(int8_t f = 0; f < BUILDING_HEIGHT; f++)
	{
		drawFloor(building.floors[f],f,building.elevator,doorStatus);
	}
}

static void drawFloor(struct floor_s floor, int8_t floorNumber, struct elevator_s elevator, int8_t doorStatus)
{

	printf("FLOOR %i:          ", floorNumber);
	
	for(int8_t i = 0; i < 2; i++)
	{
		if(floor.departures[i] == -1){ printf(" "); }
		else{ printf("%i",floor.departures[i]); }
	}

	if(elevator.currentFloor == floorNumber){ drawElevator(elevator, doorStatus); }
	else{printf("|     |"); }

	for(int8_t i = 0; i < floor.arrivals; i++)
	{
		printf("x");
	}

	printf("\n");
}

static void drawElevator(struct elevator_s elevator, int8_t doorStatus)
{
	if(doorStatus == 1){ printf("| "); }
	else{ printf("  "); }

	for(int8_t i = 0; i < ELEVATOR_MAX_CAPACITY; i++)
	{
		if(elevator.passengers[i] == -1){ printf("_"); }
		else{ printf("%i",elevator.passengers[i]); }
	}

	if(doorStatus == 1){ printf(" |"); }
	else{ printf("  "); }
}

static void delay(int16_t ms)
{
    //Storing start time
    clock_t startTime = clock();
 
    //Looping till required time is not achieved
    while(clock() < startTime + 500*ms);
}
