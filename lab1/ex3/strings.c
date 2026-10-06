#include <stdio.h>

int main (){

    char first[100000];
    char second[100000];
    char name[100000];
    char str[100000];

    scanf("%s", first);
    scanf("%s", second);
    snprintf(str, sizeof(str), "%s", second);

    for (int i = 0; i < 100; i++){
        if (str[i] >= 97 && str[i] <= 122) str[i] = str[i] - 32;
    }
    printf("upper case: %s\n", str);

    snprintf(name, sizeof(name), "%s%s", first, second);
    printf("concat name: %s\n", name); 

    int year;
    scanf("%d", &year); //passing address. string (first,second,...) points to the first element of the array in the memory
    snprintf(name, sizeof(name), "%s %s %d", first, second, year);
    printf("name with year: %s\n", name);

    char scanfirst[100000], scansecond[100000];
    int scanyear;
    sscanf(name, "%s %s %d", scanfirst, scansecond, &scanyear);
    printf("scanned first: %s\n", scanfirst);
    printf("scanned second: %s\n", scansecond);
    printf("scanned year: %d\n", scanyear);

}