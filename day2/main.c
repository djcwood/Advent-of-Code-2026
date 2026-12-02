#include <stdio.h>
#include <stdlib.h>

#define INPUT_FILENAME "input.txt"
#define LENGTH 979
#define WAYPOINTS "roygbv"
#define WAYPOINTS_LENGTH 6

int measureDistance(char *waypoints, char *program) {
    int distance = 0;
    int index = 1;
    for (int i = 0; i < LENGTH; ++i) {
        while (waypoints[index] != program[i]) {
            index++;
            if (index == WAYPOINTS_LENGTH) index = 0;
            distance++;
        }
        index++;
        if (index == WAYPOINTS_LENGTH) index = 0;
        distance++;
    }
    return distance;
}

int main() {
    FILE *fp = fopen(INPUT_FILENAME, "r");
    char *program = calloc(LENGTH, sizeof(char));
    fscanf(fp, "%s", program);

    char *waypoints = WAYPOINTS;

    // === Part One ===
    int distance = measureDistance(waypoints, program);
    printf("Original distance = %d\n", distance);

    // === Part Two ===
    int *count = calloc(150, sizeof(int));
    // Count the occurrence of each colour waypoint.
    for (int i = 0; i < LENGTH; ++i) {
        count[program[i]] += 1;
    }

    char *longestProgram = calloc(LENGTH, sizeof(int));
    int index = 0;
    // Rearrange the program to have the longest distance when traversed.
    for (int i = 6; i >= 1; --i) {
        // Do first waypoint first for maximum distance.
        if (i == 6) {
            for (int x = index; x <= count[waypoints[0]]; ++x) {
                longestProgram[x] = waypoints[0];
                index = x;
            }
        }

        // Then do the rest but backwards from the last waypoint.
        else {
            for (int x = 0; x < count[waypoints[i]]; ++x) {
                longestProgram[index] = waypoints[i];
                index++;
            }
        }
    }

    distance = measureDistance(waypoints, longestProgram);
    printf("Rearranged distance = %d\n", distance);
    return 0;
}
