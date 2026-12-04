#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Buku {
    int nomor;
    char judul[100];
    char penulis[100];
    char status[20];
};

struct Buku buku[10];

int jumlahBuku = 0;
int nomorBerikutnya = 1;

void inputTeks(char teks[]) {
    fgets(teks, 100, stdin);
    teks[strcspn(teks, "\n")] = '\0';
}

int cariBuku(char kataKunci[]) {
    char nomor[20];

    for (int i = 0; i < jumlahBuku; i++) {
        sprintf(nomor, "%d", buku[i].nomor);

        if (strcmp(nomor, kataKunci) == 0 ||
            strcmp(buku[i].judul, kataKunci) == 0) {
            return i;
        }
    }

    return -1;
}

void tambahBuku() {
    if (jumlahBuku >= 10) {
        printf("Kapasitas buku sudah penuh!\n");
        return;
    }

    printf("Masukkan judul buku: ");
    inputTeks(buku[jumlahBuku].judul);

    printf("Masukkan nama penulis: ");
    inputTeks(buku[jumlahBuku].penulis);

    buku[jumlahBuku].nomor = nomorBerikutnya++;
    strcpy(buku[jumlahBuku].status, "Tersedia");

    printf("Buku berhasil ditambahkan!\n");
    printf("Nomor buku: %d\n", buku[jumlahBuku].nomor);

    jumlahBuku++;
}

void tampilkanBuku() {
    if (jumlahBuku == 0) {
        printf("Belum ada data buku.\n");
        return;
    }

    printf("\n===== DAFTAR BUKU =====\n");

    for (int i = 0; i < jumlahBuku; i++) {
        printf("Nomor   : %d\n", buku[i].nomor);
        printf("Judul   : %s\n", buku[i].judul);
        printf("Penulis : %s\n", buku[i].penulis);
        printf("Status  : %s\n", buku[i].status);
        printf("-----------------------\n");
    }
}

void cariDataBuku() {
    char kataKunci[100];

    printf("Masukkan nomor atau judul buku: ");
    inputTeks(kataKunci);

    int posisi = cariBuku(kataKunci);

    if (posisi != -1) {
        printf("\nBuku ditemukan!\n");
        printf("Nomor   : %d\n", buku[posisi].nomor);
        printf("Judul   : %s\n", buku[posisi].judul);
        printf("Penulis : %s\n", buku[posisi].penulis);
        printf("Status  : %s\n", buku[posisi].status);
    } else {
        printf("Buku tidak ditemukan.\n");
    }
}

void ubahBuku() {
    char kataKunci[100];

    printf("Masukkan nomor atau judul buku: ");
    inputTeks(kataKunci);

    int posisi = cariBuku(kataKunci);

    if (posisi != -1) {
        printf("Masukkan judul baru: ");
        inputTeks(buku[posisi].judul);

        printf("Masukkan nama penulis baru: ");
        inputTeks(buku[posisi].penulis);

        printf("Data buku berhasil diubah!\n");
    } else {
        printf("Buku tidak ditemukan.\n");
    }
}

void hapusBuku() {
    char kataKunci[100];

    printf("Masukkan nomor atau judul buku: ");
    inputTeks(kataKunci);

    int posisi = cariBuku(kataKunci);

    if (posisi == -1) {
        printf("Buku tidak ditemukan.\n");
    } else if (strcmp(buku[posisi].status, "Dipinjam") == 0) {
        printf("Buku sedang dipinjam, tidak bisa dihapus!\n");
    } else {
        for (int i = posisi; i < jumlahBuku - 1; i++) {
            buku[i] = buku[i + 1];
        }

        jumlahBuku--;

        printf("Buku berhasil dihapus!\n");
    }
}

void pinjamBuku() {
    char kataKunci[100];

    printf("Masukkan nomor atau judul buku: ");
    inputTeks(kataKunci);

    int posisi = cariBuku(kataKunci);

    if (posisi == -1) {
        printf("Buku tidak ditemukan.\n");
    } else if (strcmp(buku[posisi].status, "Dipinjam") == 0) {
        printf("Buku sedang dipinjam!\n");
    } else {
        strcpy(buku[posisi].status, "Dipinjam");
        printf("Buku berhasil dipinjam!\n");
    }
}

void kembalikanBuku() {
    char kataKunci[100];

    printf("Masukkan nomor atau judul buku: ");
    inputTeks(kataKunci);

    int posisi = cariBuku(kataKunci);

    if (posisi == -1) {
        printf("Buku tidak ditemukan.\n");
    } else if (strcmp(buku[posisi].status, "Tersedia") == 0) {
        printf("Buku belum dipinjam!\n");
    } else {
        strcpy(buku[posisi].status, "Tersedia");
        printf("Buku berhasil dikembalikan!\n");
    }
}

int main() {
    int pilihan;

    do {
        printf("\n================================\n");
        printf("     APLIKASI PERPUSTAKAAN MINI\n");
        printf("================================\n");
        printf("1. Tambah Buku\n");
        printf("2. Tampilkan Buku\n");
        printf("3. Cari Buku\n");
        printf("4. Ubah Buku\n");
        printf("5. Hapus Buku\n");
        printf("6. Peminjaman Buku\n");
        printf("7. Pengembalian Buku\n");
        printf("8. Keluar\n");
        printf("================================\n");
        printf("Pilih menu: ");

        char masukan[20];
        inputTeks(masukan);
        pilihan = atoi(masukan);

        switch (pilihan) {
            case 1:
                tambahBuku();
                break;

            case 2:
                tampilkanBuku();
                break;

            case 3:
                cariDataBuku();
                break;

            case 4:
                ubahBuku();
                break;

            case 5:
                hapusBuku();
                break;

            case 6:
                pinjamBuku();
                break;

            case 7:
                kembalikanBuku();
                break;

            case 8:
                printf("Terima kasih telah menggunakan aplikasi!\n");
                break;

            default:
                printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 8);

    return 0;
}