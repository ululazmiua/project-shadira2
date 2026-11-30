#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "data.h"
#include "baca.h"
#include "bubble_sort.h"
#include "binari.h"

int main() {
    char namaFile[100]; // menyimpan nama file
    char cari[100]; // menampung kata yang dicari
    int pilihan = 0;  
    int n; // jumlah data n yang mau ditampilin
    int sudahSimpan = 0; // penanda apakah data sudah disimpan ke file binari atau belum, 0 belum, 1 udah dibaca

    printf("Masukkan nama file input (txt): ");
    scanf("%s", namaFile);

    if (bacaFile(namaFile) == 0) {
        printf("File %s tidak bisa dibuka\n", namaFile);
        return 1;
    }

    urutkan();
    printf("File selesai dibaca. Total kata unik: %d\n", hitungTotal());

    while (pilihan != 4) {
        printf("\nPilihan:\n");
        printf("1) Simpan ke file binari\n");
        printf("2) Tampilkan maksimum n kata tiap abjad\n");
        printf("3) Cari kata\n");
        printf("4) Selesai\n");
        printf("Pilihan : ");

        if (scanf("%d", &pilihan) != 1) {
            break;   /* input bukan angka, keluar saja */
        }

        if (pilihan == 1) {
            if (simpanBinari() == 1) {
                sudahSimpan = 1;
                printf("Data berhasil disimpan di %s\n", NAMABIN);
            }
        }
        else if (pilihan == 2) {
            /* kalau belum disimpan, simpan dulu */
            if (sudahSimpan == 0) {
                sudahSimpan = simpanBinari();
            }
            n = 0;
            while (n < 1 || n > 20) {
                printf("Masukkan n (1-20): ");
                if (scanf("%d", &n) != 1) {
                    return 1;
                }
            }
            tampilkan(n);
        }
        else if (pilihan == 3) {
            if (sudahSimpan == 0) {
                sudahSimpan = simpanBinari();
            }
            printf("Masukkan kata yang dicari: ");
            scanf("%99s", cari);
            /* ubah ke huruf kecil dulu */
            for (int i = 0; i < strlen(cari); i++) {
                cari[i] = tolower((unsigned char)cari[i]);
            }
            cariKata(cari);
        }
        else if (pilihan == 4) {
            printf("Selesai\n");
        }
        else {
            printf("Pilihan tidak ada\n");
        }
    }

    return 0;
}

// gcc -Wall -o big main.c data.c baca.c bubble_sort.c binari.c