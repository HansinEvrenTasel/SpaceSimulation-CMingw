/* src/dosyaokuma.c */
#include "../include/dosyaokuma.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
* @file dosyaokuma.c
* @description Dosya okuma islemlerini yoneten fonksiyonlar
* @assignment Odev 2
* @date 18.05.2025
* @author Hansın Evren Taşel
*/

#define MAX_SATIR_UZUNLUGU 256

// Gezegenler.txt dosyasından gezegen verilerini okuma
Gezegen** dosya_gezegenler_oku(const char* dosyaYolu, int* gezegenSayisi) {
    FILE* dosya = fopen(dosyaYolu, "r");
    if (!dosya) {
        fprintf(stderr, "Dosya acilamadi: %s\n", dosyaYolu);
        *gezegenSayisi = 0;
        return NULL;
    }
    
    // İlk olarak kaç satır olduğunu sayalım
    int satirSayisi = 0;
    char satir[MAX_SATIR_UZUNLUGU];
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        satirSayisi++;
    }
    
    // Dosya göstergesini başa al
    rewind(dosya);
    
    // Gezegenler için bellek ayır
    Gezegen** gezegenler = (Gezegen**)malloc(satirSayisi * sizeof(Gezegen*));
    if (!gezegenler) {
        fprintf(stderr, "Bellek ayrilamadi: dosya_gezegenler_oku\n");
        fclose(dosya);
        *gezegenSayisi = 0;
        return NULL;
    }
    
    // Her satırı oku ve gezegen oluştur
    int gezegenIndex = 0;
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        // Yeni satır karakterini kaldır
        satir[strcspn(satir, "\n")] = '\0';
        
        // Satırı # karakterine göre parçala
        char* gezegenAdi = strtok(satir, "#");
        char* gezegenTuruStr = strtok(NULL, "#");
        char* gunSaatSayisiStr = strtok(NULL, "#");
        char* tarih = strtok(NULL, "#");
        
        if (gezegenAdi && gezegenTuruStr && gunSaatSayisiStr && tarih) {
            int gezegenTuru = atoi(gezegenTuruStr);
            int gunSaatSayisi = atoi(gunSaatSayisiStr);
            
            // Gezegen türüne göre farklı gezegen nesnesi oluştur
            Gezegen* yeniGezegen = NULL;
            
            switch (gezegenTuru) {
                case GEZEGEN_KAYAC:
                    yeniGezegen = (Gezegen*)kayacgezegen_olustur(gezegenAdi, gunSaatSayisi, tarih);
                    break;
                case GEZEGEN_GAZ_DEVI:
                    yeniGezegen = (Gezegen*)gazdevigezegen_olustur(gezegenAdi, gunSaatSayisi, tarih);
                    break;
                case GEZEGEN_BUZ_DEVI:
                    yeniGezegen = (Gezegen*)buzdevigezegen_olustur(gezegenAdi, gunSaatSayisi, tarih);
                    break;
                case GEZEGEN_CUCE:
                    yeniGezegen = (Gezegen*)cucegezegen_olustur(gezegenAdi, gunSaatSayisi, tarih);
                    break;
                default:
                    fprintf(stderr, "Bilinmeyen gezegen turu: %d\n", gezegenTuru);
                    continue; // Bu satırı atla
            }
            
            if (yeniGezegen) {
                gezegenler[gezegenIndex++] = yeniGezegen;
            }
        }
    }
    
    fclose(dosya);
    *gezegenSayisi = gezegenIndex;
    
    return gezegenler;
}

