#include <stdio.h>
#include <math.h>
#include "userInteractions.h"

char noLimits(int num) {
    return 1;
}

char fnoLimits(float num) {
    return 1;
}

char dnoLimits(double num) {
    return 1;
}

float inputFloat(char* msg, char* limits, char (*isValid)(float)) {
    float num;
    char valid;

    do {
        printf("%s%s: ", msg, limits);
        scanf("%f", &num);

        valid = 1;
        if(getchar() != '\n') {
            printf("INVALID INPUT: not a number.\n\n");
            valid = 0;
            fflush(stdin);
        }
        else {
            if(isinf(num) || !isValid(num)) {
                printf("INVALID INPUT: out of bounds.\n\n");
                valid = 0;
            }
        }
    } while(!valid);

    return num;
}

double inputDouble(char* msg, char* limits, char (*isValid)(double )) {
    double num;
    char valid;

    do {
        printf("%s%s: ", msg, limits);
        scanf("%lf", &num);

        valid = 1;
        if(getchar() != '\n') {
            printf("INVALID INPUT: not a number.\n\n");
            valid = 0;
            fflush(stdin);
        }
        else {
            if(isinf(num) || !isValid(num)) {
                printf("INVALID INPUT: out of bounds.\n\n");
                valid = 0;
            }
        }
    } while(!valid);

    return num;
}

int inputInt(char* msg, char* limits, char (*isValid)(int)) {
    int num;
    char valid;

    do {
        printf("%s%s: ", msg, limits);
        scanf("%d", &num);

        valid = 1;
        if(getchar() != '\n') {
            printf("INVALID INPUT: not an integer.\n\n");
            valid = 0;
            fflush(stdin);
        }
        else {
            if(num == INT_MAX || num == INT_MIN || !isValid(num)) {
                printf("INVALID INPUT: out of bounds.\n\n");
                valid = 0;
            }
        }

    } while(!valid);

    return num;
}

char inputChar(char* msg, char* limits, char (*isValid)(char)) {
    char c;
    char valid;

    do {
        printf("%s%s: ", msg, limits);
        scanf("%c", &c);

        valid = 1;
        if(getchar() != '\n') {
            printf("INVALID INPUT: input a single character.\n\n");
            valid = 0;
            fflush(stdin);
        }
        else {
            if(!isValid(c)) {
                printf("INVALID INPUT: out of bounds.\n\n");
                valid = 0;
            }
        }

    } while(!valid);

    return c;
}

int inputString(char* str, char* msg, int maxSize, char (*validateString)(char[])) {
    char valid, line[maxSize+2];
    int size;

    do {
        line[maxSize + 1] = -1;
        printf("%s: ", msg);
        fgets(line, maxSize + 2, stdin);

        valid = 1;
        if (line[0] == '\n') {
            printf("Please enter something.\n\n");
            valid = 0;
            continue;
        }
        if (line[maxSize] != '\n' && line[maxSize + 1] != -1) {
            printf("INVALID INPUT: too long\n\n");
            fflush(stdin);
            valid = 0;
            continue;
        }
        if (!validateString(line)) {
            printf("INVALID INPUT: banned characters.\n\n");
            valid = 0;
        }
    } while (!valid);

    size = 0;
    while(line[size++] != '\n');

    for(int i = 0; i < size-1; i++) {
        str[i] = line[i];
    }
    str[size-1] = '\000';

    return size;
}

void inputFloatArray(int n, float *arr, char* bounds,char (*isValid)(float)) {
    char valid;

    printf("\n  EVERY ELEMENT MUST BE IN RANGE %s\n\n", bounds);
    for(int i = 0; i < n; i++) {
        do {
            printf("  %d: ", i+1);
            scanf("%f", &arr[i]);

            valid = 1;
            if(getchar() != '\n') {
                printf("  INVALID INPUT: not a number.\n\n");
                valid = 0;
                fflush(stdin);
            }
            else {
                if(!isValid(arr[i])) {
                    printf("  INVALID INPUT: out of bounds.\n\n");
                    valid = 0;
                }
            }
        } while(!valid);
    }
}