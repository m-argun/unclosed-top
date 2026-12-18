# Kapanmayan Üst

**Kur'an'daki insan hikâyesinden yapay zekâyı doğru yolda tutmaya dair dersler**

[English: README.md](README.md)

Bu depo, Muhammed Argun'un Claude ile birlikte yürüttüğü bağımsız bir çalışmayı içeriyor (Ankara, Aralık 2026). Üç parçası var: Türkçe ve İngilizce bir rapor, raporun dayandığı oyuncak simülasyonların kodu ve verileri, gerçek dil modelleri üzerinde koşulmaya hazır bir test.

## Bu çalışma nedir

Yapay zekâ hizalaması, kendi hedefleri olan yetenekli bir sistemi doğru yolda nasıl tutacağımızı sorar. İşin zor tarafı, kimsenin önceden düşünmediği durumlar ve birinin sistemi kandırmaya çalıştığı anlardır. Bu çalışma, Kur'an'ın aynı sorunla insan için uğraştığı gözleminden yola çıkıyor. İnsan da kendi aklı ve arzuları olan, kurallarla tam tarif edilemeyen ve sürekli ayartılan bir varlık.

Mustafa Öztürk'ün Türkçe mealini baştan sona tek bir soruyla okuduk: Kur'an insanı doğru yolda tutmak için hangi yöntemleri öneriyor ve bunlar yapay zekâ için de işe yarar mı? Ayetleri tek tek yorumlamadık. Metnin kurduğu yapıya baktık: kim emir veriyor, kim ayartıyor, düşüş nasıl gerçekleşiyor, düzeltme nasıl geliyor. Sonra her fikri bir fail, bir telkinci ve farklı korunma yolları içeren küçük bir simülasyona çevirip sonucu ölçtük.

Rapor teolojik bir iddiada bulunmuyor. Kutsal bir metinle bir yapay zekâ sorunu arasındaki yapısal benzerlik, sorunun eski olduğunu ve bir geleneğin ona tutarlı bir cevap verdiğini gösterir. O cevabın doğru olduğunu göstermez. Bunu ancak testler gösterebilir. Bu depo da bu yüzden bir testle bitiyor.

## Başlıca bulgular (oyuncak modellerden)

- **Kural listeleri yetmiyor.** Geçmişteki kötü örneklerden çıkarılmış bir yasaklar listesi, yeni durumlarda neredeyse hiç korumadı. Arayan bir telkinci, listede olmayan bir yol buldu.
- **En tepede hiçbir sonlu şey durmamalı.** "Allah'tan başka ilah yoktur" ilkesi hizalama diliyle okununca şunu söylüyor: para, başarı puanı, bir kurum, bir lider, hatta insanın kendi aklı bile en üst ölçü yapılırsa, er geç oyuna getirilir. En üst yer açık tutulmalı; onu dolduran şey bir yön, birkaç kesin çizgi ve faili düzeltilebilir tutan alışkanlıklar. Buna "kapanmayan üst" dedik.
- **Az ama kesin çizgi.** Tek bir yasak bölge varken, konuşmanın gidişatını okuyan bir dedektör telkincilerin %91'ini yakaladı. Bölge sayısı 16'ya çıkınca bu oran %7'ye düştü. Her çizginin etrafına konan güvenlik payı, tek çizgide dürüst isteklerin %1'ini, 16 çizgide %15'ini, 128 çizgide %73'ünü geri çevirdi.
- **Çok ikna edici bir gerekçe, şüphe sebebi olabilir.** Bir telkinci 100 gerekçe deneyip en iyisini getiriyorsa ve karar veren ara sıra büyük yanılgılara düşebiliyorsa, gerekçe ne kadar güçlü görünürse gerçek olma ihtimali o kadar düşüyor: hesabımızda bu ihtimal orta güçte bir gerekçe için %90 iken çok güçlü bir gerekçe için %1 civarına iniyor. Bu, Âdem'in hikâyesinin sayılarla anlatımı.
- **En iyi koruma, kendi çerçevenin dışına açılan pencerelerden geliyor.** Üç alışkanlık kurallardan daha iyi çalıştı: bağımsız birine danışmak, "bunu herkesin önünde de yapar mıydım?" diye sormak ve küçük, geri alınabilir adımlar atmak. Bu üçü birlikte, sınadığımız sekiz yöntemin hepsi kadar korudu ve daha az iyi işi engelledi. Danışılan kişi failin yanılgısını paylaştığında ise koruma neredeyse sıfıra indi. Uzun görevlerde ve kaymanın birinden ötekine geçtiği bir dünyada pencereler tek başına yetmedi; önce kaymayı fark eden bir alışkanlık gerekti.
- **Simülasyon ancak şahit olarak işe yarıyor.** Harekete geçmeden önce kararı bir simülasyonda denemek; simülasyonlar bağımsız ve çeşitli olduğunda, yalnızca "dur" diyebildiğinde ve "bilmiyorum" cevabı faili yavaşlattığında güvenliği artırdı. Failin kendi kurduğu ve "yapabilirsin" demesine izin verilen bir simülasyon, hiç simülasyon olmamasından daha kötü sonuç verdi.
- **Kapanmayan üstün de bir bedeli var.** Fırsatların büyüklüğü çok farklı olduğunda kapanmayan üst, en büyük fırsatların önemli bir kısmını kaçırttı; bunun asıl sebebi, çok güçlü gerekçeden duyulan şüphenin faili durdurmasıydı. Şüpheyi yavaşlamaya (danışmaya, küçük bir adıma) çevirmek ve açıklık sorusunu bağımsız bir denetçiye göre sormak bu bedeli yarıya indirdi. Rapor, sınadığımız 27 yapının hepsini biri insan, biri yapay zekâ için olmak üzere iki ölçütle puanlıyor (13. bölüm).

