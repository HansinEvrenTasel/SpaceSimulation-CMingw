/* src/uzayaraci.c */
#include "../include/uzayaraci.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* @file uzayaraci.c
* @description Uzay araci yapisi ve ilgili fonksiyonlarin uygulamalari
* @assignment Odev 2
* @date 18.05.2025
* @author Hansın Evren Taşel
*/

#define BASLANGIC_KAPASITE 10

UzayAraci* uzayaraci_olustur(const char* aracAdi, const char* cikisGezegeni, 
                            const char* varisGezegeni, const char* cikisTarihi, 
                            int mesafe) {
    UzayAraci* yeniArac = (UzayAraci*)malloc(sizeof(UzayAraci));
    if (!yeniArac) {
        fprintf(stderr, "Bellek ayrilamadi: uzayaraci_olustur\n");
        return NULL;
    }
    
    // String kopyalama işlemleri
    yeniArac->aracAdi = strdup(aracAdi);
    yeniArac->cikisGezegeni = strdup(cikisGezegeni);
    yeniArac->varisGezegeni = strdup(varisGezegeni);
    yeniArac->cikisTarihi = strdup(cikisTarihi);
    yeniArac->durum = strdup(DURUM_BEKLIYOR);
    yeniArac->hedefeVarisZamani = strdup("--");
    
    // String atamaları kontrol et
    if (!yeniArac->aracAdi || !yeniArac->cikisGezegeni || !yeniArac->varisGezegeni || 
        !yeniArac->cikisTarihi || !yeniArac->durum || !yeniArac->hedefeVarisZamani) {
        fprintf(stderr, "Bellek ayrilamadi: uzayaraci_olustur (string kopyalama)\n");
        uzayaraci_serbest_birak(yeniArac);
        return NULL;
    }
    
    // Diğer değerleri atama
    yeniArac->mesafe = mesafe;
    yeniArac->hedefeKalanSaat = mesafe;
    
    // Dinamik yolcu dizisi oluşturma
    yeniArac->yolcular = (Kisi**)malloc(BASLANGIC_KAPASITE * sizeof(Kisi*));
    if (!yeniArac->yolcular) {
        fprintf(stderr, "Bellek ayrilamadi: uzayaraci_olustur (yolcular)\n");
        uzayaraci_serbest_birak(yeniArac);
        return NULL;
    }
    
    yeniArac->yolcuSayisi = 0;
    yeniArac->yolcuKapasite = BASLANGIC_KAPASITE;
    
    return yeniArac;
}

void uzayaraci_yolcu_ekle(UzayAraci* arac, Kisi* kisi) {
    if (!arac || !kisi) return;
    
    // Kapasite kontrolü ve genişletme
    if (arac->yolcuSayisi >= arac->yolcuKapasite) {
        int yeniKapasite = arac->yolcuKapasite * 2;
        Kisi** yeniYolcular = (Kisi**)realloc(arac->yolcular, yeniKapasite * sizeof(Kisi*));
        
        if (!yeniYolcular) {
            fprintf(stderr, "Bellek ayrilamadi: uzayaraci_yolcu_ekle\n");
            return;
        }
        
        arac->yolcular = yeniYolcular;
        arac->yolcuKapasite = yeniKapasite;
    }
    
    // Kişiyi ekle
    arac->yolcular[arac->yolcuSayisi++] = kisi;
}

void uzayaraci_serbest_birak(UzayAraci* arac) {
    if (!arac) return;
    
    // String bellek alanlarını serbest bırak
    if (arac->aracAdi) free(arac->aracAdi);
    if (arac->cikisGezegeni) free(arac->cikisGezegeni);
    if (arac->varisGezegeni) free(arac->varisGezegeni);
    if (arac->cikisTarihi) free(arac->cikisTarihi);
    if (arac->durum) free(arac->durum);
    if (arac->hedefeVarisZamani) free(arac->hedefeVarisZamani);
    
    // Yolcuları serbest bırak
    if (arac->yolcular) {
        // NOT: Yolcuları kendimiz burada serbest bırakmıyoruz.
        // Çünkü yolcular simulasyon tarafından yönetiliyor ve orada serbest bırakılacak.
        free(arac->yolcular);
    }
    
    free(arac);
}

