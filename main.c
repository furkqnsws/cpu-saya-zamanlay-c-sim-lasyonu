#include <stdio.h>
 
/* ZORUNLU GLOBAL DEGISKENLER (Gantt ve Sayaclar) */
int gantt_pid[500];
int gantt_bas[500];
int gantt_bit[500];
int gantt_sayisi = 0;
int baglam_degisimi = 0;
 
 
/* 1. KISIM: FURKAN SAGLAM (FCFS Algoritmasi ve Ortak Yardimci Fonksiyonlar)*/
 
/*
* Yazan: Furkan Saglam
* Gorevi: Yeni bir algoritmaya gecmeden once global Gantt dizilerini,
*         sayaclari ve surec dizilerini baslangic durumuna sifirlar.
*/
int sistemi_sifirla(int n, int cpu_suresi[], int kalan_sure[], int bitis[], int bitti[]) {
    int i;
    gantt_sayisi = 0;
    baglam_degisimi = 0;
    for (i = 0; i < n; i++) {
        kalan_sure[i] = cpu_suresi[i];
        bitis[i] = 0;
        bitti[i] = 0;
    }
    return 0;
}
 
/*
* Yazan: Furkan Saglam
* Gorevi: Gantt semasina yeni bir calisma veya bos bekleme blogu ekler.
*         Farkli bir surece gecildiginde baglam degisimi sayacini artirir.
*         (pid = 0 ise CPU bosta demektir)
*/
int gantt_ekle(int pid, int baslangic, int bitis) {
    int i;
    int son_surec = 0;
 
    /* Baglam degisimi kontrolu: Bosta bloklari (0) ve ilk surec sayilmaz */
    if (pid != 0) {
        for (i = gantt_sayisi - 1; i >= 0; i--) {
            if (gantt_pid[i] != 0) {
                son_surec = gantt_pid[i];
                break;
            }
        }
        if (son_surec != 0 && son_surec != pid) {
            baglam_degisimi++;
        }
    }
 
    if (gantt_sayisi < 500) {
        gantt_pid[gantt_sayisi] = pid;
        gantt_bas[gantt_sayisi] = baslangic;
        gantt_bit[gantt_sayisi] = bitis;
        gantt_sayisi++;
    }
    return 0;
}
 
/*
* Yazan: Furkan Saglam
* Gorevi: Olusturulan Gantt semasini ekrana yazdirir.
*         Her satirda en fazla 6 blok olacak sekilde duzenler.
*/
int gantt_yazdir() {
    int i;
    printf("\n--- GANTT SEMASI ---\n");
    for (i = 0; i < gantt_sayisi; i++) {
        if (gantt_pid[i] == 0) {
            printf("[BOS %d-%d] ", gantt_bas[i], gantt_bit[i]);
        } else {
            printf("[P%d %d-%d] ", gantt_pid[i], gantt_bas[i], gantt_bit[i]);
        }
 
        /* Her 6 blokta bir alt satira gec */
        if ((i + 1) % 6 == 0 && (i + 1) != gantt_sayisi) {
            printf("\n");
        }
    }
    printf("\n");
    return 0;
}
 
/*
* Yazan: Furkan Saglam
* Gorevi: Henuz bitmemis surecler arasindan en erken gelis zamanini bulur.
*         CPU bosta kaldiginda saati ileri sarmak icin kullanilir.
*/
int en_erken_gelis_bul(int n, int gelis[], int bitti[]) {
    int i;
    int min_gelis = 999999;
    for (i = 0; i < n; i++) {
        if (bitti[i] == 0 && gelis[i] < min_gelis) {
            min_gelis = gelis[i];
        }
    }
    return min_gelis;
}
 
