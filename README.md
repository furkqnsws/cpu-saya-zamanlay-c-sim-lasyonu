# CPU Zamanlama Algoritmaları Simülatörü (FCFS, SJF, Round Robin)

Bu proje, **Kırklareli Üniversitesi Yazılım Mühendisliği** bölümü **Algoritma ve Programlama** dersi kapsamında C dili kullanılarak geliştirilmiş bir işletim sistemi süreç zamanlama (CPU Scheduling) simülasyonudur. 

Program; kullanıcıdan alınan süreç verilerini (geliş zamanı ve CPU patlama süresi) üç farklı temel zamanlama algoritmasıyla işler, her algoritma için ASCII tabanlı **Gantt Şeması** çizer, performans metriklerini hesaplar ve algoritmaları ortalama bekleme sürelerine göre karşılaştırır.

---

## Özellikler

* **Üç Farklı Zamanlama Algoritması:**
  * **FCFS (First Come First Served):** Süreçleri geliş sırasına göre (eşitlikte düşük PID öncelikli) kesintisiz yürütür.
  * **SJF (Shortest Job First - Kesintisiz):** O an hazır kuyruğunda bekleyen süreçler arasından CPU süresi en kısa olanı seçer.
  * **Round Robin (Tur Tabanlı):** Belirlenen zaman dilimi (*Quantum*) kadar süreçlere sırayla (P1 → Pn) CPU hakkı tanır.
* **Dinamik Gantt Şeması:** İşlemcinin aktif çalışma aralıklarını (`[P1 0-4]`) ve boşta kaldığı bekleme sürelerini (`[BOS 4-6]`) satır başına en fazla 6 blok olacak şekilde görselleştirir.
* **Detaylı Performans Analizi:** Her süreç için Bitiş, Dönüş (*Turnaround*) ve Bekleme (*Waiting*) sürelerini tablolaştırır; algoritma bazında ortalama değerleri ve **Bağlam Değişimi (Context Switch)** sayısını raporlar.
* **Otomatik Karşılaştırma:** Üç algoritmanın ortalama bekleme sürelerini yan yana kıyaslayarak mevcut veri seti için en verimli algoritmayı belirler.

---

## Proje Mimarisi ve Görev Dağılımı

Kod tabanı, modüler fonksiyon yapısı ve ortak dizi yönetimi (paralel diziler) esas alınarak üç ana bölüme ayrılmıştır:

| Bölüm | Geliştirici | Sorumlu Olduğu Fonksiyonlar |
| :--- | :--- | :--- |
| **1. Kısım** | **Furkan Sağlam** *(1260505028)* | `sistemi_sifirla()`, `gantt_ekle()`, `gantt_yazdir()`, `en_erken_gelis_bul()`, `fcfs_calistir()` |
| **2. Kısım** | **Efe İbrahim Şen** *(1260505026)* | `ortalamalar()`, `sonuc_tablosu_yazdir()`, `sjf_calistir()` |
| **3. Kısım (Karma)** | **Furkan Sağlam & Efe İbrahim Şen** | `rr_calistir()`, `karsilastir_yazdir()`, `main()` |

---

## Kurulum ve Çalıştırma

### Gereksinimler
* GCC derleyicisi veya **Dev-C++** / Code::Blocks / VS Code gibi bir C geliştirme ortamı.
* Standart C kütüphanesi (`<stdio.h>`) dışında harici bir bağımlılık yoktur.

### Derleme ve Çalıştırma (Terminal)
```bash
gcc main.c -o cpu_scheduler
./cpu_scheduler
