#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTITIES 20

typedef enum { READER, WRITER } EntityType;
typedef enum { IDLE, WAITING, ACTIVE } EntityState;

int numReaders, numWriters, numEntities;
EntityType type[MAX_ENTITIES];
EntityState state[MAX_ENTITIES];
int actionCount[MAX_ENTITIES];

/* ---------- Monitor shared state (conceptually protected by one mutex) ---------- */
int readCount = 0;       /* number of readers currently reading        */
int busy = 0;             /* 1 if a writer is currently writing         */
int writersWaiting = 0;   /* writers waiting to enter (writer priority, avoids writer starvation) */

const char *typeName(EntityType t) { return t == READER ? "Reader" : "Writer"; }

const char *stateName(EntityType t, EntityState s) {
    if (s == IDLE) return "IDLE";
    if (s == WAITING) return (t == READER) ? "WAITING (writer active/waiting)"
                                            : "WAITING (readers/writer active)";
    return (t == READER) ? "READING" : "WRITING";
}

/* ---------- Monitor entry procedures ----------
   In a real monitor these would block on a condition variable
   (wait/signal). Here each round re-checks the guard condition,
   which is logically equivalent for this simulation. */

/* Reader wants to enter: while (busy || writersWaiting > 0) wait(); */
int tryStartRead(void) {
    if (busy || writersWaiting > 0) return 0;
    readCount++;
    return 1;
}
void endRead(void) {
    readCount--;
    /* readCount == 0 would signal a waiting writer -> picked up next round */
}

/* Writer wants to enter: while (readCount > 0 || busy) wait(); */
int tryStartWrite(void) {
    if (readCount > 0 || busy) return 0;
    busy = 1;
    return 1;
}
void endWrite(void) {
    busy = 0;
}

void printState(int round) {
    int i;
    printf("\n--- Round %d ---\n", round);
    for (i = 0; i < numEntities; i++) {
        printf("%-6s %2d : %s\n", typeName(type[i]), i, stateName(type[i], state[i]));
    }
    printf("(active readers = %d, writer writing = %s, writers waiting = %d)\n",
           readCount, busy ? "yes" : "no", writersWaiting);
}

int main(void) {
    int i, r, rounds;

    srand((unsigned)time(NULL));

    printf("Enter number of readers (1 to %d): ", MAX_ENTITIES - 1);
    if (scanf("%d", &numReaders) != 1) return 1;
    if (numReaders < 1) numReaders = 1;
    if (numReaders > MAX_ENTITIES - 1) numReaders = MAX_ENTITIES - 1;

    printf("Enter number of writers (1 to %d): ", MAX_ENTITIES - numReaders);
    if (scanf("%d", &numWriters) != 1) return 1;
    if (numWriters < 1) numWriters = 1;
    if (numWriters > MAX_ENTITIES - numReaders) numWriters = MAX_ENTITIES - numReaders;

    numEntities = numReaders + numWriters;

    printf("Enter number of simulation rounds: ");
    if (scanf("%d", &rounds) != 1) return 1;
    if (rounds < 1) rounds = 1;

    for (i = 0; i < numReaders; i++) { type[i] = READER; state[i] = IDLE; actionCount[i] = 0; }
    for (i = numReaders; i < numEntities; i++) { type[i] = WRITER; state[i] = IDLE; actionCount[i] = 0; }

    for (r = 1; r <= rounds; r++) {

        /* 1) Active entities may finish and leave the monitor */
        for (i = 0; i < numEntities; i++) {
            if (state[i] == ACTIVE && rand() % 2 == 0) {
                if (type[i] == READER) endRead(); else endWrite();
                state[i] = IDLE;
            }
        }

        /* 2) Idle entities may decide they want to read/write */
        for (i = 0; i < numEntities; i++) {
            if (state[i] == IDLE && rand() % 2 == 0) {
                state[i] = WAITING;
                if (type[i] == WRITER) writersWaiting++;
            }
        }

        /* 3) Waiting entities try to enter the monitor's critical section */
        for (i = 0; i < numEntities; i++) {
            if (state[i] == WAITING) {
                if (type[i] == READER) {
                    if (tryStartRead()) {
                        state[i] = ACTIVE;
                        actionCount[i]++;
                    }
                } else { /* WRITER */
                    if (tryStartWrite()) {
                        writersWaiting--;
                        state[i] = ACTIVE;
                        actionCount[i]++;
                    }
                }
            }
        }

        printState(r);
    }

    printf("\n=== Summary ===\n");
    for (i = 0; i < numEntities; i++) {
        printf("%-6s %2d performed its operation %d time(s)\n", typeName(type[i]), i, actionCount[i]);
    }

    return 0;
}