/*
* Yazan: Furkan Saglam
* Gorevi: FCFS (First Come First Served) algoritmasini calistirir.
*         Gelis zamanina gore (esitlikte kucuk ID) surecleri kesintisiz yurutur.
*/
int fcfs_calistir(int n, int pid[], int gelis[], int cpu_suresi[], int bitis[]) {
    int bitti[50];
    int kalan_sure[50];
    int tamamlanan = 0;
    int zaman = 0;
    int i, secilen, sonraki_zaman;
 
    sistemi_sifirla(n, cpu_suresi, kalan_sure, bitis, bitti);
 
    while (tamamlanan < n) {
        secilen = -1;
 
        /* Bitmemis surecler arasindan gelis zamani en kucuk olani sec */
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0) {
                if (secilen == -1) {
                    secilen = i;
                } else if (gelis[i] < gelis[secilen]) {
                    secilen = i;
                } else if (gelis[i] == gelis[secilen] && pid[i] < pid[secilen]) {
                    secilen = i;
                }
            }
        }
 
        /* Secilen surec henuz gelmediyse CPU bosta bekler */
        if (gelis[secilen] > zaman) {
            gantt_ekle(0, zaman, gelis[secilen]);
            zaman = gelis[secilen];
        }
 
        /* Sureci kesintisiz calistir */
        sonraki_zaman = zaman + cpu_suresi[secilen];
        gantt_ekle(pid[secilen], zaman, sonraki_zaman);
        zaman = sonraki_zaman;
        bitis[secilen] = zaman;
        bitti[secilen] = 1;
        tamamlanan++;
    }
 
    return 0;
}
 
 
/* 2. KISIM: EFE IBRAHIM SEN (SJF Algoritmasi ve Hesaplama/Tablo Fonksiyonlari) */
 
/*
* Yazan: Efe Ibrahim Sen
* Gorevi: Sureclerin bitis zamanlarina gore donus ve bekleme surelerini hesaplar.
*         Ortalama degerleri pointer parametreler uzerinden disari aktarir.
*/
int ortalamalar(int n, int gelis[], int cpu_suresi[], int bitis[],
                int donus[], int bekleme[], double *ort_bekleme, double *ort_donus) {
    int i;
    double toplam_bekleme = 0.0;
    double toplam_donus = 0.0;
 
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu_suresi[i];
        toplam_donus += donus[i];
        toplam_bekleme += bekleme[i];
    }
 
    /* Pointer kullanarak iki farkli sonucu ayni anda guncelliyoruz */
    *ort_bekleme = toplam_bekleme / n;
    *ort_donus = toplam_donus / n;
 
    return 0;
}
 
/*
* Yazan: Efe Ibrahim Sen
* Gorevi: Her algoritma icin sonuc tablosunu, ortalama sureleri ve baglam
*         degisimini ekrana yazdirir. Static lokal degisken ile kacinci
*         raporun yazdirildigini hafizada tutar.
*/
int sonuc_tablosu_yazdir(int algoritma_no, int n, int pid[], int gelis[],
                         int cpu_suresi[], int bitis[], int donus[],
                         int bekleme[], double ort_bekleme, double ort_donus) {
    /* static lokal degisken: fonksiyon bitse de degerini korur */
    static int rapor_sayaci = 0;
    int i;
    rapor_sayaci++;
 
    printf("\n====================================================================\n");
    if (algoritma_no == 1) printf("RAPOR #%d: FCFS (First Come First Served)\n", rapor_sayaci);
    if (algoritma_no == 2) printf("RAPOR #%d: SJF (Shortest Job First - Kesintisiz)\n", rapor_sayaci);
    if (algoritma_no == 3) printf("RAPOR #%d: ROUND ROBIN (Tur Tabanli)\n", rapor_sayaci);
    printf("====================================================================");
 
    gantt_yazdir();
 
    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    printf("----------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], gelis[i], cpu_suresi[i], bitis[i], donus[i], bekleme[i]);
    }
    printf("----------------------------------------------------\n");
    printf("Ortalama Bekleme Suresi : %.2f\n", ort_bekleme);
    printf("Ortalama Donus Suresi   : %.2f\n", ort_donus);
    printf("Baglam Degisimi Sayisi  : %d\n", baglam_degisimi);
 
    return 0;
}
 
