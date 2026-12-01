//
// Created by Philipp on 24.11.2026.
//
#include <stdio.h>

#define ANZAHL_MESSUNGEN 120

struct Messung {
    int minute;
    double temperatur;
    double heizleistung;
};

int main(void) {
    struct Messung messungen[ANZAHL_MESSUNGEN];

    double temperatur = 18.0;
    double sollwert = 22.0;
    double aussentemperatur = 10.0;

    double AktuellerFehler = 12.0;
    double AufsummierterFehler = 0.4;
    double FehlerAenderung = 4.0;

    double aufsummierterFehler = 0.0;
    double vorherigerFehler = 0.0;

    for (int minute = 0; minute < ANZAHL_MESSUNGEN; minute++) {
        double fehler = sollwert - temperatur;

        aufsummierterFehler += fehler;
        double fehlerAenderung = fehler - vorherigerFehler;

        double heizleistung = AktuellerFehler * fehler
                             + AufsummierterFehler * aufsummierterFehler
                             + FehlerAenderung * fehlerAenderung;

        /* Nur zwischen 0 und 100 */
        if (heizleistung > 100.0) {
            heizleistung = 100.0;
        }
        if (heizleistung < 0.0) {
            heizleistung = 0.0;
        }

        temperatur += 0.2 * (heizleistung / 100.0);
        temperatur -= 0.01 * (temperatur - aussentemperatur);

        messungen[minute].minute = minute + 1;
        messungen[minute].temperatur = temperatur;
        messungen[minute].heizleistung = heizleistung;

        vorherigerFehler = fehler;
    }

    FILE *datei = fopen("pid_ergebnis.csv", "w");
    if (datei == NULL) {
        printf("Die CSV-Datei konnte nicht erstellt werden.\n");
        return 1;
    }

    fprintf(datei, "Minute;Temperatur;Heizleistung\n");
    for (int i = 0; i < ANZAHL_MESSUNGEN; i++) {
        fprintf(datei, "%d;%.2f;%.2f\n",
                messungen[i].minute,
                messungen[i].temperatur,
                messungen[i].heizleistung);
    }

    fclose(datei);
    printf("Fertig. Die Ergebnisse stehen in pid_ergebnis.csv.\n");
    return 0;
}
