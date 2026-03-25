#include <stdio.h>
#include <string.h>

const char *menuFile = "menu.txt";
const char *bahanFile = "bahan.txt";

void updateHarga() {
    int id; float newPrice;
    printf("ID Menu: "); scanf("%d", &id);
    printf("Harga baru: "); scanf("%f", &newPrice);
    FILE *f = fopen(menuFile, "r");
    FILE *tmp = fopen("tmp.txt", "w");
    if (!f || !tmp) return;
    int mid; char name[50]; float price;
    while (fscanf(f, "%d|%[^|]|%f\n", &mid, name, &price) == 3) {
        if (mid == id) price = newPrice;
        fprintf(tmp, "%d|%s|%.2f\n", mid, name, price);
    }
    fclose(f); fclose(tmp);
    remove(menuFile);
    rename("tmp.txt", menuFile);
    puts("Harga menu diperbarui.");
}

void updateStok() {
    int id; float newStok;
    printf("ID Bahan: "); scanf("%d", &id);
    printf("Stok baru: "); scanf("%f", &newStok);
    FILE *f = fopen(bahanFile, "r");
    FILE *tmp = fopen("tmp.txt", "w");
    if (!f || !tmp) return;
    int bid; char name[50]; float stok, sat;
    while (fscanf(f, "%d|%[^|]|%f|%f\n", &bid, name, &stok, &sat) == 4) {
        if (bid == id) stok = newStok;
        fprintf(tmp, "%d|%s|%.2f|%.2f\n", bid, name, stok, sat);
    }
    fclose(f); fclose(tmp);
    remove(bahanFile);
    rename("tmp.txt", bahanFile);
    puts("Stok bahan diperbarui.");
}

int main() {
    int p;
    do {
        printf("\n1. Update Harga Menu\n2. Update Stok Bahan\n3. Keluar\nPilih: ");
        scanf("%d", &p);
        if (p == 1) updateHarga();
        else if (p == 2) updateStok();
        else if (p == 3) puts("Keluar.");
        else puts("Pilihan salah.");
        if (p != 3) { printf("Tekan Enter..."); getchar(); getchar(); }
    } while (p != 3);
    return 0;
}