// Araclar.txt dosyasından araç verilerini okuma
UzayAraci** dosya_araclar_oku(const char* dosyaYolu, int* aracSayisi) {
    FILE* dosya = fopen(dosyaYolu, "r");
    if (!dosya) {
        fprintf(stderr, "Dosya acilamadi: %s\n", dosyaYolu);
        *aracSayisi = 0;
        return NULL;
    }
    
    // İlk olarak kaç satır olduğunu sayalım
    int satirSayisi = 0;
    char satir[MAX_SATIR_UZUNLUGU];
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        satirSayisi++;
    }
    
    // Dosya göstergesini başa al
    rewind(dosya);
    
    // Araçlar için bellek ayır
    UzayAraci** araclar = (UzayAraci**)malloc(satirSayisi * sizeof(UzayAraci*));
    if (!araclar) {
        fprintf(stderr, "Bellek ayrilamadi: dosya_araclar_oku\n");
        fclose(dosya);
        *aracSayisi = 0;
        return NULL;
    }
    
    // Her satırı oku ve araç oluştur
    int aracIndex = 0;
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        // Yeni satır karakterini kaldır
        satir[strcspn(satir, "\n")] = '\0';
        
        // Satırı # karakterine göre parçala
        char* aracAdi = strtok(satir, "#");
        char* cikisGezegeni = strtok(NULL, "#");
        char* varisGezegeni = strtok(NULL, "#");
        char* cikisTarihi = strtok(NULL, "#");
        char* mesafeStr = strtok(NULL, "#");
        
        if (aracAdi && cikisGezegeni && varisGezegeni && cikisTarihi && mesafeStr) {
            int mesafe = atoi(mesafeStr);
            
            UzayAraci* yeniArac = uzayaraci_olustur(aracAdi, cikisGezegeni, varisGezegeni, cikisTarihi, mesafe);
            if (yeniArac) {
                araclar[aracIndex++] = yeniArac;
            }
        }
    }
    
    fclose(dosya);
    *aracSayisi = aracIndex;
    
    return araclar;
}

// Kisiler.txt dosyasından kişi verilerini okuma ve araçlara ekleme
Kisi** dosya_kisiler_oku(const char* dosyaYolu, int* kisiSayisi, UzayAraci** araclar, int aracSayisi) {
    FILE* dosya = fopen(dosyaYolu, "r");
    if (!dosya) {
        fprintf(stderr, "Dosya acilamadi: %s\n", dosyaYolu);
        *kisiSayisi = 0;
        return NULL;
    }
    
    // İlk olarak kaç satır olduğunu sayalım
    int satirSayisi = 0;
    char satir[MAX_SATIR_UZUNLUGU];
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        satirSayisi++;
    }
    
    // Dosya göstergesini başa al
    rewind(dosya);
    
    // Kişiler için bellek ayır
    Kisi** kisiler = (Kisi**)malloc(satirSayisi * sizeof(Kisi*));
    if (!kisiler) {
        fprintf(stderr, "Bellek ayrilamadi: dosya_kisiler_oku\n");
        fclose(dosya);
        *kisiSayisi = 0;
        return NULL;
    }
    
    // Her satırı oku ve kişi oluştur
    int kisiIndex = 0;
    
    while (fgets(satir, MAX_SATIR_UZUNLUGU, dosya) != NULL) {
        // Yeni satır karakterini kaldır
        satir[strcspn(satir, "\n")] = '\0';
        
        // Satırı # karakterine göre parçala
        char* isim = strtok(satir, "#");
        char* yasStr = strtok(NULL, "#");
        char* kalanOmurStr = strtok(NULL, "#");
        char* uzayAraciAdi = strtok(NULL, "#");
        
        if (isim && yasStr && kalanOmurStr && uzayAraciAdi) {
            int yas = atoi(yasStr);
            int kalanOmur = atoi(kalanOmurStr);
            
            Kisi* yeniKisi = kisi_olustur(isim, yas, kalanOmur, uzayAraciAdi);
            if (yeniKisi) {
                kisiler[kisiIndex++] = yeniKisi;
                
                // Kişiyi ilgili araca ekle
                for (int i = 0; i < aracSayisi; i++) {
                    if (strcmp(araclar[i]->aracAdi, uzayAraciAdi) == 0) {
                        uzayaraci_yolcu_ekle(araclar[i], yeniKisi);
                        break;
                    }
                }
            }
        }
    }
    
    fclose(dosya);
    *kisiSayisi = kisiIndex;
    
    return kisiler;
}

