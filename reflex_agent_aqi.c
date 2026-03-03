#include <stdio.h>
#include <string.h>

int main() {
    FILE *file;
    char pollutant[10];
    int value;
    int aqi = 0;

    file = fopen("aqi.txt", "r");

    if (file == NULL) {
        printf("File not found!\n");
        return 1;
    }

    while (fscanf(file, "%s %d", pollutant, &value) != EOF) {

        if (strcmp(pollutant, "PM25") == 0) {
            if (value <= 50) aqi = 50;
            else if (value <= 100) aqi = 100;
            else if (value <= 200) aqi = 200;
            else aqi = 300;
        }
    }

    fclose(file);

    printf("AQI Value: %d\n", aqi);

    if (aqi <= 50) printf("Good Air Quality\n");
    else if (aqi <= 100) printf("Moderate\n");
    else if (aqi <= 200) printf("Unhealthy\n");
    else printf("Very Unhealthy\n");

    return 0;
}
