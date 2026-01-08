#define INT_MAX 2147483647
#define INT_MIN -2147483648

#define TO_STRING_HELPER(X) #X
#define TO_STRING(X) TO_STRING_HELPER(X)

extern float inputFloat(char*, char*, char (*)(float));
extern double inputDouble(char*, char*, char (*)(double));
extern int inputInt(char*, char*, char (*)(int));
extern char inputChar(char*, char*, char (*)(char));
extern int inputString(char*, char*, int, char (*)(char[]));
extern void inputFloatArray(int, float*, char*,char (*)(float));
extern char noLimits(int);
extern char fnoLimits(float);
extern char dnoLimits(double);