// Tüm dosyaları okuma ve simulasyon verilerini hazırlama
SimulasyonVerileri* dosya_tum_dosyalari_oku(const char* gezegenlerDosyaYolu, const char* araclarDosyaYolu, const char* kisilerDosyaYolu) {
    SimulasyonVerileri* veriler = (SimulasyonVerileri*)malloc(sizeof(SimulasyonVerileri));
    if (!veriler) {
        fprintf(stderr, "Bellek ayrilamadi: dosya_tum_dosyalari_oku\n");
        return NULL;
    }
    
    // Araçları oku
    veriler->araclar = dosya_araclar_oku(araclarDosyaYolu, &veriler->aracSayisi);
    if (!veriler->araclar) {
        free(veriler);
        return NULL;
    }
    
    // Kişileri oku ve araçlara ekle
    veriler->kisiler = dosya_kisiler_oku(kisilerDosyaYolu, &veriler->kisiSayisi, veriler->araclar, veriler->aracSayisi);
    if (!veriler->kisiler) {
        // Araçları serbest bırak
        for (int i = 0; i < veriler->aracSayisi; i++) {
            uzayaraci_serbest_birak(veriler->araclar[i]);
        }
        free(veriler->araclar);
        free(veriler);
        return NULL;
    }
    
    // Gezegenleri oku
    veriler->gezegenler = dosya_gezegenler_oku(gezegenlerDosyaYolu, &veriler->gezegenSayisi);
    if (!veriler->gezegenler) {
        // Araçları ve kişileri serbest bırak
        for (int i = 0; i < veriler->aracSayisi; i++) {
            uzayaraci_serbest_birak(veriler->araclar[i]);
        }
        free(veriler->araclar);
        
        for (int i = 0; i < veriler->kisiSayisi; i++) {
            kisi_serbest_birak(veriler->kisiler[i]);
        }
        free(veriler->kisiler);
        
        free(veriler);
        return NULL;
    }
    
    // Araçları başlangıç gezegenlerine yerleştir
    for (int i = 0; i < veriler->aracSayisi; i++) {
        UzayAraci* arac = veriler->araclar[i];
        
        for (int j = 0; j < veriler->gezegenSayisi; j++) {
            Gezegen* gezegen = veriler->gezegenler[j];
            
            if (strcmp(gezegen->adi, arac->cikisGezegeni) == 0) {
                gezegen_arac_ekle(gezegen, arac);
                break;
            }
        }
    }
    
    return veriler;
}

// Simulasyon verileri için bellek serbest bırakma
void simulasyon_verileri_serbest_birak(SimulasyonVerileri* veriler) {
    if (!veriler) return;
    
    // Gezegenleri serbest bırak
    if (veriler->gezegenler) {
        for (int i = 0; i < veriler->gezegenSayisi; i++) {
            Gezegen* gezegen = veriler->gezegenler[i];
            
            // Gezegen türüne göre doğru serbest bırakma fonksiyonunu çağır
            if (gezegen && gezegen->serbetBirak) {
                gezegen->serbetBirak(gezegen);
            }
        }
        free(veriler->gezegenler);
    }
    
    // Araçları serbest bırak
    if (veriler->araclar) {
        for (int i = 0; i < veriler->aracSayisi; i++) {
            uzayaraci_serbest_birak(veriler->araclar[i]);
        }
        free(veriler->araclar);
    }
    
    // Kişileri serbest bırak
    if (veriler->kisiler) {
        for (int i = 0; i < veriler->kisiSayisi; i++) {
            kisi_serbest_birak(veriler->kisiler[i]);
        }
        free(veriler->kisiler);
    }
    
    free(veriler);
}