# 🛡️ AEGIS-TEWA: Real-Time Multi-Threat Evaluation & Weapon Assignment Engine

**AEGIS-TEWA**, katmanlı hava savunma mimarileri için geliştirilmiş, modern **C++17** tabanlı gerçek zamanlı bir **Tehdit Değerlendirme ve Silah Tahsis (Threat Evaluation and Weapon Assignment - TEWA)** karar destek motorudur. 

Sistem; radara giren çok sayıda hava hedefinin (balistik füze, seyir füzesi, savaş uçağı, İHA ve dost unsurlar) kinematik verilerini vektör matematiği ile analiz eder, IFF (Dost/Düşman Tanıma) filtrelemesi uygular ve eldeki sınırlı savunma bataryalarını **menzil, mühimmat stoğu ve maliyet-etkinlik** kısıtlarına göre mikrosaniyeler içerisinde hedeflere tahsis eder.

---

## 🚀 Öne Çıkan Mühendislik Özellikleri

* **Deterministik ve Düşük Gecikmeli Mimari:** Garbage Collector (Çöp Toplayıcı) duraksamalarından arındırılmış, bellek yerelliğini (CPU Cache Locality) koruyan saf Modern C++17 tasarımı.
* **Kinematik Vektör Analizi (CPA):** Yalnızca Öklid mesafesine değil, hedefin hız vektörünün korunan üsse en yakın yaklaşma mesafesine (**Closest Point of Approach**) dayalı taktik tehdit puanlaması.
* **Katmanlı Hava Savunma & Kör Bölge (Dead-Zone) Kontrolü:** Uzun, orta ve yakın menzilli bataryaların hem maksimum hem de minimum angajman menzillerini dikkate alan dinamik eşleştirme.
* **Maliyet-Etkinlik Optimizasyonu (Cost-Effective Utility):** Düşük maliyetli bir İHA'ya yüksek maliyetli uzun menzilli füze harcanmasını önleyen ağırlıklı fayda fonksiyonu.
* **IFF Güvenlik Filtresi:** Dost (`FRIEND`) ve sivil (`CIVILIAN`) unsurları angajman listesinden otomatik olarak izole eden güvenlik katmanı.

---

## 📐 Matematiksel Model ve Tehdit Puanlama Formülleri

### 1. En Yakın Yaklaşma Noktası (CPA - Closest Point of Approach)
Korunan kritik üs merkez $(0,0)$ kabul edildiğinde, konumu $\vec{P} = (x, y)$ ve hız vektörü $\vec{V} = (v_x, v_y)$ olan bir hedefin üsse en yakın olacağı an ($t_{\text{CPA}}$), vektör iz düşümü (Dot Product) ile hesaplanır:

$$t_{\text{CPA}} = -\frac{\vec{P} \cdot \vec{V}}{\|\vec{V}\|^2} = -\frac{x \cdot v_x + y \cdot v_y}{v_x^2 + v_y^2}$$

* Eğer $t_{\text{CPA}} \le 0$ ise hedef üsten uzaklaşmaktadır; en yakın mesafe mevcut konumudur: $\text{CPA} = \sqrt{x^2 + y^2}$.
* Eğer $t_{\text{CPA}} > 0$ ise hedefin yörüngesi üzerindeki en kritik yaklaşma mesafesi:

$$\text{CPA} = \sqrt{(x + v_x \cdot t_{\text{CPA}})^2 + (y + v_y \cdot t_{\text{CPA}})^2}$$

### 2. Ağırlıklı Tehdit Skoru ($T_i$)
Dost olmayan (`HOSTILE` / `UNKNOWN`) her hedef için $0$ ile $100$ arasında toplam tehdit skoru hesaplanır:

$$T_i = w_1 \cdot S_{\text{mesafe}} + w_2 \cdot S_{\text{CPA}} + w_3 \cdot S_{\text{hız}} + w_4 \cdot S_{\text{tip}}$$

