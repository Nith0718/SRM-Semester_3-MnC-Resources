#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PHIL 20

typedef enum { THINKING, HUNGRY, EATING } State;

int N;                           /* number of philosophers = number of forks */
int Max[MAX_PHIL][MAX_PHIL];     /* max claim matrix (Banker's) */
int Alloc[MAX_PHIL][MAX_PHIL];   /* allocation matrix (Banker's) */
int Need[MAX_PHIL][MAX_PHIL];    /* need matrix (Banker's) */
int Available[MAX_PHIL];         /* available forks */
State state[MAX_PHIL];
int eatCount[MAX_PHIL];

const char *stateName(State s) {
    if (s == THINKING) return "THINKING";
    if (s == HUNGRY)   return "HUNGRY  (waiting for forks)";
    return "EATING";
}

void initBankers(void) {
    int i, j, left, right;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            Max[i][j] = 0;
            Alloc[i][j] = 0;
            Need[i][j] = 0;
        }
        left = i;
        right = (i + 1) % N;
        Max[i][left] = 1;
        Max[i][right] = 1;
        Need[i][left] = 1;
        Need[i][right] = 1;
    }
    for (j = 0; j < N; j++) Available[j] = 1;
}

/* Standard Banker's safety algorithm */
int isSafe(void) {
    int work[MAX_PHIL];
    int finish[MAX_PHIL];
    int i, j, count = 0, found;

    for (j = 0; j < N; j++) work[j] = Available[j];
    for (i = 0; i < N; i++) finish[i] = 0;

    while (count < N) {
        found = 0;
        for (i = 0; i < N; i++) {
            if (!finish[i]) {
                int canFinish = 1;
                for (j = 0; j < N; j++) {
                    if (Need[i][j] > work[j]) { canFinish = 0; break; }
                }
                if (canFinish) {
                    for (j = 0; j < N; j++) work[j] += Alloc[i][j];
                    finish[i] = 1;
                    found = 1;
                    count++;
                }
            }
        }
        if (!found) break;
    }
    return count == N;
}

/* Try to grant both forks needed by philosopher i, atomically, using Banker's check */
int requestForks(int i) {
    int left = i;
    int right = (i + 1) % N;

    if (Available[left] < 1 || Available[right] < 1) return 0;

    /* tentatively allocate */
    Available[left]--;  Available[right]--;
    Alloc[i][left]++;   Alloc[i][right]++;
    Need[i][left]--;    Need[i][right]--;

    if (isSafe()) {
        return 1;   /* safe -> grant */
    }

    /* rollback */
    Available[left]++;  Available[right]++;
    Alloc[i][left]--;   Alloc[i][right]--;
    Need[i][left]++;    Need[i][right]++;
    return 0;
}

void releaseForks(int i) {
    int left = i;
    int right = (i + 1) % N;
    Available[left]++;  Available[right]++;
    Alloc[i][left] = 0; Alloc[i][right] = 0;
    Need[i][left] = 1;  Need[i][right] = 1;
}

void printState(int round) {
    int i;
    printf("\n--- Round %d ---\n", round);
    for (i = 0; i < N; i++) {
        printf("Philosopher %2d : %s\n", i, stateName(state[i]));
    }
}

int main(void) {
    int r, i, rounds;

    srand((unsigned)time(NULL));

    printf("Enter number of philosophers (2 to %d): ", MAX_PHIL);
    if (scanf("%d", &N) != 1) return 1;
    if (N < 2) N = 2;
    if (N > MAX_PHIL) N = MAX_PHIL;

    printf("Enter number of simulation rounds: ");
    if (scanf("%d", &rounds) != 1) return 1;
    if (rounds < 1) rounds = 1;

    for (i = 0; i < N; i++) { state[i] = THINKING; eatCount[i] = 0; }
    initBankers();

    for (r = 1; r <= rounds; r++) {
        /* eating philosophers may finish and put down forks */
        for (i = 0; i < N; i++) {
            if (state[i] == EATING && rand() % 2 == 0) {
                releaseForks(i);
                state[i] = THINKING;
            }
        }
        /* thinking philosophers may become hungry */
        for (i = 0; i < N; i++) {
            if (state[i] == THINKING && rand() % 2 == 0) {
                state[i] = HUNGRY;
            }
        }
        /* hungry philosophers try to acquire forks via Banker's algorithm */
        for (i = 0; i < N; i++) {
            if (state[i] == HUNGRY) {
                if (requestForks(i)) {
                    state[i] = EATING;
                    eatCount[i]++;
                }
                /* else: stays HUNGRY, request denied for safety -> no deadlock */
            }
        }
        printState(r);
    }

    printf("\n=== Summary: times each philosopher ate ===\n");
    for (i = 0; i < N; i++) {
        printf("Philosopher %2d ate %d time(s)\n", i, eatCount[i]);
    }

    return 0;
}