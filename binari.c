/* binari.c
   Simpan data ke file binari, baca lagi, tampilkan, dan cari kata */

#include <stdio.h>
#include <string.h>
#include "data.h"
#include "binari.h"


/* simpan ke file binari */
int simpanBinari() {
    FILE *f = fopen(NAMABIN, "wb");  // mode write binary
    int total;
    char huruf;

    if (f == NULL) {
        printf("File %s gagal dibuat\n", NAMABIN);
        return 0;
    }

    total = hitungTotal();
    fwrite(&total, sizeof(int), 1, f);       /* header */

    for (int h = 0; h < 26; h++) {
        huruf = 'a' + h; 
        fwrite(&huruf, sizeof(char), 1, f);
        fwrite(&jumlah[h], sizeof(int), 1, f);

        for (int i = 0; i < jumlah[h]; i++) {
            fwrite(&data[h][i].panjang, sizeof(int), 1, f);
            fwrite(data[h][i].kata, sizeof(char), data[h][i].panjang, f);
            fwrite(&data[h][i].frek, sizeof(int), 1, f);
        }
    }

    fclose(f);
    return 1;
}

/* baca file binari, tampilkan maksimal n kata tiap abjad */
void tampilkan(int n) {
    FILE *f = fopen(NAMABIN, "rb"); // mode read binary
    int total, jml, panjang, frek;
    char huruf;
    char kata[PANJANGMAX];

    if (f == NULL) {
        printf("File %s tidak bisa dibuka\n", NAMABIN);
        return;
    }

    fread(&total, sizeof(int), 1, f);

    for (int h = 0; h < 26; h++) {
        fread(&huruf, sizeof(char), 1, f);
        fread(&jml, sizeof(int), 1, f);

        printf("%c {", huruf);
        for (int i = 0; i < jml; i++) {
            fread(&panjang, sizeof(int), 1, f);
            fread(kata, sizeof(char), panjang, f);
            kata[panjang] = '\0';
            fread(&frek, sizeof(int), 1, f);

            /* semua kata tetap dibaca, tapi yang dicetak hanya n pertama */
            if (i < n) {
                if (i > 0) {
                    printf(", ");
                }
                printf("%s (%d)", kata, frek);
            }
        }
        printf("}\n");
    }

    printf("Total kata unik: %d\n", total);
    fclose(f);
}

/* cari kata di file binari, tampilkan frekuensi dan peringkatnya */
void cariKata(char *cari) {
    FILE *f = fopen(NAMABIN, "rb");
    int total, jml, panjang, frek;
    char huruf;
    char kata[PANJANGMAX];

    if (f == NULL) {
        printf("File %s tidak bisa dibuka\n", NAMABIN);
        return;
    }

    fread(&total, sizeof(int), 1, f);

    for (int h = 0; h < 26; h++) {
        fread(&huruf, sizeof(char), 1, f);
        fread(&jml, sizeof(int), 1, f);

        for (int i = 0; i < jml; i++) {
            fread(&panjang, sizeof(int), 1, f);
            fread(kata, sizeof(char), panjang, f);
            kata[panjang] = '\0';
            fread(&frek, sizeof(int), 1, f);

            if (strcmp(kata, cari) == 0) {
                printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n", cari, huruf, frek, i + 1);
                fclose(f);
                return;
            }
        }
    }

    printf("Kata %s tidak ada\n", cari);
    fclose(f);
}