* **$S_{\text{mesafe}}$ (Maks. 30 Puan):** Üsse olan anlık radyal mesafe skoru: $30 \cdot \left(1 - \frac{d}{R_{\text{radar}}}\right)$
* **$S_{\text{CPA}}$ (Maks. 35 Puan):** Yörünge tehlike skoru: $35 \cdot \max\left(0, 1 - \frac{\text{CPA}}{20.0}\right)$
* **$S_{\text{hız}}$ (Maks. 15 Puan):** Hız ve reaksiyon süresi aciliyeti: $\min\left(15.0, \frac{\|\vec{V}\|}{2.0} \cdot 15.0\right)$
* **$S_{\text{tip}}$ (Maks. 20 Puan):** Hedef sınıfı kritikliği *(Balistik Füze: 20, Seyir Füzesi: 16, Savaş Uçağı: 12, İHA: 8)*.

### 3. Silah Tahsis Fayda Fonksiyonu (Utility Score)
Mühimmat stoğu bulunan ($M_j > 0$) ve hedefi menzil sınırları içinde ($R_{\min} \le d \le R_{\max}$) gören her batarya $j$ için fayda skoru:

$$U_{ij} = \frac{P_k(j) \cdot 100 \cdot \left(\frac{T_i}{100}\right)}{\sqrt{C_j}}$$

*(Burada $P_k(j)$ bataryanın vuruş olasılığını, $C_j$ ise atış başı mühimmat maliyet katsayısını ifade eder.)*

---

## ⚙️ Algoritma Karmaşıklık Analizi

$N$ radar sahasındaki toplam hedef sayısını, $M$ ise aktif savunma bataryası sayısını göstermek üzere:

| Aşama | Kullanılan Yöntem | Zaman Karmaşıklığı | Alan Karmaşıklığı |
| :--- | :--- | :---: | :---: |
| **1. Kinematik & Tehdit Analizi** | Lineer vektör taraması (`ThreatEvaluator`) | $O(N)$ | $O(1)$ |
| **2. Tehdit Önceliklendirme** | Introsort (`std::sort` + Lambda) | $O(N \log N)$ | $O(\log N)$ |
| **3. Silah-Hedef Eşleştirme** | Kısıtlı Açgözlü Optimizasyon (`WeaponAssigner`) | $O(N \cdot M)$ | $O(N)$ |
| **Toplam TEWA Döngüsü** | **Uçtan Uca Karar Süreci** | **$O(N \log N + N \cdot M)$** | **$O(N)$** |

---

## 📁 Proje Klasör Yapısı

```text
AEGIS-TEWA/
├── include/
│   ├── Entities.hpp          # AirTarget, DefenseBattery ve tip-güvenli enum class yapıları
│   ├── ThreatEvaluator.hpp   # CPA vektör hesabı ve ağırlıklı tehdit puanlama motoru
│   └── WeaponAssigner.hpp    # Menzil, mühimmat ve maliyet-etkinlik bazlı atama algoritması
├── src/
│   └── main.cpp              # Katmanlı hava savunma senaryosu ve mikrosaniye benchmark
├── .gitignore
└── README.md
```

---

## 🛠️ Kurulum ve Çalıştırma

Projeyi derlemek için **C++17** destekli bir derleyici (`g++`, `clang++` veya `MSVC`) yeterlidir.

```bash
# 1. Repoyu klonlayın
git clone https://github.com/barbarosdeniz-web/AEGIS-TEWA.git
cd AEGIS-TEWA

# 2. Çıktı dizinini oluşturun ve O2 optimizasyonu ile derleyin
mkdir build
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp -o build/tewa

# 3. Simülasyonu çalıştırın
./build/tewa        # Linux / macOS
.\build\tewa.exe    # Windows
```

---

## 📊 Örnek Konsol Çıktısı

