/* src/cucegezegen.c */
#include "../include/cucegezegen.h"
#include <stdlib.h>
#include <stdio.h>

/**
* @file cucegezegen.c
* @description Cuce gezegen yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

CuceGezegen* cucegezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi) {
    CuceGezegen* yeniGezegen = (CuceGezegen*)malloc(sizeof(CuceGezegen));
    if (!yeniGezegen) {
        fprintf(stderr, "Bellek ayrilamadi: cucegezegen_olustur\n");
        return NULL;
    }
    
    // Temel yapıyı başlat
    gezegen_temel_olustur(&yeniGezegen->temel, GEZEGEN_CUCE, adi, gunSaatSayisi, baslangicTarihi);
    
    // Sanal fonksiyonları ata (polimorfizm benzetimi)
    yeniGezegen->temel.zamanIlerlet = cucegezegen_zaman_ilerlet;
    yeniGezegen->temel.yaslanmaOraniHesapla = cucegezegen_yaslanma_orani_hesapla;
    yeniGezegen->temel.serbetBirak = (GezegenSerbetBirakFonksiyonu)cucegezegen_serbest_birak;
    
    return yeniGezegen;
}

void cucegezegen_serbest_birak(CuceGezegen* gezegen) {
    if (!gezegen) return;
    
    // Temel sınıf temizliği
    gezegen_temel_serbest_birak(&gezegen->temel);
    
    // Bu türe özgü temizlik (şu an yok)
    
    // Kendisini serbest bırak
    free(gezegen);
}

void cucegezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi) {
    if (!gezegen) return;
    
    // Gezegendeki zamanı ilerlet
    zaman_ilerlet(gezegen->mevcutZaman, saatSayisi, gezegen->gunSaatSayisi);
}

double cucegezegen_yaslanma_orani_hesapla(Gezegen* gezegen) {
    return 0.01; // Cüce gezegenlerde yaşlanma çok yavaş (0.01 - 100 kat yavaş)
}