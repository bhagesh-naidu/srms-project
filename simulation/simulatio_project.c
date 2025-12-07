#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_CAPACITY 5  
#define BASE_FEE 10.0  
#define MOVE_FEE 5.0   

// --- Structure Definitions ---

typedef struct {
    int licensePlate;
} Car;

typedef struct {
    Car cars[MAX_CAPACITY];
    int top;
} Stack;

// --- Stack Operations ---

// Initialize stack
void initStack(Stack *s) {
    s->top = -1;
}

// Check if stack is full
bool isFull(Stack *s) {
    return s->top == MAX_CAPACITY - 1;
}

// Check if stack is empty
bool isEmpty(Stack *s) {
    return s->top == -1;
}

// Push operation
void push(Stack *s, Car c) {
    if (isFull(s)) {
        printf("!! Error: Parking is Full !!\n");
        return;
    }
    s->cars[++(s->top)] = c;
}

// Pop operation
Car pop(Stack *s) {
    if (isEmpty(s)) {
        Car emptyCar = {-1}; 
        return emptyCar;
    }
    return s->cars[(s->top)--];
}


Car peek(Stack *s) {
    if (isEmpty(s)) {
        Car emptyCar = {-1};
        return emptyCar;
    }
    return s->cars[s->top];
}

// --- Simulation Functions ---

void displayAlley(Stack *s) {
    printf("\n--- CURRENT PARKING ALLEY ---\n");
    if (isEmpty(s)) {
        printf("[ Empty ]\n");
    } else {
        
        for (int i = s->top; i >= 0; i--) {
            printf("|  [ Car #%d ]  |\n", s->cars[i].licensePlate);
        }
    }
    printf("-----------------------------\n");
}

void parkCar(Stack *alley) {
    if (isFull(alley)) {
        printf("\nSorry! The Valet is full. Cannot accept more cars.\n");
        return;
    }

    Car newCar;
    printf("Enter License Plate Number (e.g., 101): ");
    scanf("%d", &newCar.licensePlate);

    push(alley, newCar);
    printf("Car #%d parked successfully.\n", newCar.licensePlate);
}

void retrieveCar(Stack *alley, Stack *street) {
    if (isEmpty(alley)) {
        printf("\nNo cars to retrieve.\n");
        return;
    }

    int targetPlate;
    printf("Which car do you want to retrieve? (Enter Plate #): ");
    scanf("%d", &targetPlate);

    bool found = false;
    int moves = 0;
    while (!isEmpty(alley)) {
        Car currentCar = peek(alley);

        if (currentCar.licensePlate == targetPlate) {
            pop(alley); // Remove the target car
            found = true;
            printf("\n>> Retrieving Car #%d...\n", targetPlate);
            break;
        } else {
            printf(">> Moving Car #%d to the street temporarily...\n", currentCar.licensePlate);
            push(street, pop(alley));
            moves++;
        }
    }


    while (!isEmpty(street)) {
        push(alley, pop(street));
    }

    
    if (found) {
        float totalCost = BASE_FEE + (moves * MOVE_FEE);
        printf("\n--- BILLING RECEIPT ---\n");
        printf("Target Car: #%d\n", targetPlate);
        printf("Parking Fee: $%.2f\n", BASE_FEE);
        printf("Obstruction Fee (%d moves x $%.2f): $%.2f\n", moves, MOVE_FEE, (moves * MOVE_FEE));
        printf("TOTAL DUE: $%.2f\n", totalCost);
        printf("-----------------------\n");
    } else {
        printf("\nError: Car #%d not found in the alley!\n", targetPlate);
    }
}

// --- Main Driver Code ---

int main() {
    Stack alley; 
    Stack street;  

    initStack(&alley);
    initStack(&street);

    int choice;

    printf("=== VALET PARKING SIMULATION (STACKS) ===\n");

    while (1) {
        printf("\n1. Park a Car (PUSH)\n");
        printf("2. Retrieve a Car (POP specific element)\n");
        printf("3. View Alley\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                parkCar(&alley);
                break;
            case 2:
                retrieveCar(&alley, &street); 
                break;
            case 3:
                displayAlley(&alley);
                break;
            case 4:
                printf("Exiting simulation...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}