/* src/buzdevigezegen.c */
#include "../include/buzdevigezegen.h"
#include <stdlib.h>
#include <stdio.h>

/**
* @file buzdevigezegen.c
* @description Buz devi gezegen yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

BuzDeviGezegen* buzdevigezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi) {
    BuzDeviGezegen* yeniGezegen = (BuzDeviGezegen*)malloc(sizeof(BuzDeviGezegen));
    if (!yeniGezegen) {
        fprintf(stderr, "Bellek ayrilamadi: buzdevigezegen_olustur\n");
        return NULL;
    }
    
    // Temel yapıyı başlat
    gezegen_temel_olustur(&yeniGezegen->temel, GEZEGEN_BUZ_DEVI, adi, gunSaatSayisi, baslangicTarihi);
    
    // Sanal fonksiyonları ata (polimorfizm benzetimi)
    yeniGezegen->temel.zamanIlerlet = buzdevigezegen_zaman_ilerlet;
    yeniGezegen->temel.yaslanmaOraniHesapla = buzdevigezegen_yaslanma_orani_hesapla;
    yeniGezegen->temel.serbetBirak = (GezegenSerbetBirakFonksiyonu)buzdevigezegen_serbest_birak;
    
    return yeniGezegen;
}

void buzdevigezegen_serbest_birak(BuzDeviGezegen* gezegen) {
    if (!gezegen) return;
    
    // Temel sınıf temizliği
    gezegen_temel_serbest_birak(&gezegen->temel);
    
    // Bu türe özgü temizlik (şu an yok)
    
    // Kendisini serbest bırak
    free(gezegen);
}

void buzdevigezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi) {
    if (!gezegen) return;
    
    // Gezegendeki zamanı ilerlet
    zaman_ilerlet(gezegen->mevcutZaman, saatSayisi, gezegen->gunSaatSayisi);
}

double buzdevigezegen_yaslanma_orani_hesapla(Gezegen* gezegen) {
    return 0.5; // Buz devi gezegenlerde yaşlanma orta hızda (0.5 - 2 kat yavaş)
}