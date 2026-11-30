#include <stdio.h>
#include <string.h>
#include "data.h"
#include "baca.h"

char baris[1000000];     // variable penampungan untuk baris yang dibaca
char bersih[PANJANGMAX];   // variable penampungan untuk kata yang bersih


// ditokenisasi, 
void prosesBaris(char *teks) {
    char *token = strtok(teks, " \t\n");

    while (token != NULL) {
        /* kata yang terlalu panjang dilewati */
        if (strlen(token) < PANJANGMAX) {
            bersihkan(token, bersih);
            if (strlen(bersih) >= 4) {
                tambahKata(bersih);
            }
        }
        token = strtok(NULL, " \t\n"); // lanjut ke token selanjutnya
    }
}

/* baca file baris per baris, ambil yang di dalam <body> saja */
int bacaFile(char *namaFile) {
    FILE *f = fopen(namaFile, "r");
    char *mulai; // pointer ke awal teks yang mau dibaca
    char *akhir; // pointer ke posisi tag penutup 
    int dalamBody = 0;  // penanda apakah sedang dalam <body> atau tidak, 0 belum, 1 iya

    if (f == NULL) {
        return 0;
    }

    while (fgets(baris, sizeof(baris), f) != NULL) {
        mulai = baris;

        if (dalamBody == 0) {
            mulai = strstr(baris, "<body>"); // strstr(dibaris_mana, kata_yang_dicari) => mengembalikan pointer ke posisi kata tersebut jika ada, null jika tidak ada
            if (mulai == NULL) {
                continue;   /* tidak ada body di baris ini */
            }
            mulai = mulai + strlen("<body>");
            dalamBody = 1;
        }

        akhir = strstr(mulai, "</body>");
        if (akhir != NULL) {
            *akhir = '\0';  // jika ditemukan, maka potong/tutup dengan null terminator
            dalamBody = 0;
        }

        prosesBaris(mulai);
    }

    fclose(f);
    return 1;
}
