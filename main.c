#include <stdio.h>
#include <conio.h>
#include <Windows.h>
#include "userInteractions.h"

#define ESC_CODE 27
#define FILE_NAME_MIN_LEN 1
#define FILE_NAME_MAX_LEN 10
#define RECORD_NAME_MAX_LEN 40
#define RECORD_NAME_MIN_LEN 1
#define MIN_AREA 1
#define MAX_AREA 10000
#define MIN_POPULATION 1
#define MAX_POPULATION 1000000000
#define UNSORTED -1
#define SORTED_NAME_ASCENDING 00
#define SORTED_NAME_DESCENDING 01
#define SORTED_AREA_ASCENDING 10
#define SORTED_AREA_DESCENDING 11
#define SORTED_POPULATION_ASCENDING 20
#define SORTED_POPULATION_DESCENDING 21
#define SIGNATURE_NAME "XKEx3PQxGBVkVmUu1BDRcgj0nGO9uhyXma855f3\000"
#define SIGNATURE_AREA 7126.386875
#define SIGNATURE_POPULATION 6214956
#define KEEP_AREA -1
#define KEEP_POPULATION -1
#define KEEP_NAME '-'
#define UP_LEFT_CORNER 218
#define UP_RIGHT_CORNER 191
#define DOWN_LEFT_CORNER 192
#define DOWN_RIGHT_CORNER 217
#define HORIZONTAL_LINE 196
#define VERTICAL_LINE 179
#define HORIZONTAL_DOWN_CONNECTOR 194
#define HORIZONTAL_UP_CONNECTOR 193
#define VERTICAL_LEFT_CONNECTOR 195
#define VERTICAL_RIGHT_CONNECTOR 180
#define CREST_CONNECTOR 197


typedef struct record {
    char name[RECORD_NAME_MAX_LEN];
    double area;
    int population;
} record;

FILE *fil;
char* name;

char validateName(char str[]) {
    int i = 0;
    while(str[i] != '\000') {
        if( !('a' <= str[i] && str[i] <= 'z') && !('A' <= str[i] && str[i] <= 'Z') && !('0' <= str[i] && str[i] <= '9') && str[i] != '\n' && str[i] != ' ') {
            return 0;
        }
        i++;
    }
    return 1;
}

char validateNameEdit(char str[]) {
    if(str[0] == KEEP_NAME) {
        return str[1] == '\n';
    }
    int i = 0;
    while(str[i] != '\000') {
        if( !('a' <= str[i] && str[i] <= 'z') && !('A' <= str[i] && str[i] <= 'Z') && !('0' <= str[i] && str[i] <= '9') && str[i] != '\n' && str[i] != ' ') {
            return 0;
        }
        i++;
    }
    return 1;
}

char validateArea(double num) {
    return MIN_AREA <= num && num <= MAX_AREA;
}

char validateAreaEdit(double num) {
    return MIN_AREA <= num && num <= MAX_AREA || num == KEEP_AREA;
}

char validatePopulation(int num) {
    return MIN_POPULATION <= num && num <= MAX_POPULATION;
}

char validatePopulationEdit(int num) {
    return MIN_POPULATION <= num && num <= MAX_POPULATION || num == KEEP_POPULATION;
}

char validateMode(int num) {
    return num == 0 || num == 1;
}

char validateSortBy(int num) {
    return num == 0 || num == 1 || num == 2;
}

void waitESC() {
    printf("Press ESC to return to the main menu...");
    while(getch() != ESC_CODE);
}

char checkSignature(char* fileName) {
    record rec;

    fil = fopen(fileName, "rb");
    if(fil == NULL) {
        printf("ERROR: file doesn\'t exist.\n\n");
        return 0;
    }

    fread(&rec, sizeof(record), 1, fil);
    if(strcmp(rec.name, SIGNATURE_NAME) != 0 && rec.area != SIGNATURE_AREA && rec.population != SIGNATURE_POPULATION) {
        printf("ERROR: file lacks signature.\n\n");
        return 0;
    }

    fclose(fil);
    return 1;
}

