#include "dtekv-lib.h"    // print, print_dec, printc (replaces stdio.h)

// Data files: compile ONLY dijkstra.c, not these separately
#include "order.h"        // station_lookup[172]
#include "matrix.h"       // adjacency[100][100], order_to_station[172]
#include "lines.h"        // station_lines[100][7], line_number[7]
#include "timetable.h"    // north_times / south_times [172][15][21]
#include "io.h"
#include "perf.h"




#define N 100

// Replacements for what limits.h / stdbool.h / stdlib.h used to give us
#define INT_MAX 2147483647
#define NULL ((void *)0)


void handle_interrupt(unsigned cause) {}

// print_dec only handles non-negative numbers, so this adds the minus sign
void print_int(int n) {
    if (n < 0) {
        printc('-');
        n = -n;
    }
    print_dec(n);
}


int tmrw = 0;

int line[N];     // Each index represents which line was used to get to each station, 0-6

int temp_line = -1;     // Is set to the best line from switch line, and then asserted onto line[neighbor] in dijkstra neighbor loop.

int previous[N];

int distance[N];

int route_instruct[N][5];


struct Node {
    int station_index;
    struct Node *next;
};

// No malloc on the board: nodes come from a fixed pool instead
struct Node node_pool[N];
int pool_used = 0;

struct Node *push(struct Node *top, int value) {
    struct Node *newNode = &node_pool[pool_used];
    pool_used++;
    newNode->station_index = value;
    newNode->next = top;
    top = newNode;
    return top;
}

struct Node *pop(struct Node *top, int *value) {
    if (top == NULL) {          // empty stack: nothing to pop
        return NULL;
    }
    *value = top->station_index;   // 1. copy the value out
    struct Node *next = top->next; // 2. remember the node below
    // no free needed: the node stays in the pool
    return next;                   // 3. the node below is the new top
}



struct Node *route_helper(int prev[], int source, int destination, struct Node *top, int *len) {

    int i = destination;
    int temp = 0;


    while(i != -1) {
        top = push(top, i);
        i = prev[i];
        (*len)++;
    }

    temp = top->station_index;
    if (temp == source) {
        return top;
    } else {
        return NULL;
    }

}


int index_to_line(int i) {
    if (i <= 1 && i >= 0) {
        return i + 10;
    } else if (i <= 3 && i >= 2) {
        return i + 11;
    } else if (i <= 6 && i >= 4) {
        return i + 13;
    } else {
        print("Line representer is not 0-6 in index_to_line, returning -1 \n");
        return -1;
    }
}

unsigned char i_to_i(char i, int line) {
    int low = 0;
    int high = 171;
    if (line == 10) {
        high = 13;
    } else if (line == 11) {
        low = 14;
        high = 25;
    } else if (line == 13) {
        low = 26;
        high = 50;
    } else if (line == 14) {
        low = 51;
        high = 69;
    } else if (line == 17) {
        low = 70;
        high = 101;
    } else if (line == 18) {
        low = 102;
        high = 136;
    } else if (line == 19) {
        low = 137;
    } else {
        print("Line does not match any case in i_to_i, returning -\n");
        return -1;
    }

    for (; low <= high; low ++) {
        if (order_to_station[low] == i) {
            return low; // this allows us to find the station in a specific line, which we can use to find time tables;
        }
    }
    return -1;
}

bool north_south(int current, int neighbor) {
    if (current > neighbor) {
        return true; // North
    } else if (current < neighbor) {
        return false; // South
    } else {
        print("Something wrong without north_south, not one of cases, returning south");
        return false;
    }
}

int dynamic_margin(int current, int time) {
    if (previous[current] == -1) {
        return time;        // means its the start station, no margin
    } else {
        switch(current) {
            case 10:    //Fridhemsplan
                return 3 + time ;
            case 24:
            case 25:    // Gamla Stand and Slussen
                return 2 + time;
            case 12:    // Tcentralen
                return 5 + time;
            default:
                return 2 + time;
        }
    }
}

int time_look_up(int current, bool north, int time_margin, int line) {

    int index_current = i_to_i(current, index_to_line(line));

    for (int j = 0; j < MAX_PER_BUCKET; j++) {
        if (north) {
            if ((time_margin/100 == 14) && (north_times[index_current][time_margin/100][j] == NO_DEP)) {
                tmrw = 1;
                return time_look_up(current, north, 0, line);           //showcase somehow that this is next day
            } else if (north_times[index_current][time_margin/100][j] == NO_DEP) {
                return time_look_up(current, north, ((time_margin/100)+1)*100, line);
            } else if (north_times[index_current][time_margin/100][j] >= time_margin) {
                return north_times[index_current][time_margin/100][j];
            } else if ((j == MAX_PER_BUCKET -1) && (time_margin/100 == 14)) {
                tmrw = 1;
                return time_look_up(current, north, 0, line);           //showcase somehow that this is next day
            } else if (j == MAX_PER_BUCKET - 1) {
                return time_look_up(current, north, ((time_margin/100)+1)*100, line);
            }
        } else if (!north) {
            if ((time_margin/100 == 14) && (south_times[index_current][time_margin/100][j] == NO_DEP)) {
                tmrw = 1;
                return time_look_up(current, north, 0, line);           //showcase somehow that this is next day
            } else if (south_times[index_current][time_margin/100][j] == NO_DEP) {
                return time_look_up(current, north, ((time_margin/100)+1)*100, line);
            } else if (south_times[index_current][time_margin/100][j] >= time_margin) {
                return south_times[index_current][time_margin/100][j];
            } else if ((j == MAX_PER_BUCKET - 1) && (time_margin/100 == 14)) {
                tmrw = 1;
                return time_look_up(current, north, 0, line);           //showcase somehow that this is next day
            } else if (j == MAX_PER_BUCKET - 1) {
                return time_look_up(current, north, ((time_margin/100)+1)*100, line);
            }
        }
    }
    return -1;
    
}

