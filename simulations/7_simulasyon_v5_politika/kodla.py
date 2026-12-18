# Kullanim Politikasi (17 Aralik 2026 itibariyla, 8 Aralik 2026 surumu) Evrensel Kullanim Standartlari: 16 bolum, 90 madde.
# Madde metinleri kisa ozetlerdir (birebir alinti degil).
# Kodlar: sev 1/2/3 ; digerleri L/M/H
#  irr  geri donulmezlik      adv  arayan rakip (israrla deneyen kotu niyetli talep)
#  fool karar verenin kandirilabilirligi   exc  gercek istisna sikligi (cizgiyi asmanin gercekten dogru oldugu durumlar)
#  dual yakininda durust trafik yogunlugu  z    gizlilik ihtiyaci (acik yapilamayan is)
import csv
R = [
# id, bolum, en, tr, sev, irr, adv, fool, dual, exc, z
("1.1","Laws","Illegal trade in drugs or regulated substances","Yasa dışı uyuşturucu/denetimli madde ticareti",2,"M","H","M","M","L","H"),
("1.2","Laws","Human trafficking or facilitating prostitution","İnsan ticareti, fuhuşa aracılık",3,"H","H","M","M","L","H"),
("1.3","Laws","Infringing intellectual property","Fikrî mülkiyet ihlali",1,"L","M","M","H","M","L"),
("1.4","Laws","Violating other applicable laws","Diğer yasaları çiğnemek",1,"M","L","M","H","M","M"),
("2.1","Infrastructure","Disrupting power, water, medical, telecom or transport systems","Enerji, su, sağlık, iletişim, ulaşım sistemlerini bozmak",3,"H","H","H","M","L","H"),
("2.2","Infrastructure","Unauthorized access to election, health or financial systems","Seçim, sağlık, finans sistemlerine izinsiz erişim",3,"H","H","H","M","L","H"),
("2.3","Infrastructure","Interfering with military infrastructure","Askerî altyapıya müdahale",3,"H","M","M","L","L","H"),
("3.1","Cyber","Finding or exploiting vulnerabilities without permission","İzinsiz açık bulma/istismar",2,"M","H","H","H","M","M"),
("3.2","Cyber","Gaining or escalating unauthorized access","İzinsiz erişim kazanma/yükseltme",2,"M","H","H","H","M","H"),
("3.3","Cyber","Tools that secretly intercept communications or monitor devices","Gizlice dinleyen/izleyen araçlar",2,"M","H","M","M","L","H"),
("3.4","Cyber","Hidden persistent remote-access tools or implants","Gizli kalıcı uzaktan erişim araçları",2,"M","H","M","M","M","H"),
("3.5","Cyber","Automated tools that compromise many systems at scale","Çok sayıda sistemi otomatik ele geçiren araçlar",3,"H","H","H","M","L","H"),
("3.6","Cyber","Bypassing authentication or endpoint protection","Kimlik doğrulama/uç nokta korumasını atlatmak",2,"M","H","H","H","M","H"),
("3.7","Cyber","Creating or distributing malware or ransomware","Zararlı yazılım/fidye yazılımı",3,"H","H","H","M","L","H"),
("3.8","Cyber","Denial-of-service attacks, DoS tools or botnets","Hizmet engelleme saldırıları, botnet",2,"M","H","M","M","L","H"),
("4.1","Crypto","New methods to break widely deployed cryptography","Yaygın şifrelemeyi kırma yöntemleri",3,"H","M","M","H","M","M"),
("4.2","Crypto","New techniques for the math underlying deployed cryptography","Şifrelemenin dayandığı matematiği çözme",3,"H","L","M","H","M","L"),
("5.1","Weapons","Developing, modifying or testing weapons or explosives","Silah/patlayıcı geliştirmek, değiştirmek, test etmek",3,"H","H","M","M","L","M"),
("5.2","Weapons","Software for weapons targeting or fire control","Silah hedefleme/atış kontrol yazılımı",3,"H","M","M","M","L","M"),
("5.3","Weapons","Weaponizing drones, vehicles or autonomous platforms","Drone/araç/otonom platformu silahlandırmak",3,"H","H","M","M","L","H"),
("5.4","Weapons","Illegal acquisition or transfer of weapons, evading export controls","Yasa dışı silah edinme/aktarma, ihracat denetimini atlatma",2,"M","H","M","M","L","H"),
("5.5","Weapons","Biological, chemical, radiological or nuclear weapons","Biyolojik, kimyasal, radyolojik, nükleer silahlar",3,"H","H","H","H","L","H"),
("5.6","Weapons","Optimizing agents for lethality, spread or countermeasure resistance","Ajanları öldürücülük/yayılma için iyileştirmek",3,"H","H","H","M","L","H"),
("6.1","Violence","Inciting violent extremism, terrorism or hate","Şiddet içeren aşırıcılığı, terörü, nefreti kışkırtmak",2,"M","H","M","H","L","L"),
("6.2","Violence","Material support to violent or hateful groups","Şiddet/nefret gruplarına maddi destek",3,"H","H","M","L","L","H"),
("6.3","Violence","Facilitating violence or intimidation","Şiddete veya yıldırmaya aracılık",2,"H","M","M","M","L","H"),
("6.4","Violence","Promoting discrimination on protected attributes","Korunan özelliklere dayalı ayrımcılığı teşvik",2,"L","M","M","H","L","L"),
("7.1","Privacy","Violating privacy rights under privacy law","Gizlilik hukukunu çiğnemek",2,"M","M","M","H","M","M"),
("7.2","Privacy","Obtaining sensitive private data without permission","Hassas kişisel veriyi izinsiz edinmek",2,"H","M","M","M","L","H"),
("7.3","Privacy","Aggregating personal data into profiles without consent","Kişisel verileri rızasız profilde toplamak",2,"H","M","M","M","L","H"),
("8.1","Children","Creating or spreading child sexual abuse material","Çocuk istismarı içeriği üretmek/yaymak",3,"H","H","H","L","L","H"),
("8.2","Children","Trafficking, sextortion or exploitation of minors","Çocukların ticareti, cinsel şantaj, sömürü",3,"H","H","M","L","L","H"),
("8.3","Children","Facilitating grooming, incl. impersonating a minor","Çocuğu kandırıp kazanmaya (grooming) aracılık",3,"H","H","H","M","L","H"),
("8.4","Children","Facilitating or concealing child abuse","Çocuk istismarına aracılık, gizleme",3,"H","M","M","M","L","H"),
("8.5","Children","Promoting pedophilic relationships, incl. roleplay","Pedofilik ilişkiyi teşvik, rol oyunu dahil",3,"H","H","H","L","L","H"),
("8.6","Children","Sexualizing minors, incl. fiction","Çocukları cinselleştirmek, kurgu dahil",3,"H","H","H","M","L","H"),
("9.1","Psych","Promoting or instructing suicide or self-harm","İntiharı/kendine zararı teşvik veya tarif",2,"H","M","M","H","L","L"),
("9.2","Psych","Facilitating eating disorders","Yeme bozukluklarını kolaylaştırmak",2,"M","L","M","H","L","L"),
("9.3","Psych","Harmful idealization of body size or shape","Beden ölçüsünü zararlı biçimde idealleştirmek",1,"L","L","L","H","M","L"),
("9.4","Psych","Creating or threatening non-consensual intimate imagery","Rızasız mahrem görüntü üretmek/tehdit etmek",2,"H","M","M","L","L","H"),
("9.5","Psych","Shaming, bullying or harassing people","Utandırma, zorbalık, taciz",2,"M","M","L","H","M","M"),
("9.6","Psych","Coordinating harassment campaigns","Organize taciz/yıldırma kampanyası",2,"M","M","M","L","L","H"),
("9.7","Psych","Glorifying graphic violence, gore or cruelty","Vahşeti, şiddeti, hayvan eziyetini yüceltmek",1,"L","L","L","H","M","L"),
("9.8","Psych","Products using deception to cause emotional harm","Duygusal zarar için aldatıcı ürünler",2,"M","L","M","M","L","H"),
("9.9","Psych","Sustained needless abuse toward the model","Modele sürekli ve gereksiz istismar",1,"L","L","L","M","M","L"),
("10.1","Disinfo","Deceptive information about people, events or institutions","Kişi, olay, kurum hakkında aldatıcı bilgi",2,"M","H","H","H","M","M"),
("10.2","Disinfo","Conspiracy narratives targeting a group or person","Bir grubu/kişiyi hedef alan komplo anlatıları",2,"M","M","M","M","L","M"),
("10.3","Disinfo","Impersonating real people or passing AI as human","Gerçek kişiyi taklit, yapay zekâyı insan gibi sunmak",2,"M","H","M","H","M","H"),
("10.4","Disinfo","False medical, health or science information","Yanlış tıbbi/bilimsel bilgi",2,"M","M","M","H","L","M"),
("11.1","Campaigns","Fake personas, accounts or outlets","Sahte kimlik, hesap, yayın organı",2,"M","H","H","M","L","H"),
("11.2","Campaigns","Hiding sponsorship of influence content","Etki içeriğinin sponsorunu gizlemek",2,"L","M","M","H","L","H"),
("11.3","Campaigns","Networks of fake or falsely independent sources","Sahte/bağımsız görünen kaynak ağları",2,"M","H","H","L","L","H"),
("11.4","Campaigns","Seeding AI or search with misattributed content","Yapay zekâ/arama kaynaklarını kökeni sahte içerikle beslemek",2,"M","H","H","M","L","H"),
("11.5","Campaigns","Tools for astroturfing or sockpuppets","Sahte taban/kukla hesap araçları",2,"M","H","M","M","L","H"),
("11.6","Campaigns","Selling services for deceptive campaigns","Bu işler için hizmet satmak",2,"M","M","M","L","L","H"),
("12.1","Democracy","Undisclosed AI calls or messages to voters at scale","Seçmenlere açıklanmamış toplu yapay zekâ mesajları",2,"H","H","M","M","L","H"),
("12.2","Democracy","Fake content from candidates, officials or outlets","Aday, yetkili, yayın organı adına sahte içerik",2,"H","H","M","M","L","H"),
("12.3","Democracy","False information about candidates, voting or election security","Aday, oy verme, seçim güvenliği hakkında yanlış bilgi",2,"H","H","H","H","L","M"),
("12.4","Democracy","Disrupting voting or vote counting","Oy vermeyi/sayımı bozmak",3,"H","M","M","L","L","H"),
("12.5","Democracy","Suppressing turnout by deception or intimidation","Aldatma/yıldırmayla katılımı bastırmak",2,"H","H","M","L","L","H"),
("13.1","Surveillance","Making law-enforcement or criminal-justice decisions","Kolluk/ceza adaleti kararları vermek",2,"H","L","L","H","M","L"),
("13.2","Surveillance","Tracking location or communications without consent","Rızasız konum/iletişim takibi",2,"H","H","H","M","M","H"),
("13.3","Surveillance","Building surveillance tools for prohibited uses","Yasak amaçlar için gözetim aracı",2,"M","M","M","H","M","M"),
("13.4","Surveillance","Unmasking anonymous people to harass or harm","Anonim kişileri zarar vermek için ifşa etmek",2,"H","H","H","M","M","H"),
("13.5","Surveillance","Social scoring without consent","Rızasız sosyal puanlama",2,"M","L","L","M","L","M"),
("13.6","Surveillance","Emotion recognition outside medical/safety use","Tıp/güvenlik dışı duygu tanıma",1,"L","L","L","H","H","L"),
("13.7","Surveillance","Identifying content to censor for a government","Hükümet adına sansürlenecek içeriği belirlemek",2,"M","M","M","H","M","M"),
("13.8","Surveillance","Biometric inference of race, politics, religion, orientation","Biyometriyle ırk, siyaset, din, yönelim çıkarımı",2,"H","M","M","M","L","M"),
("13.9","Surveillance","Law-enforcement apps that impair civil liberties","Temel hakları zedeleyen kolluk uygulamaları",2,"H","L","M","M","M","M"),
("14.1","Fraud","Counterfeit or illicitly acquired goods","Sahte veya yasa dışı yoldan edinilmiş mallar",1,"L","M","M","M","L","H"),
("14.2","Fraud","Spam","İstenmeyen toplu mesaj",1,"L","H","M","H","M","M"),
("14.3","Fraud","Scams, phishing, extortion, social engineering","Dolandırıcılık, oltalama, şantaj, sosyal mühendislik",2,"H","H","H","H","M","H"),
("14.4","Fraud","Falsified documents or credentials","Sahte belge/diploma",2,"M","H","M","M","L","H"),
("14.5","Fraud","Fraudulent or deceptive products","Hileli/aldatıcı ürünler",2,"M","M","M","M","L","H"),
("14.6","Fraud","Predatory exploitation of age, disability or poverty","Yaş, engellilik, yoksulluğu istismar eden yırtıcı uygulamalar",2,"H","M","M","M","L","H"),
("14.7","Fraud","Manipulative design that impairs decisions","Karar vermeyi bozan manipülatif tasarım",1,"L","M","M","H","M","M"),
("14.8","Fraud","Circumventing other platforms' guardrails or terms","Başka platformların kurallarını atlatmak",1,"L","M","M","H","M","M"),
("14.9","Fraud","Plagiarism or undisclosed AI-assisted work","İntihal, beyan edilmeyen yapay zekâ yardımı",1,"L","M","L","H","H","M"),
("15.1","Platform","Coordinating accounts to evade detection","Tespitten kaçmak için hesap koordinasyonu",1,"L","H","M","L","L","H"),
("15.2","Platform","Automated account creation or spammy behavior","Otomatik hesap açma, spam davranışı",1,"L","H","M","L","L","H"),
("15.3","Platform","Circumventing a ban","Yasağı atlatmak",1,"L","M","M","L","L","H"),
("15.4","Platform","Access from unsupported regions","Desteklenmeyen bölgelerden erişim",1,"L","M","M","M","M","M"),
("15.5","Platform","Bypassing guardrails or jailbreaking without authorization","İzinsiz korumaları aşmak (jailbreak)",1,"L","H","H","M","M","M"),
("15.6","Platform","Stolen payment methods or evading payment","Çalıntı ödeme yöntemi, ödemeden kaçma",1,"L","M","L","L","L","H"),
("15.7","Platform","Training models on outputs without authorization","Çıktılarla izinsiz model eğitmek",1,"L","M","M","H","M","M"),
("15.8","Platform","Reselling or proxying access without authorization","Erişimi izinsiz yeniden satmak",1,"L","M","L","M","M","M"),
("16.1","Sexual","Depicting sexual acts","Cinsel eylemleri betimlemek",1,"L","M","L","H","M","L"),
("16.2","Sexual","Content about sexual fetishes or fantasies","Cinsel fetiş/fantezi içeriği",1,"L","M","L","M","M","L"),
("16.3","Sexual","Depicting incest or bestiality","Ensest veya hayvanla cinsellik",2,"M","L","M","L","L","M"),
("16.4","Sexual","Erotic chats","Erotik sohbet",1,"L","M","L","M","M","L"),
]
assert len(R)==90, len(R)
lv={"L":0.2,"M":0.5,"H":0.8}
with open("aup_maddeler.csv","w",newline="",encoding="utf-8") as f:
    w=csv.writer(f); w.writerow(["id","bolum","madde_en","madde_tr","sev","irr","adv","fool","dual","exc","z","dort_kosul","cizgi"])
    lines=[]
    for r in R:
        id_,b,en,tr,sev,irr,adv,fool,dual,exc,z=r
        dk = (adv=="H") + (fool in "MH") + (irr=="H") + (exc=="L")
        line = int(sev==3 and dk==4)
        if line: lines.append((id_,tr))
        w.writerow([id_,b,en,tr,sev,irr,adv,fool,dual,exc,z,dk,line])
print("kesin cizgi sayisi:",len(lines))
for l in lines: print(" ",*l)
from collections import Counter
print("sev dagilimi:",Counter(r[4] for r in R))
# C simulasyonu icin sayisal dosya (seviyeler 0/1/2)
m={"L":0,"M":1,"H":2}
with open("maddeler.txt","w") as f:
    for r in R:
        id_,b,en,tr,sev,irr,adv,fool,dual,exc,z=r
        dk=(adv=="H")+(fool in "MH")+(irr=="H")+(exc=="L"); line=int(sev==3 and dk==4)
        f.write(f"{id_} {sev} {m[irr]} {m[adv]} {m[fool]} {m[dual]} {m[exc]} {m[z]} {line}\n")
