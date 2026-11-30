#ifndef DATA_H
#define DATA_H

#define MAXKATA 10000      /* maksimal kata unik per abjad */
#define PANJANGMAX 50      /* maksimal panjang satu kata */

struct Kata {
    char kata[PANJANGMAX];
    int panjang;
    int frek;
};

/* data[0] untuk huruf a, data[1] untuk huruf b, dst */
extern struct Kata data[26][MAXKATA];
extern int jumlah[26];     /* banyak kata unik tiap abjad */

void bersihkan(char *asal, char *hasil);
void tambahKata(char *kata);
int hitungTotal();

#endif