int switch_time(int current, int neighbor, int time) {
    int switch_delay = INT_MAX;

    for (int i = 0; i < 7; i++) {
        if (station_lines[current][i] && station_lines[neighbor][i]) {

            int index_current = i_to_i(current, index_to_line(i));
            int index_neighbor = i_to_i(neighbor, index_to_line(i));

            int delay = time_look_up(current, north_south(index_current, index_neighbor), dynamic_margin(current, time), i) - time;
            if (delay == -1 - time) {
                print("No train, or smth else went wrong \n");
                continue;
            }
            if (tmrw) {
                delay += 1440;
                tmrw = 0;
            }

            if (delay < switch_delay) {
                switch_delay = delay;
                temp_line = i;
            }

        }
    }

    if (switch_delay == INT_MAX) {
        return -1;
    }
    return switch_delay;

}

void route_builder(struct Node *top, int leng, int time) {
    int temp = -1;

    // int index_current = i_to_i(current, index_to_line(line));

    for(int i = 0; i < leng; i++) {

        top =  pop(top, &temp);

        route_instruct[i][0] = temp;
        route_instruct[i][2] =  NO_DEP; // will be filled later
        route_instruct[i][4] = -1; // will be filled later

        route_instruct[i][1] = time + distance[temp];
        route_instruct[i][3] = line[temp];
        
    }
}

void time_adder(int leng, int time) {
    for (int i = 0; i < leng; i++) {
        if (i+1 != leng) {

            int cur_station = route_instruct[i][0];
            int nex_station = route_instruct[i+1][0];
            int cur_line = route_instruct[i][3];
            int nex_line = route_instruct[i+1][3];

            int arr_time = route_instruct[i][1];

            bool nor = north_south(i_to_i(cur_station, index_to_line(nex_line)), i_to_i(nex_station, index_to_line(nex_line)));
            route_instruct[i][4] = nor;
            if ((cur_line != nex_line)) { // switch condition

                int check = time_look_up(cur_station, nor, dynamic_margin(cur_station, arr_time), nex_line);
                if (check != -1) {
                    route_instruct[i][2] = check;
                } else {
                    print("time_look_up returned -1, source time_adder");
                }

            }
        }
    }
}



void dijkstra(int start, int destination, int time) {

    int visited[N];

    // set with a loop instead of = {0}, which the compiler can turn into a memset call (not available on the board)
    for (int i = 0; i < N; i++) {
        visited[i] = 0;
    }

    for (int i = 0; i < N; i++) {
        distance[i] = INT_MAX;
    }

    for (int i = 0; i < N; i++) {
        line[i] = -1;
    }

    for (int i = 0; i < N; i++) {
        previous[i] = -1;
    }



    distance[start] = 0;

    // Repeat until all nodes are visited
    for (int count = 0; count < N; count++) {

        int current = -1;
        int smallest = INT_MAX;

        // Find unvisited node with smallest distance
        for (int i = 0; i < N; i++) {
            if (!visited[i] && distance[i] < smallest) {
                smallest = distance[i];
                current = i;
            }
        }

        // No more reachable nodes
        if (current == -1) {
            break;
        }

        // Destination reached
        if (current == destination) {
            break;
        }

        visited[current] = 1;

        // Update neighbouring nodes
        for (int i = 0; i < N; i++) {

            if (adjacency[current][i] && !visited[i]) {

                int new_distance = distance[current] + adjacency[current][i];

                if (line[current] == -1 || !station_lines[i][line[current]]) {    // this needs to include an intruction saving program, so that in the end, we can list all the instructions to getting to our station.
                    new_distance += switch_time(current, i, time + distance[current]);
                } else {
                    temp_line = line[current];
                }

                if (new_distance < distance[i]) {
                    distance[i] = new_distance;
                    line[i] = temp_line;
                    previous[i] = current;
                }
            }
        }
    }

    print("Shortest distance: ");
    print_int(distance[destination]);
    printc('\n');
}

#include "route_screen.h"



int main() {


    int src;
    int dest;
    int tim;

    src  = pick_station("Start");
    dest = pick_station("Destination");
    tim  = pick_time();

    dijkstra(src, dest, tim); // A to D

    struct Node *stack = NULL;

    int length = 0; //to remember the length of the stack, so we can create an array of that size;

    stack = route_helper(previous, src, dest, stack, &length);

    if (stack == NULL) {
        print("Error, source wasnt end destination ");
        return -1;
    }

    route_builder(stack, length, tim);
    stack = NULL;          // every node was popped
    time_adder(length, tim);

    draw_route(length, tim);
    
    for (int i = 0; i < length; i++) {
        for (int c = 0; c < 5; c++) {
            print_int(route_instruct[i][c]);
            printc(' ');
        }
        printc('\n');
    }

    while (1) {

    }


    return 0;
}