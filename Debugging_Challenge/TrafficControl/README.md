# Traffic Light Problem (1 hour)

There's a busy traffic intersection outside your building. The roads at the intersection are horizantal street and vertical street. 
You are an engineer with the department of transportation and you're trying to come up with a new traffic light pattern that 
prevents cars from crashing in the intersection but also minimizes traffic jams. You ask a junior engineer to come up with a new 
traffic pattern and simulate the traffic flow at the intersection for two minutes or until 40 cars pass through. They work on it 
but then come to you saying they're stuck and they can't get the simulation to work. The traffic lights are exhibiting erratic 
behavior, crashes aren't reported properly, and their output results of cumulative time waiting look off. They ask you to review 
their code and help them make it work.

Your goal:
- Find all the errors in the code to get the simulation working properly
- Give feedback on how to make the code better next time

You will additionally be assessed on:
- The quality of your code

A few things to note about where the junior engineer is 98% certain there are NOT errors:
- There should be no issues with the 'advanceLane' function or the functions that start with 'draw'

A few other things to note about the simulation:
- Cars waiting to go into the intersection can only move into the intersection if the light is green.
- Cars already in the intersection can move out of the intersection even when the light is red or yellow.
- A crash should occur if a car on horizantal street and a car on vertical street are in the intersection at the same time.
- Cars IN the intersection are denoted with an 'X'. Cars on either side of the intersection are denoted with a '+'. 
  This will make more sense once you try running the program.
- Only one car from each lane can be IN the intersection at once. For example, if two cars are waiting in the eastbound 
  lane to cross the intersection, they cannot both move into the intersection at the same time. The first car in the 
  lane will move into the intersection. Then, the second car will move into the intersection as the first car leaves. 

To build the project, type the following in your bash terminal:
gcc traffic_light_problem.c -o traffic_light_problem

To run the project, type the following in your bash terminal:
./traffic_light_problem.exe

Candidate Action Items:
- Find the errors in the code to make the simulation work as the junior engineer intended
  - checkForCrashes() has an error where it was only using locations of cars in one direction.
  - The cumulative time was strange because of wrapping. To fix it, I changed the type from int8_t to int16_t.
  - I added missing break statements inside setHorizontalTrafficLight().
  - In setHorizontalTrafficLight() and setVerticalTrafficLight(), the initial if code blocks were incorrectly mapping character colors to enum colors.
  - Fixed a trivial typo horizantal to horizontal
  
- Make any other improvements to the code as you see fit
  - I added a short delay to the green light in both functions, which significantly reduced the overall wait time. This is because in the original implementation, as soon as the population of cars shifted by 1 from north-south to east-west or vice versa, it triggered the green to turn to yellow and red, not allowing enough time to let cars through. 
  - I split up the total wait time between the two directions. This was helpful in exploring how the control should respond to any dynamic changes in street popularity/usage. 

- Answer the following questions:
  - What would you tell the junior engineer about ways that they could improve their code in the future? (1-3 sentences)
    - The code could be more thoroughly commented to allow a new programmer to get familiar.
    - The name "popularity" is a bit misleading. I initially thought traffic amount was proportional to popularity but it is the other way round.
    - 
   
  - How else would you change this code to make it better so you can build on it in the future?(1-10 sentences).
    - A program like this would likely deal with dynamically changing popularity values for the streets. I would add a parameter to the algorithm that provides a variable delay to the green lights that relies on live information from the intersection. Ideally we want to minimize the total wait time, and make sure the average wait time is comparable between the two directions. 
    - I am not quite sure how to implement this, but it seems that there is redundancy in the program. One light can be red only when the other is green, we should use this information to make the control simpler.

Don't forget; we are interested in both your solution and your thought process.

Good Luck!