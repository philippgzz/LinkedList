//
// Created by Philipp on 27.10.2026.
//

#include <stdio.h>
#include <stdbool.h>

int main(void) {
    FILE *datei = fopen("temperatur.csv", "w");

    if (datei == NULL) {
        printf("Die CSV-Datei konnte nicht geöffnet werden.\n");
        return 1;
    }

    fprintf(datei, "Minute,Temperatur,HeizungAn\n");
    
    double temperatur = 18.0;
    bool heizungAn = false;

    for (int minute = 0; minute < 1000; minute++) {
        double hysterese = 0.5;
        double sollwert = 22.0;
        if (temperatur < sollwert - hysterese) {
            heizungAn = true;
        } else {
            heizungAn = false;
        }

        if (heizungAn) {
            temperatur += 0.5;
        } else {
            temperatur -= 0.1;
        }

        printf("%d,%.1f,%d\n", minute, temperatur, heizungAn);
        fprintf(datei, "%d,%.1f,%d\n", minute, temperatur, heizungAn);
    }

    fclose(datei);
    return 0;
}