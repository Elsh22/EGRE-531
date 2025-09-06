// dining_philosophers.c
// Simple solution for dining philosophers problem
// Compile: gcc -pthread dining_philosophers.c -o dining_philosophers

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PHILOSOPHERS 5

// Global variables
sem_t chopsticks[NUM_PHILOSOPHERS];
sem_t mutex;
sem_t eating_sem[NUM_PHILOSOPHERS];
int state[NUM_PHILOSOPHERS]; // 0=thinking, 1=hungry, 2=eating
int part_choice;

// Simple function to get left and right chopstick numbers
int left(int i) { return (i + NUM_PHILOSOPHERS - 1) % NUM_PHILOSOPHERS; }
int right(int i) { return (i + 1) % NUM_PHILOSOPHERS; }

// Part A: Basic version that can deadlock
void* philosopher_basic(void* arg) {
    int id = *(int*)arg;
    
    for(int i = 0; i < 3; i++) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        
        printf("Philosopher %d is hungry\n", id);
        
        // Pick up left chopstick then right chopstick
        sem_wait(&chopsticks[id]);
        printf("Philosopher %d picked up left chopstick\n", id);
        
        sem_wait(&chopsticks[right(id)]);
        printf("Philosopher %d picked up right chopstick\n", id);
        
        printf("Philosopher %d is eating\n", id);
        sleep(2);
        
        // Put down chopsticks
        sem_post(&chopsticks[id]);
        sem_post(&chopsticks[right(id)]);
        printf("Philosopher %d finished eating\n", id);
    }
    return NULL;
}

// Part B: Fix deadlock by making last philosopher pick up chopsticks differently
void* philosopher_no_deadlock(void* arg) {
    int id = *(int*)arg;
    
    for(int i = 0; i < 3; i++) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        
        printf("Philosopher %d is hungry\n", id);
        
        if(id == NUM_PHILOSOPHERS - 1) {
            // Last philosopher picks up right first
            sem_wait(&chopsticks[right(id)]);
            printf("Philosopher %d picked up right chopstick first\n", id);
            sem_wait(&chopsticks[id]);
            printf("Philosopher %d picked up left chopstick\n", id);
        } else {
            // Others pick up left first
            sem_wait(&chopsticks[id]);
            printf("Philosopher %d picked up left chopstick\n", id);
            sem_wait(&chopsticks[right(id)]);
            printf("Philosopher %d picked up right chopstick\n", id);
        }
        
        printf("Philosopher %d is eating\n", id);
        sleep(2);
        
        sem_post(&chopsticks[id]);
        sem_post(&chopsticks[right(id)]);
        printf("Philosopher %d finished eating\n", id);
    }
    return NULL;
}

// Check if philosopher can eat
void check_can_eat(int i) {
    if(state[i] == 1 && state[left(i)] != 2 && state[right(i)] != 2) {
        state[i] = 2; // eating
        printf("Philosopher %d can eat now\n", i);
        sem_post(&eating_sem[i]);
    }
}

// Part C: No starvation solution
void* philosopher_no_starvation(void* arg) {
    int id = *(int*)arg;
    
    for(int i = 0; i < 3; i++) {
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        
        // Try to eat
        sem_wait(&mutex);
        state[id] = 1; // hungry
        printf("Philosopher %d is hungry\n", id);
        check_can_eat(id);
        sem_post(&mutex);
        
        sem_wait(&eating_sem[id]); // Wait until can eat
        
        printf("Philosopher %d is eating\n", id);
        sleep(2);
        
        // Finished eating
        sem_wait(&mutex);
        state[id] = 0; // thinking
        printf("Philosopher %d finished eating\n", id);
        // Let neighbors try to eat
        check_can_eat(left(id));
        check_can_eat(right(id));
        sem_post(&mutex);
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if(argc != 2) {
        printf("Usage: %s [a|b|c]\n", argv[0]);
        printf("a = basic (can deadlock)\n");
        printf("b = no deadlock\n");
        printf("c = no starvation\n");
        return 1;
    }
    
    part_choice = argv[1][0];
    pthread_t threads[NUM_PHILOSOPHERS];
    int ids[NUM_PHILOSOPHERS];
    
    // Initialize
    for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
        sem_init(&chopsticks[i], 0, 1);
        sem_init(&eating_sem[i], 0, 0);
        state[i] = 0; // all thinking
    }
    sem_init(&mutex, 0, 1);
    
    printf("Starting %d philosophers\n", NUM_PHILOSOPHERS);
    
    // Create threads based on part choice
    if(part_choice == 'a') {
        printf("Part A: Basic version (may deadlock)\n");
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            pthread_create(&threads[i], NULL, philosopher_basic, &ids[i]);
        }
    } else if(part_choice == 'b') {
        printf("Part B: No deadlock version\n");
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            pthread_create(&threads[i], NULL, philosopher_no_deadlock, &ids[i]);
        }
    } else if(part_choice == 'c') {
        printf("Part C: No starvation version\n");
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            pthread_create(&threads[i], NULL, philosopher_no_starvation, &ids[i]);
        }
    } else {
        printf("Invalid choice. Use a, b, or c\n");
        return 1;
    }
    
    // Wait for all threads to finish
    for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("All philosophers finished\n");
    
    // Cleanup
    for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
        sem_destroy(&chopsticks[i]);
        sem_destroy(&eating_sem[i]);
    }
    sem_destroy(&mutex);
    
    return 0;
}