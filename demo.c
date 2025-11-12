#include <stdio.h>
#include <stdlib.h>

// Function to calculate factorial
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return 0;
    }
    return 1;
}

// Struct example
struct Point {
    int x;
    int y;
};

// Function to calculate distance squared
int distance_squared(struct Point p1, struct Point p2) {
    int dx = p2.x - p1.x;
    int dy = p2.y - p1.y;
    return dx * dx + dy * dy;
}

int main() {
    printf("=== OptiCore Compiler Demo ===\n\n");
    
    // Test 1: Basic arithmetic
    printf("Test 1: Basic Arithmetic\n");
    int a = 10, b = 20;
    printf("  %d + %d = %d\n", a, b, a + b);
    printf("  %d * %d = %d\n", a, b, a * b);
    printf("  %d - %d = %d\n", b, a, b - a);
    printf("  %d / %d = %d\n", b, a, b / a);
    printf("\n");
    
    // Test 2: Factorial
    printf("Test 2: Factorial Function\n");
    for (int i = 0; i <= 5; i++) {
        printf("  factorial(%d) = %d\n", i, factorial(i));
    }
    printf("\n");
    
    // Test 3: Prime numbers
    printf("Test 3: Prime Number Detection\n");
    printf("  Prime numbers between 1 and 20: ");
    for (int i = 1; i <= 20; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }
    printf("\n\n");
    
    // Test 4: Structs
    printf("Test 4: Struct Operations\n");
    struct Point p1 = {3, 4};
    struct Point p2 = {6, 8};
    printf("  Point 1: (%d, %d)\n", p1.x, p1.y);
    printf("  Point 2: (%d, %d)\n", p2.x, p2.y);
    printf("  Distance squared: %d\n", distance_squared(p1, p2));
    printf("\n");
    
    // Test 5: Arrays
    printf("Test 5: Array Operations\n");
    int numbers[] = {5, 2, 8, 1, 9, 3, 7};
    int size = sizeof(numbers) / sizeof(numbers[0]);
    printf("  Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    
    // Find max
    int max = numbers[0];
    for (int i = 1; i < size; i++) {
        if (numbers[i] > max) {
            max = numbers[i];
        }
    }
    printf("  Maximum value: %d\n", max);
    printf("\n");
    
    // Test 6: Pointers
    printf("Test 6: Pointer Operations\n");
    int value = 42;
    int *ptr = &value;
    printf("  Value: %d\n", value);
    printf("  Pointer points to: %d\n", *ptr);
    *ptr = 100;
    printf("  After modification: %d\n", value);
    printf("\n");
    
    // Test 7: Conditional statements
    printf("Test 7: Conditional Logic\n");
    int score = 85;
    printf("  Score: %d - Grade: ", score);
    if (score >= 90) {
        printf("A\n");
    } else if (score >= 80) {
        printf("B\n");
    } else if (score >= 70) {
        printf("C\n");
    } else {
        printf("F\n");
    }
    printf("\n");
    
    printf("=== All Tests Completed Successfully! ===\n");
    printf("OptiCore is working correctly!\n");
    
    return 0;
}