```text
====================================================================================
          AEGIS-TEWA | HAVA SAVUNMA TEHDIT DEGERLENDIRME VE SILAH TAHSIS            
====================================================================================

HEDEF KODU    MESAFE      TEHDIT SKORU  ATANAN BATARYA      FAYDA SKOR  DURUM
------------------------------------------------------------------------------------
TRG-BAL-01    104 km      83.5          SIPER-B1 (Uzun)     25.61       KILITLENDI - ATIS ONAYLI
TRG-CRS-02    36 km       78.7          HISAR-O+ (Orta)     30.98       KILITLENDI - ATIS ONAYLI
TRG-UAV-03    3 km        71.1          KORKUT-35 (Yakin)   55.46       KILITLENDI - ATIS ONAYLI
TRG-UAV-06    41 km       61.2          HISAR-O+ (Orta)     24.09       KILITLENDI - ATIS ONAYLI
TRG-JET-04    142 km      28.4          SIPER-B1 (Uzun)      8.71       KILITLENDI - ATIS ONAYLI
------------------------------------------------------------------------------------
Toplam Karar Suresi (TEWA Dongusu): 24 mikrosaniye (0.024 ms)
Not: Dost (FRIEND) ve sivil hedefler IFF filtrelemesi ile angajman disi birakildi.
```
====================================================================================
       AEGIS-TEWA | YOGUN SALDIRI (SATURATION ATTACK - 50 HEDEF) SIMULASYONU        
====================================================================================
HEDEF KODU    MESAFE      TEHDIT SKORU  ATANAN BATARYA      DURUM
------------------------------------------------------------------------------------
TRG-BAL-219   13 km       93.3          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-BAL-201   25 km       91.9          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-BAL-236   46 km       89.7          SIPER-B1 (Uzun)     KILITLENDI - ATIS ONAYLI
TRG-BAL-228   31 km       89.4          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-BAL-223   49 km       86.1          SIPER-B1 (Uzun)     KILITLENDI - ATIS ONAYLI
TRG-BAL-210   5 km        86.1          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-BAL-239   54 km       81.9          SIPER-B1 (Uzun)     KILITLENDI - ATIS ONAYLI
TRG-CRS-242   7 km        80.5          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-CRS-241   8 km        80.1          HISAR-O+ (Orta)     KILITLENDI - ATIS ONAYLI
TRG-CRS-238   26 km       79.6          SIPER-B1 (Uzun)     KILITLENDI - ATIS ONAYLI
TRG-BAL-216   76 km       79.2          SIPER-B1 (Uzun)     KILITLENDI - ATIS ONAYLI
TRG-JET-243   23 km       77.6          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-217   41 km       74.2          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-233   29 km       71.7          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-249   35 km       71.4          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-207   31 km       71.4          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-213   76 km       71.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-212   58 km       71.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-204   90 km       71.0          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-247   48 km       70.3          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-234   20 km       69.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-211   20 km       67.5          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-BAL-222   95 km       65.9          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-237   34 km       65.2          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-202   23 km       64.9          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-206   141 km      62.9          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-246   59 km       61.2          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-231   44 km       59.4          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-232   44 km       59.4          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-248   49 km       55.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-BAL-220   44 km       55.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-221   106 km      54.8          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-224   97 km       54.8          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-218   89 km       53.6          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-226   105 km      53.5          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-244   87 km       51.1          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-229   75 km       50.3          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-227   77 km       48.5          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-205   44 km       40.8          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-CRS-225   70 km       39.7          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-208   125 km      36.9          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-200   29 km       35.0          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-235   35 km       34.3          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-JET-240   101 km      33.9          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-214   122 km      30.6          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-230   79 km       29.0          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-215   87 km       28.0          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
TRG-UAV-245   106 km      25.8          YOK                 ATAMA BASARISIZ (Menzil Disi / Muhimmat Yetersiz)
------------------------------------------------------------------------------------
Toplam Dusman Tehdit Sayisi : 48 (Dost/Sivil hedefler filtrelendi)
Angaje Olunan (Kilitlenen)  : 11 hedef
Atama Basarisiz (Sizan)     : 37 hedef (Muhimmat tukenmesi / menzil disi)
TEWA Karar Suresi (50 Hedef): 90 mikrosaniye (0.1 ms)
====================================================================================

---

## 🔮 Gelecek Geliştirmeler (Roadmap)

- [ ] **Hungarian Algorithm / MILP Entegrasyonu:** Çoklu batarya atamalarında global optimum çözümü Greedy yaklaşımı ile kıyaslayan benchmark modülü.
- [ ] **50+ Hedefli Saturation Attack Simülasyonu:** Yoğun sürü saldırısı altında mühimmat tükenme ve sızma (leakage) oranlarının istatistiksel analizi.
- [ ] **UDP Telemetri Akışı:** Harici bir radar simülatöründen soket üzerinden canlı hedef verisi dinleme katmanı.