char getName(char* s) {
    char *str;
    int strSize;

    str = (char*) calloc(FILE_NAME_MAX_LEN+1, sizeof(char));
    if(str == NULL) {
        printf("ERROR: couldn't allocate memory for name.\n");
        return 0;
    }
    printf("!!!NAME MUST ONLY CONTAIN ENGLISH LETTERS, DIGITS AND SPACES!!!\n\n");
    strSize = inputString(str, "Enter name of your file("TO_STRING(FILE_NAME_MIN_LEN)" - "TO_STRING(FILE_NAME_MAX_LEN)" characters)", FILE_NAME_MAX_LEN, validateName);


    for(int i = 0; i < strSize; i++) {
        s[i] = str[i];
    }
    free(str);

    s[strSize-1] = '.';
    s[strSize] = 'd';
    s[strSize+1] = 'a';
    s[strSize+2] = 't';
    s[strSize+3] = '\000';

    return 1;
}

int getSize() {
    int size, pos;

    fil = fopen(name, "rb");
    fseek(fil, 0, SEEK_END);
    pos = ftell(fil);
    size = pos / sizeof(record);
    fclose(fil);

    return size-1;
}

void openFile() {
    printf("---------Open a file---------\n\n");

    if(getName(name) == 0) {
        waitESC();
        return;
    }
    if(checkSignature(name) == 0) {
        name[0] = '-';
        name[1] = '\000';
        waitESC();
        return;
    }

    printf("Success!\n");
    waitESC();
}

void createFile() {
    printf("---------Create a file---------\n\n");

    if(getName(name) == 0) {
        waitESC();
        return;
    }
    if(fopen(name, "rb") != NULL) {
        printf("ERROR: file already exists.\n\n");
        fclose(fil);
        waitESC();
        return;
    }

    fil = fopen(name, "wb");
    if(fil == NULL) {
        printf("ERROR: can't create a file.\n");
        waitESC();
        return;
    }

    record signatureRecord = {SIGNATURE_NAME, SIGNATURE_AREA, SIGNATURE_POPULATION};
    fwrite(&signatureRecord, sizeof(record), 1, fil);

    fclose(fil);

    printf("\nFile \"%s\" has been created successfully!\n", name);
    waitESC();
}

