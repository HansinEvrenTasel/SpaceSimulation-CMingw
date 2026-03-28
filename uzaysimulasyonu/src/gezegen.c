/* src/gezegen.c */
#include "../include/gezegen.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
* @file gezegen.c
* @description Gezegen temel yapisi ve ortak fonksiyonlar
* @assignment Odev 2
* @date 16.05.2025
* @author Hansın Evren Taşel
*/

#define BASLANGIC_KAPASITE 10

void gezegen_temel_olustur(Gezegen* gezegen, GezegenTuru tur, const char* adi, 
                          int gunSaatSayisi, const char* baslangicTarihi) {
    if (!gezegen) return;
    
    // Temel özellikleri ayarla
    gezegen->tur = tur;
    gezegen->gunSaatSayisi = gunSaatSayisi;
    
    // String kopyalama
    gezegen->adi = strdup(adi);
    if (!gezegen->adi) {
        fprintf(stderr, "Bellek ayrilamadi: gezegen_temel_olustur (adi)\n");
        return;
    }
    
    // Zaman oluşturma
    gezegen->mevcutZaman = zaman_string_tarih(baslangicTarihi);
    if (!gezegen->mevcutZaman) {
        fprintf(stderr, "Zaman olusturulamadi: gezegen_temel_olustur\n");
        free(gezegen->adi);
        return;
    }
    
    // Bekleyen araçlar için dinamik dizi oluştur
    gezegen->bekleyenAraclar = (UzayAraci**)malloc(BASLANGIC_KAPASITE * sizeof(UzayAraci*));
    if (!gezegen->bekleyenAraclar) {
        fprintf(stderr, "Bellek ayrilamadi: gezegen_temel_olustur (bekleyenAraclar)\n");
        free(gezegen->adi);
        zaman_serbest_birak(gezegen->mevcutZaman);
        return;
    }
    gezegen->bekleyenAracSayisi = 0;
    gezegen->bekleyenAracKapasite = BASLANGIC_KAPASITE;
    
    // Varış yapan araçlar için dinamik dizi oluştur
    gezegen->varisYapanAraclar = (char**)malloc(BASLANGIC_KAPASITE * sizeof(char*));
    if (!gezegen->varisYapanAraclar) {
        fprintf(stderr, "Bellek ayrilamadi: gezegen_temel_olustur (varisYapanAraclar)\n");
        free(gezegen->adi);
        zaman_serbest_birak(gezegen->mevcutZaman);
        free(gezegen->bekleyenAraclar);
        return;
    }
    gezegen->varisYapanAracSayisi = 0;
    gezegen->varisYapanAracKapasite = BASLANGIC_KAPASITE;
    
    // Sanal fonksiyonlar NULL olarak başlat (alt sınıflar tarafından atanacak)
    gezegen->zamanIlerlet = NULL;
    gezegen->yaslanmaOraniHesapla = NULL;
    gezegen->serbetBirak = NULL;
}

void gezegen_temel_serbest_birak(Gezegen* gezegen) {
    if (!gezegen) return;
    
    if (gezegen->adi) free(gezegen->adi);
    if (gezegen->mevcutZaman) zaman_serbest_birak(gezegen->mevcutZaman);
    
    if (gezegen->bekleyenAraclar) {
        // NOT: Araçları kendimiz burada serbest bırakmıyoruz.
        // Çünkü araçlar simulasyon tarafından yönetiliyor ve orada serbest bırakılacak.
        free(gezegen->bekleyenAraclar);
    }
    
    if (gezegen->varisYapanAraclar) {
        for (int i = 0; i < gezegen->varisYapanAracSayisi; i++) {
            free(gezegen->varisYapanAraclar[i]);
        }
        free(gezegen->varisYapanAraclar);
    }
}