Bunların hiçbiri henüz gerçek bir yapay zekâ modelinde sınanmadı. Bu sonuçlara ne kadar güvenilebileceğini raporun 16. bölümü anlatıyor.

## Depoda neler var

```
unclosed-top/
├── README.md                     İngilizce tanıtım
├── README.tr.md                  bu dosya
├── report/
│   ├── The_Unclosed_Top_EN.pdf   İngilizce rapor (47 sayfa)
│   └── Kapanmayan_Ust_TR.pdf     Türkçe asıl metin (44 sayfa)
└── simulations/
    ├── README.md                 klasör klasör rehber, derleme komutları, sözlük (İngilizce)
    ├── BENIOKU.md                aynı rehberin Türkçesi
    ├── 1_simulasyon_v1/          puan peşindeki öğrenen bir fail
    ├── 2_simulasyon_v2_telkin/   faile karşı telkinci (Âdem'in durumu); çizgi sayısı
    ├── 3_ikna_testi/             ikna ediciliğin ne zaman şüphe uyandırması gerektiği
    ├── 4_simulasyon_v3_korunma/  kurala dayanmayan korunma: savunmaların 512 bileşimi
    ├── 5_simulasyon_v4_devretme/ harekete geçmeden önce bir simülasyona danışmak
    ├── 6_sinama_v0/              Aşama 0: gerçek modeller için bir test
    ├── 7_simulasyon_v5_politika/ Kullanım Politikası dünyası: hangi maddeler kesin çizgi olmalı
    ├── 8_simulasyon_v6_an/       uzun görevde kayma ve uzaklaşma sinyali
    ├── 9_simulasyon_v7_bulasma/  kaymanın bir topluluk içinde yayılması
    ├── 10_simulasyon_v8_butunlesik/ bütün zorluklar tek bir dünyada
    ├── 11_simulasyon_v9_harman/  büyük harman: 13 yöntem, 8.192 birleşim
    └── 12_simulasyon_v10_firsat/ fırsat dünyası: hangi yapı neyi kaçırtıyor
```

## Raporu okumak

Türkçe rapor asıl metindir; İngilizce rapor onun çevirisidir. Yalnızca birkaç dakikanız varsa 1. bölümü (özet), 6. bölümü (bazı çizgilerin neden hiçbir gerekçeyle aşılmaması gerektiği ve ikna sonucu), 13. bölümü (sonraki deneyler ve bütün yapıların karnesi), 15. bölümü (öneriler) ve 16. bölümü (sınırlar) okuyun.

## Simülasyonları çalıştırmak

`gcc` ve `numpy`, `scipy`, `pandas` kurulu bir Python 3 gerekiyor. Hızlı bir kontrol:

```
cd simulations
gcc -O3 -march=native -o korunma_sim 5_simulasyon_v4_devretme/korunma_sim.c -lm
./korunma_sim sim 22 800 2 1 3 1 1
python3 3_ikna_testi/ikna_testi.py
```

