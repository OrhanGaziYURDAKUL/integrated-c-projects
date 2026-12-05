#include <stdio.h>

int main() {
    // --- 1. PIN DOGRULAMA ---
    int dogru_sifre = 1071;
    int girilen_sifre;
    int deneme_hakki = 3;

    do {
        printf("PIN kodunu gir (Kalan hak: %d): ", deneme_hakki);
        scanf("%d", &girilen_sifre);

        if (girilen_sifre == dogru_sifre) {
            printf("\nHos geldiniz.\n");
            break;
        } else {
            deneme_hakki--;
            if (deneme_hakki > 0) {
                printf("Hatali PIN! Tekrar deneyin.\n");
            }
        }
    } while (deneme_hakki > 0);

    // 3 hak da bittiyse programi sonlandir 
    if (deneme_hakki == 0 && girilen_sifre != dogru_sifre) {
        printf("\nCok fazla hatali deneme. Kartiniz bloke edildi!\n");
        return 0;
    }

    // --- 2.ATM ISLEMLERI VE DOSYA (DEKONT) SISTEMI ---
    double bakiye = 50000.0;
    double tutar;
    int secim;
    FILE *dosya;

    while (1) {
        printf("\n--- ATM MENUSU ---\n");
        printf("1. Bakiye Sorgula\n");
        printf("2. Para Yatir\n");
        printf("3. Para Cek\n");
        printf("4. Dekontlari Goruntule\n");
        printf("5. Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        if (secim == 5) {
            printf("Kartiniz iade edildi.\n");
            break;
        }

        switch (secim) {
            case 1:
                printf("Mevcut Bakiyeniz: %.2f TL\n", bakiye);
                break;

            case 2:
                printf("Yatirilacak tutar: ");
                scanf("%lf", &tutar);
                if (tutar > 0) {
                    bakiye += tutar;
                    printf("Islem basarili. Yeni bakiye: %.2f TL\n", bakiye);

                    dosya = fopen("dekont.txt", "a");
                    if (dosya != NULL) {
                        fprintf(dosya, "PARA YATIRMA | +%.2f TL | Guncel Bakiye: %.2f TL\n", tutar, bakiye);
                        fclose(dosya);
                    }
                } else {
                    printf("Hata: Gecersiz tutar!\n");
                }
                break;

            case 3:
                printf("Cekilecek tutar: ");
                scanf("%lf", &tutar);
                if (tutar > bakiye) {
                    printf("Hata: Yetersiz bakiye!\n");
                } else if (tutar <= 0) {
                    printf("Hata: Gecersiz tutar!\n");
                } else {
                    bakiye -= tutar;
                    printf("Paranizi aliniz. Kalan bakiye: %.2f TL\n", bakiye);

                    dosya = fopen("dekont.txt", "a");
                    if (dosya != NULL) {
                        fprintf(dosya, "PARA CEKME   | -%.2f TL | Guncel Bakiye: %.2f TL\n", tutar, bakiye);
                        fclose(dosya);
                    }
                }
                break;

            case 4:
                dosya = fopen("dekont.txt", "r");
                if (dosya != NULL) {
                    char satir[100];
                    printf("\n--- ISLEM GECMISI (DEKONTLAR) ---\n");
                    while (fgets(satir, sizeof(satir), dosya) != NULL) {
                        printf("%s", satir);
                    }
                    fclose(dosya);
                } else {
                    printf("Henuz kayitli bir dekont bulunamadi.\n");
                }
                break;

            default:
                printf("Gecersiz secim! Lutfen 1-5 arasi bir sayi girin.\n");
        }
    }

    return 0;
}