/*
* Yazan: Efe Ibrahim Sen
* Gorevi: SJF (Shortest Job First - Kesintisiz) algoritmasini calistirir.
*         O an gelmis sureclerden CPU suresi en kisa olani secer.
*/
int sjf_calistir(int n, int pid[], int gelis[], int cpu_suresi[], int bitis[]) {
    int bitti[50];
    int kalan_sure[50];
    int tamamlanan = 0;
    int zaman = 0;
    int i, secilen, sonraki_zaman, en_erken;
 
    sistemi_sifirla(n, cpu_suresi, kalan_sure, bitis, bitti);
 
    while (tamamlanan < n) {
        secilen = -1;
 
        /* O ana kadar gelmis ve bitmemis en kisa sureci ara */
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= zaman) {
                if (secilen == -1) {
                    secilen = i;
                } else if (cpu_suresi[i] < cpu_suresi[secilen]) {
                    secilen = i;
                } else if (cpu_suresi[i] == cpu_suresi[secilen]) {
                    if (gelis[i] < gelis[secilen]) {
                        secilen = i;
                    } else if (gelis[i] == gelis[secilen] && pid[i] < pid[secilen]) {
                        secilen = i;
                    }
                }
            }
        }
 
        /* O an gelmis hicbir surec yoksa saati en erken gelene ilerlet */
        if (secilen == -1) {
            en_erken = en_erken_gelis_bul(n, gelis, bitti);
            gantt_ekle(0, zaman, en_erken);
            zaman = en_erken;
        } else {
            sonraki_zaman = zaman + cpu_suresi[secilen];
            gantt_ekle(pid[secilen], zaman, sonraki_zaman);
            zaman = sonraki_zaman;
            bitis[secilen] = zaman;
            bitti[secilen] = 1;
            tamamlanan++;
        }
    }
 
    return 0;
}
 
 
/* 3. KISIM: KARMA - FURKAN SAGLAM & EFE IBRAHIM SEN (Round Robin Algoritmasi, Karsilastirma ve Main Fonksiyonu) */
 
/*
* Yazan: Furkan Saglam & Efe Ibrahim Sen (Karma)
* Gorevi: Round Robin algoritmasini odevdeki tur tabanli kurala gore calistirir.
*         P1'den Pn'ye sirayla bakar, gelmis ve bitmemisse quantum kadar calistirir.
*/
int rr_calistir(int n, int pid[], int gelis[], int cpu_suresi[], int bitis[], int quantum) {
    int bitti[50];
    int kalan_sure[50];
    int tamamlanan = 0;
    int zaman = 0;
    int i, turda_calisti, calisma_suresi, sonraki_zaman, en_erken;
 
    sistemi_sifirla(n, cpu_suresi, kalan_sure, bitis, bitti);
 
    while (tamamlanan < n) {
        turda_calisti = 0;
 
        /* P1'den Pn'ye kadar bir tam tur at */
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= zaman) {
                turda_calisti = 1;
 
                if (kalan_sure[i] > quantum) {
                    calisma_suresi = quantum;
                } else {
                    calisma_suresi = kalan_sure[i];
                }
 
                sonraki_zaman = zaman + calisma_suresi;
                gantt_ekle(pid[i], zaman, sonraki_zaman);
                zaman = sonraki_zaman;
                kalan_sure[i] -= calisma_suresi;
 
                if (kalan_sure[i] == 0) {
                    bitis[i] = zaman;
                    bitti[i] = 1;
                    tamamlanan++;
                }
            }
        }
 
        /* Bir tam turda hicbir surec calismadiysa bosta kurali uygulanir */
        if (turda_calisti == 0) {
            en_erken = en_erken_gelis_bul(n, gelis, bitti);
            gantt_ekle(0, zaman, en_erken);
            zaman = en_erken;
        }
    }
 
    return 0;
}
 