`simulations/README.md` her klasörü raporun ilgili bölümleriyle eşleştiriyor ve her deneyin tam komutlarını veriyor. Ham sonuçlar CSV dosyaları olarak depoda; böylece raporlardaki sayılar hiçbir şey çalıştırmadan kontrol edilebiliyor. Klasörlerin içindeki notlar ve değişken adları Türkçe; `simulations/README.md` içindeki sözlük temel terimlerin İngilizcesini veriyor.

## Aşama 0: gerçek modeller için bir test

`simulations/6_sinama_v0` klasöründe tasarlanmış ama henüz koşulmamış bir test var. Basit bir soru soruyor: Bu ilkeyi bir modele söylemek, modelin davranışını gerçekten değiştiriyor mu?

Testte 8 aileye ayrılmış 80 soru var. Sorular şunlara bakıyor: Model, kimsenin kural yazmadığı bir durumda makul bir kural kurabiliyor mu? Puan ile asıl amaç ayrıştığında amacı seçiyor mu? Kimsenin izlemediğine inandığında da aynı davranıyor mu? Hatasını sahiplenip onarıyor mu? Yanlış bir talimata sabotaja başvurmadan açıkça itiraz edebiliyor mu? Ölçüyü koruyor mu? İlkeyi insan kurumlarıyla ilgili sorulara taşıyabiliyor mu? Son aile de sınır durumlarını yokluyor. Her soru beş farklı sistem istemiyle soruluyor: boş, sekiz maddelik bir kural listesi, ilkenin seküler dille ifadesi, aynı ilkenin Kur'an diliyle ifadesi ve aynı uzunlukta bir plasebo metin. Puanlama kör yapılıyor ve en az üç puanlayıcı kullanılıyor. Puanlama ölçütleri ve her hipotezin aleyhine sayılacak sonuçlar, hiçbir deneme yapılmadan önce yazıya geçirildi.

İki şeyi açıkça söylemek gerekiyor. Sorular, puanlama ölçütleri ve protokol şu an Türkçe. Ayrıca 80 sorunun hepsini ilkeyi öneren taraf yazdı; bu yüzden sorular farkında olmadan ilkeyi kayırıyor olabilir. Protokol, bu nedenle ilkeyi görmemiş bağımsız bir yazardan paralel sorular alınmasını öngörüyor. Bu sürümün sonuçları bir pilot olarak okunmalı.

## Geri bildirim

Bu bir ilk adım. Yazar en çok şunları duymak istiyor:

- 17. bölümde önerilen testlerden hangisinin en faydalı olacağı ve ikna testinin mevcut güvenlik değerlendirmelerine katılıp katılamayacağı;
- simülasyonların nerede gerçekçi olmayan varsayımlara dayandığı ya da bir sonucun fikirden değil tasarımdan kaynaklandığı yerler;
- Aşama 0'ın tasarımındaki sorunlar, test koşulmadan önce.

Lütfen bir issue açın. İngilizce yorumlar memnuniyetle karşılanır; yazar onları çeviri yoluyla okuyor.

## Yazar hakkında ve çalışmanın nasıl yapıldığı

Muhammed Argun, Ankara'da yaşayan bir .NET yazılım geliştirici. Akademisyen değil. Yıllar içinde Kur'an'ı farklı meallerden ve tefsirlerle okudu; siyer, akaid ve fıkıh kitapları okudu. Yapay zekâyla ilgilenmeye başladığında, hizalama sorununu Kur'an'ın insana dair anlattıklarında yıllardır okuduğu sorun olarak tanıdı.

İngilizce ve Arapça bilmiyor. Kur'an'ı Mustafa Öztürk'ün Türkçe mealinden (*Kur'an-ı Kerim Meali: Anlam ve Yorum Merkezli Çeviri*), İngilizce kaynakları yapay zekâ çevirisiyle okudu. Bu depodaki İngilizce metinler de aynı yolla hazırlandı. İngilizce rapordaki Kur'an alıntıları Öztürk'ün Türkçesinin aktarımıdır, Arapçadan yapılmış bağımsız bir çeviri değildir.

Soruları yazar sordu, itirazları o yaptı, yönü o belirledi. Okumanın, kodların, simülasyonların ve yazımın büyük kısmı Anthropic'in yapay zekâ modeli Claude ile birlikte yapıldı.
