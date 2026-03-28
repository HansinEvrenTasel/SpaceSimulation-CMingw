/* src/main.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/simulasyon.h"

/**
* @file main.c
* @description Programin giris noktasi
* @assignment Odev 2
* @date 18.05.2025
* @author Hansın Evren Taşel
*/

int main(int argc, char *argv[]) {
    char *gezegenlerDosyaYolu = "data/Gezegenler.txt";
    char *araclarDosyaYolu = "data/Araclar.txt";
    char *kisilerDosyaYolu = "data/Kisiler.txt";
    
    // Eger kullanici komut satirindan dosya yolu belirttiyse onlari kullan
    if (argc >= 4) {
        gezegenlerDosyaYolu = argv[1];
        araclarDosyaYolu = argv[2];
        kisilerDosyaYolu = argv[3];
    }
    
    // Simulasyonu olustur
    Simulasyon *simulasyon = simulasyon_olustur(gezegenlerDosyaYolu, araclarDosyaYolu, kisilerDosyaYolu);
    if (!simulasyon) {
        fprintf(stderr, "Simulasyon olusturulamadi!\n");
        return EXIT_FAILURE;
    }
    
    // Ekran güncelleme adım sayısını kullanıcıdan al
    int guncelleme_adimi = 1; // Varsayılan değer
    printf("Ekran Guncelleme Adimi (kac simulasyon saatinde bir, varsayilan: 1): ");
    char input[256];
    if (fgets(input, sizeof(input), stdin)) {
        input[strcspn(input, "\n")] = '\0'; // Yeni satir karakterini kaldir
        if (strlen(input) > 0) {
            int girilen = atoi(input);
            if (girilen > 0) {
                guncelleme_adimi = girilen;
            } else {
                printf("Gecersiz deger, varsayilan guncelleme adimi kullanilacak: 1\n");
            }
        }
    }
    
    // Simülasyon hızını kullanıcıdan al
    int simulasyon_hizi = 1; // Varsayılan değer
    printf("Simulasyon Hizi (her adimda kac saat ilerlesin, varsayilan: 1): ");
    if (fgets(input, sizeof(input), stdin)) {
        input[strcspn(input, "\n")] = '\0'; // Yeni satir karakterini kaldir
        if (strlen(input) > 0) {
            int girilen = atoi(input);
            if (girilen > 0) {
                simulasyon_hizi = girilen;
            } else {
                printf("Gecersiz deger, varsayilan simulasyon hizi kullanilacak: 1\n");
            }
        }
    }
    
    // Simulasyon ayarlarini yap
    simulasyon_ekran_guncelleme_frekansi_ayarla(simulasyon, guncelleme_adimi);
    simulasyon_hizini_ayarla(simulasyon, simulasyon_hizi);
    
    // Simulasyonu calistir
    simulasyon_calistir(simulasyon);
    
    // Bellek temizleme
    simulasyon_serbest_birak(simulasyon);
    
    return EXIT_SUCCESS;
}