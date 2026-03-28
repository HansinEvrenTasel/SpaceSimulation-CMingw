/* src/gazdevigezegen.c */
#include "../include/gazdevigezegen.h"
#include <stdlib.h>
#include <stdio.h>

/**
* @file gazdevigezegen.c
* @description Gaz devi gezegen yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

GazDeviGezegen* gazdevigezegen_olustur(const char* adi, int gunSaatSayisi, const char* baslangicTarihi) {
    GazDeviGezegen* yeniGezegen = (GazDeviGezegen*)malloc(sizeof(GazDeviGezegen));
    if (!yeniGezegen) {
        fprintf(stderr, "Bellek ayrilamadi: gazdevigezegen_olustur\n");
        return NULL;
    }
    
    // Temel yapıyı başlat
    gezegen_temel_olustur(&yeniGezegen->temel, GEZEGEN_GAZ_DEVI, adi, gunSaatSayisi, baslangicTarihi);
    
    // Sanal fonksiyonları ata (polimorfizm benzetimi)
    yeniGezegen->temel.zamanIlerlet = gazdevigezegen_zaman_ilerlet;
    yeniGezegen->temel.yaslanmaOraniHesapla = gazdevigezegen_yaslanma_orani_hesapla;
    yeniGezegen->temel.serbetBirak = (GezegenSerbetBirakFonksiyonu)gazdevigezegen_serbest_birak;
    
    return yeniGezegen;
}

void gazdevigezegen_serbest_birak(GazDeviGezegen* gezegen) {
    if (!gezegen) return;
    
    // Temel sınıf temizliği
    gezegen_temel_serbest_birak(&gezegen->temel);
    
    // Bu türe özgü temizlik (şu an yok)
    
    // Kendisini serbest bırak
    free(gezegen);
}

void gazdevigezegen_zaman_ilerlet(Gezegen* gezegen, int saatSayisi) {
    if (!gezegen) return;
    
    // Gezegendeki zamanı ilerlet
    zaman_ilerlet(gezegen->mevcutZaman, saatSayisi, gezegen->gunSaatSayisi);
}

double gazdevigezegen_yaslanma_orani_hesapla(Gezegen* gezegen) {
    return 0.1; // Gaz devi gezegenlerde yaşlanma yavaş (0.1 - 10 kat yavaş)
}