void readFile() {
    printf("---------Read from a file---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    record rec;
    int size = getSize();
    if(size == 0) {
        printf("File is empty.\n");
        waitESC();
        return;
    }

    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file.\n");
        waitESC();
        return;
    }


    printf("\n\t%c", UP_LEFT_CORNER);
    for(int i = 0; i < 5; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_DOWN_CONNECTOR);
    for(int i = 0; i < 40; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_DOWN_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_DOWN_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", UP_RIGHT_CORNER);

    printf("\t%c  N  %c                  name                  %c    area    %c population %c\n", VERTICAL_LINE, VERTICAL_LINE, VERTICAL_LINE, VERTICAL_LINE, VERTICAL_LINE);

    printf("\t%c", VERTICAL_LEFT_CONNECTOR);
    for(int i = 0; i < 5; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", CREST_CONNECTOR);
    for(int i = 0; i < 40; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", CREST_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", CREST_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", VERTICAL_RIGHT_CONNECTOR);

    fseek(fil, sizeof(record), SEEK_SET);
    for(int i = 1; i <= size; i++) {
        fread(&rec, sizeof(record), 1, fil);

        printf("\t%c%5d%c%40s%c%12g%c%12d%c\n", VERTICAL_LINE, i, VERTICAL_LINE, rec.name, VERTICAL_LINE, rec.area, VERTICAL_LINE, rec.population, VERTICAL_LINE);
        if(i != size) {
            printf("\t%c", VERTICAL_LEFT_CONNECTOR);
            for (int j = 0; j < 5; j++) {
                printf("%c", HORIZONTAL_LINE);
            }
            printf("%c", CREST_CONNECTOR);
            for (int j = 0; j < 40; j++) {
                printf("%c", HORIZONTAL_LINE);
            }
            printf("%c", CREST_CONNECTOR);
            for (int j = 0; j < 12; j++) {
                printf("%c", HORIZONTAL_LINE);
            }
            printf("%c", CREST_CONNECTOR);
            for (int j = 0; j < 12; j++) {
                printf("%c", HORIZONTAL_LINE);
            }
            printf("%c\n", VERTICAL_RIGHT_CONNECTOR);
        }
    }

    printf("\t%c", DOWN_LEFT_CORNER);
    for(int i = 0; i < 5; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_UP_CONNECTOR);
    for(int i = 0; i < 40; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_UP_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c", HORIZONTAL_UP_CONNECTOR);
    for(int i = 0; i < 12; i++) {
        printf("%c", HORIZONTAL_LINE);
    }
    printf("%c\n", DOWN_RIGHT_CORNER);
    fclose(fil);


    printf("\n");
    waitESC();
}

void deleteFile() {
    printf("---------Delete a file---------\n\n");

    char* deleteName = (char*) calloc(FILE_NAME_MAX_LEN+4, sizeof(char));
    if(deleteName == NULL) {
        printf("ERROR: couldn't allocate memory.\n");
        waitESC();
    }
    if(getName(deleteName) == 0) {
        waitESC();
        return;
    }
    if(checkSignature(deleteName) == 0) {
        waitESC();
        return;
    }

    if(remove(deleteName) == 0) {
        printf("Deleted file successfully!\n");
    } else {
        printf("ERROR: can't delete a file.\n");
    }

    free(deleteName);
    waitESC();
}

void addRecord() {
    printf("---------Add a record---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    fil = fopen(name, "ab");
    if(fil == NULL) {
        printf("ERROR: can't open a file in append mode.\n");
        waitESC();
        return;
    }

    record rec;
    do {
        inputString(rec.name, "Enter region name("TO_STRING(RECORD_NAME_MIN_LEN)" - "TO_STRING(RECORD_NAME_MAX_LEN)" characters)", RECORD_NAME_MAX_LEN, validateName);
        rec.area = inputDouble("Enter area", "("TO_STRING(MIN_AREA)" - "TO_STRING(MAX_AREA)")", validateArea);
        rec.population = inputInt("Enter population", "("TO_STRING(MIN_POPULATION)" - "TO_STRING(MAX_POPULATION)")", validatePopulation);

        fwrite(&rec, sizeof(record), 1, fil);
        printf("\nRecord has been successfully added!\n");

        printf("Press ESC to exit, any key to continue.\n\n");
    } while(getch() != ESC_CODE);

    fclose(fil);
}

void readRecord() {
    printf("---------Read a record---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    int size, recordIdx;
    size = getSize();
    if(size == 0) {
        printf("File is empty.\n");
        waitESC();
        return;
    }

    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file in read mode.\n");
        waitESC();
        return;
    }

    do {
        recordIdx = inputInt("Enter index of record you want to read", "", noLimits);
        if(!(1 <= recordIdx && recordIdx <= size)) {
            printf("INVALID INPUT: record with given index doesn't exits.\n\n");
        }
    } while(!(1 <= recordIdx && recordIdx <= size));

    record rec;

    fseek(fil, (recordIdx)*sizeof(record), SEEK_SET);
    fread(&rec, sizeof(record), 1, fil);
    printf("\nName: %s\n", rec.name);
    printf("Area: %g\n", rec.area);
    printf("Population: %d\n\n", rec.population);
    fclose(fil);

    waitESC();
}

void editRecord() {
    printf("---------Edit a record---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    int size, recordIdx;
    record rec, consoleInputRec;

    size = getSize();
    if(size == 0) {
        printf("File is empty.\n");
        waitESC();
        return;
    }

    fil = fopen(name, "r+b");
    if(fil == NULL) {
        printf("ERROR: can't open a file in edit mode.\n");
        waitESC();
        return;
    }

    do {
        recordIdx = inputInt("Enter index of record you want to edit", "", noLimits);
        if(!(1 <= recordIdx && recordIdx <= size)) {
            printf("INVALID INPUT: record with given index doesn't exits.\n\n");
        }
    } while(!(1 <= recordIdx && recordIdx <= size));

    fseek(fil, (recordIdx)*sizeof(record), SEEK_SET);
    fread(&rec, sizeof(record), 1, fil);

    printf("\nBefore editing:\n");
    printf("\tName: %s\n", rec.name);
    printf("\tArea: %g\n", rec.area);
    printf("\tPopulation: %d\n\n", rec.population);
    printf("\n!!!TO KEEP NAME WRITE \"-\", FOR POPULATION AND AREA \"-1\"!!!\n\n");

    inputString(consoleInputRec.name, "Enter region name("TO_STRING(RECORD_NAME_MIN_LEN)" - "TO_STRING(RECORD_NAME_MAX_LEN)" characters)", RECORD_NAME_MAX_LEN, validateNameEdit);
    consoleInputRec.area = inputDouble("Enter area", "("TO_STRING(MIN_AREA)" - "TO_STRING(MAX_AREA)")", validateAreaEdit);
    consoleInputRec.population = inputInt("Enter population", "("TO_STRING(MIN_POPULATION)" - "TO_STRING(MAX_POPULATION)")", validatePopulationEdit);

    if(consoleInputRec.name[0] != KEEP_NAME) {
        strcpy(rec.name, consoleInputRec.name);
    }
    if(consoleInputRec.area != KEEP_AREA) {
        rec.area = consoleInputRec.area;
    }
    if(consoleInputRec.population != KEEP_POPULATION) {
        rec.population = consoleInputRec.population;
    }

    fseek(fil, (recordIdx)*sizeof(record), SEEK_SET);
    fwrite(&rec, sizeof(record), 1, fil);
    fclose(fil);

    printf("\nRecord has been edited successfully!\n");
    waitESC();
}

char compareNames(int idx1, int idx2) {
    record rec1, rec2;

    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file.\n");
        waitESC();
        return -2;
    }
    fseek(fil, (idx1)*sizeof(record), SEEK_SET);
    fread(&rec1, sizeof(record), 1, fil);
    fseek(fil, (idx2)*sizeof(record), SEEK_SET);
    fread(&rec2, sizeof(record), 1, fil);
    fclose(fil);

    if(strcmp(rec1.name, rec2.name) == 0) {
        return -1;
    }
    return strcmp(rec1.name, rec2.name) > 0;
}

char compareAreas(int idx1, int idx2) {
    record rec1, rec2;

    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file.\n");
        waitESC();
        return -2;
    }
    fseek(fil, (idx1)*sizeof(record), SEEK_SET);
    fread(&rec1, sizeof(record), 1, fil);
    fseek(fil, (idx2)*sizeof(record), SEEK_SET);
    fread(&rec2, sizeof(record), 1, fil);
    fclose(fil);

    if(rec1.area == rec2.area) {
        return -1;
    }
    return rec1.area > rec2.area;
}

char comparePopulation(int idx1, int idx2) {
    record rec1, rec2;

    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file.\n");
        waitESC();
        return -2;
    }
    fseek(fil, (idx1)*sizeof(record), SEEK_SET);
    fread(&rec1, sizeof(record), 1, fil);
    fseek(fil, (idx2)*sizeof(record), SEEK_SET);
    fread(&rec2, sizeof(record), 1, fil);
    fclose(fil);

    if(rec1.population == rec2.population) {
        return -1;
    }
    return rec1.population > rec2.population;
}

char swapRecords(int idx1, int idx2) {
    record rec1, rec2;

    fil = fopen(name, "r+b");
    if(fil == NULL) {
        return -1;
    }
    fseek(fil, (idx1)*sizeof(record), SEEK_SET);
    fread(&rec1, sizeof(record), 1, fil);
    fseek(fil, (idx2)*sizeof(record), SEEK_SET);
    fread(&rec2, sizeof(record), 1, fil);

    fseek(fil, (idx1)*sizeof(record), SEEK_SET);
    fwrite(&rec2, sizeof(record), 1, fil);
    fseek(fil, (idx2)*sizeof(record), SEEK_SET);
    fwrite(&rec1, sizeof(record), 1, fil);
    fclose(fil);

    return 1;
}


void sortRecords() {
    printf("---------Sort all records---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    int size = getSize(), mode, sortBy;
    if(size == 0) {
        printf("File is empty.\n");
        waitESC();
        return;
    }

    mode = inputInt("Enter mode", "(0 - ascending, 1 - descending)", validateMode);
    sortBy = inputInt("Sort by", "(0 - name, 1 - area, 2 - population)", validateSortBy);

    for(int i = 1; i <= size-1; i++) {
        for(int j = i+1; j <= size; j++) {
            switch(sortBy) {
                case 0:
                    if((mode == 0) ? compareNames(i, j) : compareNames(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                            return;
                        }
                    }
                    break;
                case 1:
                    if((mode == 0) ? compareAreas(i, j) : compareAreas(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                            return;
                        }
                    }
                    break;
                case 2:
                    if((mode == 0) ? comparePopulation(i, j) : comparePopulation(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                            return;
                        }
                    }
                    break;
                default:
                    printf("UNEXPECTED ERROR.\n");
                    waitESC();
                    return;
            }

        }
    }

    printf("\nRecords have been sorted successfully!\n");
    waitESC();
}

char isSorted() {
    int size = getSize();
    char direction, flag;

    if(size < 2) {
        printf("Records are sorted by name in ascending order.\n");
        return SORTED_NAME_ASCENDING;
    }

    // checking by name
    direction = compareNames(1, 2);

    flag = 0;
    for(int i = 3; i <= size; i++) {
        if(direction == -1) {
            direction = compareNames(i-1, i);
            continue;
        }
        if(compareNames(i-1, i) != direction && compareNames(i-1, i) != -1) {
            flag = 1;
        }
    }

    if(flag == 0) {
        if(direction == 0 || direction == -1) {
            printf("Records are sorted by name in ascending order.\n");
            return SORTED_NAME_ASCENDING;
        } else {
            printf("Records are sorted by name in descending order.\n");
            return SORTED_NAME_DESCENDING;
        }
    }

    // checking by area
    direction = compareAreas(1, 2);

    flag = 0;
    for(int i = 3; i <= size; i++) {
        if(direction == -1) {
            direction = compareAreas(i-1, i);
            continue;
        }
        if(compareAreas(i-1, i) != direction && compareAreas(i-1, i) != -1) {
            flag = 1;
        }
    }

    if(flag == 0) {
        if(direction == 0 || direction == -1) {
            printf("Records are sorted by area in ascending order.\n");
            return SORTED_AREA_ASCENDING;
        } else {
            printf("Records are sorted by area in descending order.\n");
            return SORTED_AREA_DESCENDING;
        }
    }

    // checking by population
    direction = comparePopulation(1, 2);

    flag = 0;
    for(int i = 3; i <= size; i++) {
        if(direction == -1) {
            direction = compareAreas(i-1, i);
            continue;
        }
        if(comparePopulation(i-1, i) != direction && comparePopulation(i-1, i) != -1) {
            flag = 1;
        }
    }

    if(flag == 0) {
        if(direction == 0 || direction == -1) {
            printf("Records are sorted by population in ascending order.\n");
            return SORTED_POPULATION_ASCENDING;
        } else {
            printf("Records are sorted by area in descending order.\n");
            return SORTED_POPULATION_DESCENDING;
        }
    }

    printf("Records are not sorted.\n");
    return UNSORTED;
}

void pasteRecord() {
    printf("---------Paste a record---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    int sortBy = isSorted(), mode, size = getSize()+1;

    fil = fopen(name, "ab");
    if(fil == NULL) {
        printf("ERROR: can't open a file in append mode.\n");
        waitESC();
        return;
    }

    if(sortBy == UNSORTED) {
        if(inputInt("Would you like to sort records", "(0 - no, 1 - yes)", validateMode) == 0) {
            return;
        } else {
            mode = inputInt("Enter mode", "(0 - ascending, 1 - descending)", validateMode);
            sortBy = inputInt("Sort by", "(0 - name, 1 - area, 2 - population)", validateSortBy);
        }
    } else {
        mode = sortBy % 10;
        sortBy /= 10;
    }
    printf("\n");

    record rec;

    inputString(rec.name, "Enter region name("TO_STRING(RECORD_NAME_MIN_LEN)" - "TO_STRING(RECORD_NAME_MAX_LEN)" characters)", RECORD_NAME_MAX_LEN, validateName);
    rec.area = inputDouble("Enter area", "("TO_STRING(MIN_AREA)" - "TO_STRING(MAX_AREA)")", validateArea);
    rec.population = inputInt("Enter population", "("TO_STRING(MIN_POPULATION)" - "TO_STRING(MAX_POPULATION)")", validatePopulation);


    fwrite(&rec, sizeof(record), 1, fil);
    fclose(fil);

    for(int i = 1; i <= size-1; i++) {
        for(int j = i+1; j <= size; j++) {
            switch(sortBy) {
                case 0:
                    if((mode == 0) ? compareNames(i, j) : compareNames(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                        }
                    }
                    break;
                case 1:
                    if((mode == 0) ? compareAreas(i, j) : compareAreas(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                        }
                    }
                    break;
                case 2:
                    if((mode == 0) ? comparePopulation(i, j) : comparePopulation(j, i)) {
                        if(swapRecords(i, j) == -1) {
                            printf("ERROR: can't swap records.\n");
                            waitESC();
                        }
                    }
                    break;
                default:
                    printf("UNEXPECTED ERROR.\n");
                    waitESC();
                    return;
            }

        }
    }

    printf("\nRecord has been pasted successfully.\n");
    waitESC();
}

void deleteRecord() {
    printf("---------Delete a record---------\n\n");

    if(name[0] == '-') {
        printf("ERROR: open a file first.\n");
        waitESC();
        return;
    }

    int size, recordIdx;
    record rec;
    FILE *ftemp;

    size = getSize();
    if(size == 0) {
        printf("File is empty.\n");
        waitESC();
        return;
    }
    do {
        recordIdx = inputInt("Enter index of record you want to delete", "", noLimits);
        if(!(1 <= recordIdx && recordIdx <= size)) {
            printf("INVALID INPUT: record with given index doesn't exits.\n\n");
        }
    } while(!(1 <= recordIdx && recordIdx <= size));

    ftemp = fopen("_temp.dat", "wb");
    if(ftemp == NULL) {
        printf("ERROR: couldn't delete a record.\n");
        waitESC();
        return;
    }


    fil = fopen(name, "rb");
    if(fil == NULL) {
        printf("ERROR: can't open a file.\n");
        waitESC();
        return;
    }

    for(int i = 0; i <= size; i++) {
        fread(&rec, sizeof(record), 1, fil);
        if(i != recordIdx) {
            fwrite(&rec, sizeof(record), 1, ftemp);
        }
    }

    fclose(fil);
    fclose(ftemp);

    if(remove(name) == 0) {
        printf("\nRecord has been deleted successfully!\n");
        rename("_temp.dat", name);
    } else {
        printf("\nERROR: couldn't delete a record.\n");
        remove("_temp.dat");
    }

    waitESC();
}

int main() {
    char exit = 0, input;

    name = (char*) calloc(FILE_NAME_MAX_LEN+4, sizeof(char));
    if(name == NULL) {
        printf("ERROR: couldn't allocate memory.\n");
        getch();
        return 0;
    }
    name[0] = '-';
    name[1] = '\000';

    do {
        printf("\n\t-------------------------------MAIN MENU-------------------------------------------\n");
        printf("\t\t1: Create a file   \t4: Add a record \t7: Sort all records\n");
        printf("\t\t2: Read from a file\t5: Read a record\t8: Paste a record\n");
        printf("\t\t3: Delete a file   \t6: Edit a record\t9: Delete a record\n\n");
        printf("\t\t  ESC: Exit the program\t\t0: Open a file(current file: %s)\n", name);
        printf("\t-----------------------------------------------------------------------------------\n\n");

        printf("Choose an action...");

        do {
            input = getch();
        } while(!('0' <= input && input <= '9') && input != ESC_CODE);

        system("cls");
        switch(input) {
            case '0':
                openFile();
                break;
            case '1':
                createFile();
                break;
            case '2':
                readFile();
                break;
            case '3':
                deleteFile();
                break;
            case '4':
                addRecord();
                break;
            case '5':
                readRecord();
                break;
            case '6':
                editRecord();
                break;
            case '7':
                sortRecords();
                break;
            case '8':
                pasteRecord();
                break;
            case '9':
                deleteRecord();
                break;
            case ESC_CODE:
                exit = 1;
                break;
            default:
                printf("UNEXPECTED ERROR.\n");
                break;
        }
        system("cls");
    } while(!exit);
    return 0;
}