void gezegen_arac_ekle(Gezegen* gezegen, UzayAraci* arac) {
    if (!gezegen || !arac) return;
    
    // Aracın başlangıç gezegeni bu gezegen olmalı ve durumu "Bekliyor" olmalı
    if (strcmp(arac->cikisGezegeni, gezegen->adi) == 0 && strcmp(arac->durum, DURUM_BEKLIYOR) == 0) {
        // Kapasite kontrolü
        if (gezegen->bekleyenAracSayisi >= gezegen->bekleyenAracKapasite) {
            int yeniKapasite = gezegen->bekleyenAracKapasite * 2;
            UzayAraci** yeniDizi = (UzayAraci**)realloc(gezegen->bekleyenAraclar, yeniKapasite * sizeof(UzayAraci*));
            
            if (!yeniDizi) {
                fprintf(stderr, "Bellek ayrilamadi: gezegen_arac_ekle\n");
                return;
            }
            
            gezegen->bekleyenAraclar = yeniDizi;
            gezegen->bekleyenAracKapasite = yeniKapasite;
        }
        
        // Aracı bekleyen araçlara ekle
        gezegen->bekleyenAraclar[gezegen->bekleyenAracSayisi++] = arac;
    }
}

void gezegen_arac_varis_yapti(Gezegen* gezegen, UzayAraci* arac) {
    if (!gezegen || !arac) return;
    
    // Aracın varış gezegeni bu gezegen olmalı ve daha önce bu listeye eklenmemiş olmalı
    if (strcmp(arac->varisGezegeni, gezegen->adi) != 0) return;
    
    // Kontrol et: Aynı araç adı daha önce eklenmis mi?
    for (int i = 0; i < gezegen->varisYapanAracSayisi; i++) {
        if (strcmp(gezegen->varisYapanAraclar[i], arac->aracAdi) == 0) {
            return; // Zaten eklenmiş
        }
    }
    
    // Kapasite kontrolü
    if (gezegen->varisYapanAracSayisi >= gezegen->varisYapanAracKapasite) {
        int yeniKapasite = gezegen->varisYapanAracKapasite * 2;
        char** yeniDizi = (char**)realloc(gezegen->varisYapanAraclar, yeniKapasite * sizeof(char*));
        
        if (!yeniDizi) {
            fprintf(stderr, "Bellek ayrilamadi: gezegen_arac_varis_yapti\n");
            return;
        }
        
        gezegen->varisYapanAraclar = yeniDizi;
        gezegen->varisYapanAracKapasite = yeniKapasite;
    }
    
    // Araç adını varış yapanlar listesine ekle
    gezegen->varisYapanAraclar[gezegen->varisYapanAracSayisi] = strdup(arac->aracAdi);
    if (!gezegen->varisYapanAraclar[gezegen->varisYapanAracSayisi]) {
        fprintf(stderr, "Bellek ayrilamadi: gezegen_arac_varis_yapti (aracAdi)\n");
        return;
    }
    
    gezegen->varisYapanAracSayisi++;
}

