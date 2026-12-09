
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int dice;

    srand(time(0));

    printf("Press Enter to roll dice!");
    getchar();

    dice = rand() % 6 + 1;

    printf("\nYou rolled: %d\n", dice);

    return 0;
}