/*
* Yazan: Furkan Saglam & Efe Ibrahim Sen (Karma)
* Gorevi: Uc algoritmanin ortalama bekleme surelerini yan yana yazdirir
*         ve en dusuk bekleme suresine sahip algoritmayi belirler.
*/
int karsilastir_yazdir(double fcfs_ort, double sjf_ort, double rr_ort) {
    printf("\n====================================================================\n");
    printf("ALGORITMA KARSILASTIRMASI (Ortalama Bekleme Sureleri)\n");
    printf("====================================================================\n");
    printf("FCFS: %.2f  |  SJF: %.2f  |  Round Robin: %.2f\n", fcfs_ort, sjf_ort, rr_ort);
 
    /* Esitlik durumunda oncelik sirasi: FCFS -> SJF -> Round Robin */
    if (fcfs_ort <= sjf_ort && fcfs_ort <= rr_ort) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: FCFS (%.2f)\n", fcfs_ort);
    } else if (sjf_ort <= fcfs_ort && sjf_ort <= rr_ort) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: SJF (%.2f)\n", sjf_ort);
    } else {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: Round Robin (%.2f)\n", rr_ort);
    }
    printf("====================================================================\n");
    return 0;
}
 
/*
* Yazan: Furkan Saglam & Efe Ibrahim Sen (Karma)
* Gorevi: Kullanicidan surec bilgilerini ve zaman dilimini okur, uc algoritmayi
*         sirayla calistirip sonuclari raporlar ve karsilastirir.
*/
int main() {
    int n, quantum, i;
    int pid[50];
    int gelis[50];
    int cpu_suresi[50];
    int bitis[50];
    int donus[50];
    int bekleme[50];
 
    double fcfs_ort_bek, fcfs_ort_don;
    double sjf_ort_bek, sjf_ort_don;
    double rr_ort_bek, rr_ort_don;
 
    printf("Surec sayisini giriniz (1-50): ");
    scanf("%d", &n);
 
    if (n <= 0 || n > 50) {
        printf("Hatali surec sayisi!\n");
        return 1;
    }
 
    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("P%d icin Gelis Zamani ve CPU Suresi giriniz: ", pid[i]);
        scanf("%d %d", &gelis[i], &cpu_suresi[i]);
    }
 
    printf("Round Robin icin Zaman Dilimi (Quantum) giriniz: ");
    scanf("%d", &quantum);
 
    /* 1. FCFS Calistir ve Raporla */
    fcfs_calistir(n, pid, gelis, cpu_suresi, bitis);
    ortalamalar(n, gelis, cpu_suresi, bitis, donus, bekleme, &fcfs_ort_bek, &fcfs_ort_don);
    sonuc_tablosu_yazdir(1, n, pid, gelis, cpu_suresi, bitis, donus, bekleme, fcfs_ort_bek, fcfs_ort_don);
 
    /* 2. SJF Calistir ve Raporla */
    sjf_calistir(n, pid, gelis, cpu_suresi, bitis);
    ortalamalar(n, gelis, cpu_suresi, bitis, donus, bekleme, &sjf_ort_bek, &sjf_ort_don);
    sonuc_tablosu_yazdir(2, n, pid, gelis, cpu_suresi, bitis, donus, bekleme, sjf_ort_bek, sjf_ort_don);
 
    /* 3. Round Robin Calistir ve Raporla */
    rr_calistir(n, pid, gelis, cpu_suresi, bitis, quantum);
    ortalamalar(n, gelis, cpu_suresi, bitis, donus, bekleme, &rr_ort_bek, &rr_ort_don);
    sonuc_tablosu_yazdir(3, n, pid, gelis, cpu_suresi, bitis, donus, bekleme, rr_ort_bek, rr_ort_don);
 
    /* 4. Genel Karsilastirma */
    karsilastir_yazdir(fcfs_ort_bek, sjf_ort_bek, rr_ort_bek);
 
    return 0;
}
