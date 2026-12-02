#include <stdio.h>
#include <stdlib.h>

#define INPUT_FILENAME "input.txt"
#define LENGTH 1000

typedef struct {
    int value;
    int count;
} valuePair;

int main() {
    int *array = calloc(LENGTH, sizeof(int));
    int num;

    FILE *fp = fopen(INPUT_FILENAME, "r");
    while (fscanf(fp, "%3d", &num) == 1) {
	array[num] += 1;
    }

    // Part One (Most frequently occurring IDs)
    valuePair *mostFrequent = calloc(3, sizeof(valuePair));
    for (int i = 0; i < LENGTH; ++i) {
	if (array[i] > mostFrequent[0].count) {
	    mostFrequent[2] = mostFrequent[1];
	    mostFrequent[1] = mostFrequent[0];
	    mostFrequent[0] = (valuePair){i, array[i]};
	}

	else if (array[i] > mostFrequent[1].count) {
	    mostFrequent[2] = mostFrequent[1];
	    mostFrequent[1] = (valuePair){i, array[i]};
	}

	else if (array[i] > mostFrequent[2].count) {
	    mostFrequent[2] = (valuePair){i, array[i]};
	}
    }
    int answer = mostFrequent[0].value * mostFrequent[1].value * mostFrequent[2].value;
    printf("Part One = %d\n", answer);

    // Part Two (Least frequently occurring IDs)
    for (int i = 0; i < LENGTH; ++i) {
	if (array[i] == 0) continue;

	if (array[i] < mostFrequent[0].count) {
	    mostFrequent[2] = mostFrequent[1];
	    mostFrequent[1] = mostFrequent[0];
	    mostFrequent[0] = (valuePair){i, array[i]};
	}

	else if (array[i] < mostFrequent[1].count) {
	    mostFrequent[2] = mostFrequent[1];
	    mostFrequent[1] = (valuePair){i, array[i]};
	}

	else if (array[i] < mostFrequent[2].count) {
	    mostFrequent[2] = (valuePair){i, array[i]};
	}
    }
    answer = mostFrequent[0].value * mostFrequent[1].value * mostFrequent[2].value;
    printf("Part Two = %d\n", answer);
    return 0;
}