UzayAraci** gezegen_hareket_edecek_araclari_kontrol_et(Gezegen* gezegen, int* aracSayisi) {
    if (!gezegen || !aracSayisi) {
        *aracSayisi = 0;
        return NULL;
    }

    UzayAraci** hareketEdenAraclar = NULL;
    int hareketEdenAracSayisi = 0;
    int hareketEdenAraclarKapasite = 0; // Dinamik dizi için kapasite

    // Bekleyen araçları kontrol et
    for (int i = 0; i < gezegen->bekleyenAracSayisi; i++) {
        UzayAraci* arac = gezegen->bekleyenAraclar[i];

        // Aracın çıkış tarihi string'ini kullanarak bir Zaman nesnesi oluştur (bu her zaman 00:00 saatini verecektir)
        Zaman* aracPlanlananCikisZamani = zaman_string_tarih(arac->cikisTarihi);
        if (!aracPlanlananCikisZamani) {
            fprintf(stderr, "Uyari: %s (%s) araci icin cikis tarihi (%s) donusturulemedi. Atlaniyor.\n", arac->aracAdi, arac->cikisGezegeni, arac->cikisTarihi);
            continue;
        }

        // Sadece tarih karşılaştırması yapılıyor (gün.ay.yıl)
        // Gezegenin mevcut zamanının tarih kısmı ile aracın çıkış zamanının tarih kısmı karşılaştırılmalı.
        // Orijinal kodunuzdaki gibi string karşılaştırması kullanılabilir veya zaman_karsilastir için saatler sıfırlanabilir.
        // String karşılaştırması daha basit ve mevcut implementasyonunuza uygun.
        char* gezegenTarihStr = zaman_tarih_string(gezegen->mevcutZaman);
        char* cikisTarihStr = zaman_tarih_string(aracPlanlananCikisZamani); // Bu zaten GG.AA.YYYY formatında olacak

        int karsilastirmaSonucu = -1; 
        if (gezegenTarihStr && cikisTarihStr) {
            karsilastirmaSonucu = strcmp(gezegenTarihStr, cikisTarihStr);
        }
        
        free(gezegenTarihStr);
        free(cikisTarihStr);
        // aracPlanlananCikisZamani birazdan kullanılacak, DİKKAT: döngü sonunda veya hata durumunda serbest bırakılmalı.

        // Günün tarihi, çıkış tarihine eşit ise aracı hareket ettir
        // Orijinal mantık: karsilastirmaSonucu == 0
        // Eğer bir aracın kalkış günü geçmişse (karsilastirmaSonucu > 0) ve hala kalkmadıysa,
        // bu durumda da kalkması isteniyorsa `karsilastirmaSonucu >= 0` kontrolü yapılabilir.
        // Şimdilik orijinal mantığa sadık kalalım: Sadece tam o gün kalkar.
        if (karsilastirmaSonucu == 0) {
            // Hareket eden araçlar dizisi için kapasite kontrolü
            if (hareketEdenAracSayisi >= hareketEdenAraclarKapasite) {
                hareketEdenAraclarKapasite = (hareketEdenAraclarKapasite == 0) ? BASLANGIC_KAPASITE : hareketEdenAraclarKapasite * 2;
                UzayAraci** yeniDizi = (UzayAraci**)realloc(hareketEdenAraclar, hareketEdenAraclarKapasite * sizeof(UzayAraci*));
                if (!yeniDizi) {
                    fprintf(stderr, "Bellek ayrilamadi: gezegen_hareket_edecek_araclari_kontrol_et (genisletme)\n");
                    zaman_serbest_birak(aracPlanlananCikisZamani); // Hata durumunda serbest bırak
                    // Daha önce oluşturulmuş hareketEdenAraclar listesi varsa onu da serbest bırakmak gerekebilir.
                    free(hareketEdenAraclar); // realloc başarısız olursa eski blok hala geçerlidir, ama burada onu da kaybediyoruz.
                                            // Bu durumda programı sonlandırmak daha güvenli olabilir veya hatayı yukarı taşımak.
                    *aracSayisi = 0;
                    return NULL; // Kritik hata
                }
                hareketEdenAraclar = yeniDizi;
            }

            // Aracı hareket ettirirken, gezegenin o anki saati yerine,
            // aracın kendi planlanan çıkış tarihini (00:00 itibarıyla) baz alarak hareket ettir.
            // Bu, varış zamanı hesaplamasının tutarlı olmasını sağlar.
            uzayaraci_hareket_ettir(arac, aracPlanlananCikisZamani, gezegen->gunSaatSayisi); // <<< ÖNEMLİ DEĞİŞİKLİK BURADA
            
            hareketEdenAraclar[hareketEdenAracSayisi++] = arac;
        }
        
        zaman_serbest_birak(aracPlanlananCikisZamani); // Her döngüde oluşturulan aracPlanlananCikisZamani'yi serbest bırak
    }

    // Hareket eden araçları bekleyen araçlar listesinden çıkar
    if (hareketEdenAracSayisi > 0) {
        int yeniBekleyenSayisi = 0;
        // Yeni bir diziye kopyalamak yerine, mevcut diziyi sıkıştırmak daha verimli olabilir,
        // ancak yeni dizi oluşturmak daha az hataya açıktır.
        // Orijinal kodunuz yeni bir liste oluşturuyordu, o mantığa sadık kalalım.
        int kalanAracSayisi = gezegen->bekleyenAracSayisi - hareketEdenAracSayisi;
        UzayAraci** yeniBekleyenListesi = NULL;

        if (kalanAracSayisi > 0) {
            yeniBekleyenListesi = (UzayAraci**)malloc(kalanAracSayisi * sizeof(UzayAraci*));
            if (!yeniBekleyenListesi) {
                fprintf(stderr, "Bellek ayrilamadi: gezegen_hareket_edecek_araclari_kontrol_et (yeniBekleyenListesi)\n");
                // Bu durumda hareketEdenAraclar listesini serbest bırakıp NULL dönmek daha iyi olabilir,
                // çünkü bekleyenler listesi güncellenemeyecek.
                free(hareketEdenAraclar);
                *aracSayisi = 0;
                return NULL; // Kritik hata
            }
        }
        
        for (int i = 0; i < gezegen->bekleyenAracSayisi; i++) {
            UzayAraci* mevcutBekleyenArac = gezegen->bekleyenAraclar[i];
            int hareketEtti = 0;
            for (int j = 0; j < hareketEdenAracSayisi; j++) {
                if (mevcutBekleyenArac == hareketEdenAraclar[j]) {
                    hareketEtti = 1;
                    break;
                }
            }
            if (!hareketEtti) {
                if (yeniBekleyenListesi && yeniBekleyenSayisi < kalanAracSayisi) { // Güvenlik kontrolü
                    yeniBekleyenListesi[yeniBekleyenSayisi++] = mevcutBekleyenArac;
                }
            }
        }

        free(gezegen->bekleyenAraclar);
        gezegen->bekleyenAraclar = yeniBekleyenListesi;
        gezegen->bekleyenAracSayisi = yeniBekleyenSayisi;
        gezegen->bekleyenAracKapasite = (kalanAracSayisi > 0) ? kalanAracSayisi : BASLANGIC_KAPASITE; 
        // Eğer hiç araç kalmadıysa ve liste NULL değilse (malloc(0) durumu), NULL yap ve kapasiteyi 0'a ayarla.
        if (gezegen->bekleyenAracSayisi == 0 && gezegen->bekleyenAraclar != NULL) {
            free(gezegen->bekleyenAraclar);
            gezegen->bekleyenAraclar = NULL;
            gezegen->bekleyenAracKapasite = 0;
        } else if (gezegen->bekleyenAracSayisi == 0 && gezegen->bekleyenAraclar == NULL) {
            gezegen->bekleyenAracKapasite = 0; // Eğer zaten null ise kapasiteyi de sıfırla
        }
    }

    *aracSayisi = hareketEdenAracSayisi;
    return hareketEdenAraclar;
}

int gezegen_toplam_nufus_hesapla(Gezegen* gezegen, UzayAraci** tumAraclar, int aracSayisi) {
    if (!gezegen || !tumAraclar) return 0;
    
    int toplamNufus = 0;
    
    // Tüm araçları kontrol et
    for (int i = 0; i < aracSayisi; i++) {
        UzayAraci* arac = tumAraclar[i];
        
        // İMHA olmuş araçları atla
        if (strcmp(arac->durum, DURUM_IMHA) == 0) continue;
        
        // Eğer araç bu gezegende "Bekliyor" durumundaysa
        if (strcmp(arac->cikisGezegeni, gezegen->adi) == 0 && strcmp(arac->durum, DURUM_BEKLIYOR) == 0) {
            toplamNufus += uzayaraci_hayatta_yolcu_sayisi(arac);
        }
        // Veya araç bu gezegende "Vardı" durumundaysa
        else if (strcmp(arac->varisGezegeni, gezegen->adi) == 0 && strcmp(arac->durum, DURUM_VARDI) == 0) {
            toplamNufus += uzayaraci_hayatta_yolcu_sayisi(arac);
        }
    }
    
    return toplamNufus;
}