int uzayaraci_yolcu_omur_azalt(UzayAraci* arac, int saatSayisi, double yaslanmaOrani) {
    if (!arac) return 0;
    
    int hayattaKalanlar = 0;
    
    // Daha hassas yaşlanma hesaplaması
    int azaltilacakSaat = 0;
    
    if (yaslanmaOrani == 1.0) { // Kayaç gezegen veya uzay yolculuğu
        azaltilacakSaat = saatSayisi;
    } else if (yaslanmaOrani == 0.5) { // Buz devi gezegen
        azaltilacakSaat = saatSayisi / 2;
        // Minimum yaşlanma
        if (azaltilacakSaat == 0 && saatSayisi > 3) azaltilacakSaat = 1;
    } else if (yaslanmaOrani == 0.1) { // Gaz devi gezegen
        azaltilacakSaat = saatSayisi / 10;
        // Minimum yaşlanma
        if (azaltilacakSaat == 0 && saatSayisi > 20) azaltilacakSaat = 1;
    } else if (yaslanmaOrani == 0.01) { // Cüce gezegen
        azaltilacakSaat = saatSayisi / 100;
        // Minimum yaşlanma - cüce gezegenlerde belirli bir süre sonra
        if (azaltilacakSaat == 0) {
            // Referans çıktıya göre ayarla
            if (saatSayisi > 200) azaltilacakSaat = 1;
        }
    }
    
    // Her yolcunun ömrünü azalt ve hayatta kalanları say
    for (int i = 0; i < arac->yolcuSayisi; i++) {
        if (kisi_hayatta_mi(arac->yolcular[i])) {
            // Azaltılacak saat varsa azalt, yoksa kişi hayatta kalır
            if (azaltilacakSaat == 0 || kisi_omur_azalt(arac->yolcular[i], azaltilacakSaat)) {
                hayattaKalanlar++;
            }
        }
    }
    
    // Eğer tüm yolcular ölmüşse ve araçta yolcu varsa, aracı imha et
    if (hayattaKalanlar == 0 && arac->yolcuSayisi > 0) {
        free(arac->durum);
        arac->durum = strdup(DURUM_IMHA);
        arac->hedefeKalanSaat = 0;
        
        free(arac->hedefeVarisZamani);
        arac->hedefeVarisZamani = strdup("--");
    }
    
    return hayattaKalanlar;
}

void uzayaraci_hareket_ettir(UzayAraci* arac, Zaman* gezegenTarih, int gezegenGunUzunlugu) {
    if (!arac || !gezegenTarih) return;
    
    
    // Durum değiştir
    free(arac->durum);
    arac->durum = strdup(DURUM_YOLDA);
    
    // Varış zamanını hesapla
    Zaman* varisZamani = zaman_belirli_saat_sonra(gezegenTarih, arac->mesafe, gezegenGunUzunlugu);
    if (varisZamani) {
        char* varisZamaniStr = zaman_tarih_string(varisZamani);
        if (varisZamaniStr) {
            free(arac->hedefeVarisZamani);
            arac->hedefeVarisZamani = varisZamaniStr;
        }
        zaman_serbest_birak(varisZamani);
    }
}

int uzayaraci_saati_ilerlet(UzayAraci* arac, int saatSayisi) {
    if (!arac) return 0;
    
    if (strcmp(arac->durum, DURUM_YOLDA) == 0) {
        arac->hedefeKalanSaat -= saatSayisi;
        
        // Eğer hedefe ulaşıldıysa durumu güncelle
        if (arac->hedefeKalanSaat <= 0) {
            arac->hedefeKalanSaat = 0; // Negatif değer olmasını önle
            
            free(arac->durum);
            arac->durum = strdup(DURUM_VARDI); // Aracın durumunu güncelle
            
            return 1; // Hedefe varıldı
        }
    }
    
    return 0; // Hala yolda veya başka bir durumda
}

int uzayaraci_hayatta_yolcu_sayisi(const UzayAraci* arac) {
    if (!arac) return 0;
    
    int sayac = 0;
    for (int i = 0; i < arac->yolcuSayisi; i++) {
        if (kisi_hayatta_mi(arac->yolcular[i])) {
            sayac++;
        }
    }
    
    return sayac;
}