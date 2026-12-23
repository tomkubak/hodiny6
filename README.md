# Digitronové hodiny – 6 digitronů

Projekt na EasyEDA (schéma a plošňák) s digitrony Z566M: <https://oshwlab.com/tomkubak/6nixie>

Projekt na EasyEDA (schéma a plošňák) s digitrony IN12B: <https://oshwlab.com/tomkubak/project_vtxglzqd>
### Seznam součástek

|  | Ks | Poznámka |
|---|---|---|
| R 0805 18k | 6× | |
| R 0805 10k | 4× | |
| R 0805 2k2 | 4× | |
| C 1206 100nF/25V | 2x | |
| BC817 SOT23 | 4× | |
| HV5222PJ | 2× | [AliExpress](https://www.aliexpress.com/item/1005012941949353.html)|
| step-up 5V-12V | 1× | [AliExpress](https://www.aliexpress.com/item/1005012613587292.html) |
| step-up 12V-220V | 1× | [AliExpress](https://www.aliexpress.com/item/1005005142595672.html) – pozn.: žlutý drát na GPIO 4 (SHDN) |
| ESP32-C3 supermini | 1× | |

Volitelně pro provoz bez internetu, pouze pro desku Z566M:

|  | Ks |
|---|---|
| DS3231 | 1× |
| 4k7 | 2× |
| CR2032 | |

---

AI slop: ↓

Firmware pro digitronové (nixie) hodiny se šesti digitrony (HH:MM:SS), dvěma drivery **HV5222**
a deskou **ESP32-C3 SuperMini**. Ovládání je přes webovou stránku v telefonu, čas z internetu (NTP)
a volitelně z obvodu RTC DS3231.

## Co umí

- **Přesný čas** – NTP na pozadí, časové pásmo s automatickým letním/zimním časem,
  volitelně RTC DS3231 (drží čas i bez internetu a bez proudu). Bez RTC čas jen z NTP
  nebo ručně z telefonu.
- **Webové rozhraní** – vše se nastavuje z prohlížeče, funguje i jako aplikace na ploše telefonu.
- **Wi-Fi s návratem** – když domácí síť nejde, hodiny vytvoří vlastní síť `hodiny`
  (captive portál – stránka se v telefonu otevře sama).
- **Jas a noční režim** – jas přes PWM, **nejvyšší jas** (ochrana digitronů – posuvník se pohybuje jen
  do zvolené hranice), noční jas nebo úplné vypnutí VN zdroje.
- **Ladění signálů** – časy přenosu do driverů, pulz STR, obnova snímku, frekvence PWM 30 Hz – 20 kHz
  a nejkratší rozsvícení, vše za chodu a s kreslenými průběhy (viz [Signály](#signály)).
  Pokusně i stmívání přes pin VN zdroje.
- **Ochrana katod** – 10 efektů protočení číslic (každou minutu / 10 min / hodinu)
  a denní hloubkové čištění. Náhodný efekt vybírá jen efekty, při kterých digitrony nezhasínají.
- **Datum** – v sekundách 30–33 volitelně DD MM RR.
- **Aktualizace přes Wi-Fi** – webem (`/update`) nebo z PlatformIO (ArduinoOTA), průběh na digitronech.
- **Nastavitelné zapojení desky** – piny CLK / DIN / OE / STR, drivery paralelně nebo do série,
  a **průvodce, který zapojení sám najde** (viz níže).
- **Mapování výstupů** – pro každý digitron a číslici volitelný výstup HV5222 (jiné digitrony,
  jiná deska), plus dva výstupy pro **dvojtečky** (blikají / svítí / vypnuté).
- **Záloha a obnovení nastavení** – celé nastavení do souboru `.json` a zpět, třeba do dalších hodin
  se stejnou deskou.

## Stažení firmwaru

Hotové soubory jsou v [Releases](../../releases):

| Soubor | K čemu |
|---|---|
| `hodiny6_vX.Y.Z_ota.bin` | aktualizace hodin, které už běží (web `/update` nebo PlatformIO) |
| `hodiny6_vX.Y.Z_full.bin` | první nahrání do čisté desky přes USB (adresa `0x0`) |

### První nahrání přes USB

Nejjednodušší je [ESP Web Flasher](https://espressif.github.io/esptool-js/) v Chrome / Edge:
připoj SuperMini kabelem, *Connect*, soubor `_full.bin` na adresu **0x0**, *Program*.

Nebo z příkazové řádky:

```
esptool.py --chip esp32c3 write_flash 0x0 hodiny6_vX.Y.Z_full.bin
```

(Když se deska nepřipojí: drž tlačítko **BOOT**, krátce stiskni **RESET**, pusť BOOT.)

### Aktualizace

Otevři `http://hodiny.local/update` (nebo IP adresu hodin + `/update`) a nahraj `_ota.bin`.
Nastavení i Wi-Fi zůstanou.

## První spuštění

1. Hodiny po startu vytvoří otevřenou Wi-Fi **`hodiny`**. Připoj se k ní telefonem,
   stránka se otevře sama (jinak `http://192.168.4.1`).
2. Na stránce **Wi-Fi** vyber domácí síť a zadej heslo. Hodiny se restartují a připojí.
3. Po připojení ukážou na digitronech svou IP adresu (nejdřív 1. a 2. číslo, pak 3. a 4.,
   každé číslo zarovnané doprava na trojici digitronů). Stránka pak běží na
   `http://hodiny.local` nebo na té IP adrese.

## Výroba dalších hodin (kopírování nastavení)

Když máš jedny hodiny oživené (zapojení, mapování digitronů a dvojteček, jas), další hodiny se stejnou
deskou nastavíš za pár minut – nastavení se z hotových hodin zkopíruje souborem.

**A) Jednou: záloha z hotových hodin**

1. Otevři stránku hotových hodin (např. `http://hodiny.local`).
2. **Systém → Záloha nastavení → Stáhnout zálohu.**
3. Do telefonu/počítače se uloží soubor `hodiny-<název>-<datum>.json`. Ten si schovej – je to „vzor“
   pro všechny další hodiny. Hesla v něm nejsou.

**B) Pro každé nové hodiny (vždy jedny po druhých)**

1. **Nahraj firmware přes USB** – soubor `_full.bin` na adresu `0x0` (viz [První nahrání přes USB](#první-nahrání-přes-usb)).
2. **Připoj se telefonem k Wi-Fi `hodiny`** (otevřená, bez hesla). Stránka se otevře sama,
   jinak zadej `http://192.168.4.1`.
3. **Systém → Záloha nastavení → Obnovit ze souboru → Nahrát zálohu do hodin**, potvrď.
   Hodiny hned převezmou zapojení, mapování, signály i jas. Volbu „Přepsat i název v síti“ nech **vypnutou**.
4. **Wi-Fi → Název v síti:** dej hodinám vlastní jméno (`hodiny1`, `hodiny2`, …) a ulož.
   Dvoje hodiny se stejným jménem se v síti hádají.
5. **Wi-Fi:** vyber domácí síť, zadej heslo, *Připojit a restartovat*.
6. Hodiny se připojí a ukážou svou IP adresu. Stránka pak běží na `http://<jméno>.local`.
7. **Kontrola:** **Systém → Zapojení a test digitronů → Test digitronů → Všechny číslice** – na všech digitronech
   musí jít 0 až 9 popořadě. Pak *Ukončit test*.

Hotovo. Hodiny dělej po jedněch – dokud nemají vlastní jméno, všechny vysílají stejnou síť `hodiny`.

## Výchozí nastavení

Platí po prvním nahrání `_full.bin` i po továrním nastavení (fw 2.12.0):

| Oblast | Výchozí hodnota |
|---|---|
| Wi-Fi | žádná uložená → otevřená síť `hodiny`, stránka na `http://192.168.4.1` |
| Název v síti | `hodiny` (`http://hodiny.local`) |
| NTP | `cz.pool.ntp.org`, `tik.cesnet.cz`, synchronizace každých 6 h |
| Časové pásmo | Praha (SEČ / SELČ, automatický letní čas) |
| Jas | 60 %, nejvyšší jas 100 %, PWM 1000 Hz přes OE |
| Úvodní nula / datum | nula se zobrazuje, datum vypnuté |
| Noční režim | vypnutý (po zapnutí 23:00–6:00, jas 10 %, VN zůstává zapnutý) |
| Rychlé protočení číslic | každou minutu, náhodný efekt |
| Denní hloubkové čištění | zapnuté, začátek ve 3 h, délka 5 min |
| Přenos do driverů | data před CLK 1 µs, pulz CLK 8 µs, data po CLK 2 µs, pulz STR 10 µs, zhasnout během přenosu zapnuto (pauza 20 µs), obnova 1× za s |
| Nejkratší rozsvícení | 0 = neomezovat |
| Vysílací výkon Wi-Fi | 15 dBm |
| RTC DS3231 | zapnuté |
| Heslo pro aktualizace | žádné |
| Mapování výstupů | původní deska (Z566M) |
| Dvojtečky | nezapojené, režim „blikají“ |

## Zapojení

Výchozí zapojení (platí i po továrním nastavení):

| Signál | GPIO | Poznámka |
|---|---|---|
| Drivery | – | výchozí do série (DIN → DOUT → DIN), první driver za ESP řídí digitrony 1–3 |
| CLK | 1 | přes invertující tranzistor |
| DIN | 3 | vstup prvního driveru |
| OE (jas) | 0 | PWM, přes invertující tranzistor |
| STR (strobe) | 2 | aktivní v HIGH, přes invertující tranzistor (volitelný, jde i „nezapojeno“) |
| VN zdroj | 4 | SHDN step-upu 12V-220V (žlutý drát), zapnutý při LOW |
| RTC SDA / SCL | 8 / 9 | DS3231 (pevné; bez RTC volné pro displej) |

Piny displeje i VN zdroje jdou změnit v **Systém → Zapojení a test digitronů → Piny ESP** (GPIO 0–7, 10, 20, 21; bez RTC i 8 a 9).
Pin VN zdroje průvodce hledáním zapojení nikdy nezkouší.

### Drivery HV5222

- **Paralelně** – společný CLK, každý driver má vlastní DIN (DIN1 = digitrony 1–3, DIN2 = 4–6).
- **Do série** – DIN → 1. driver → jeho DOUT → DIN 2. driveru; posílá se 64 bitů.
  Volba *První driver za ESP řídí* určuje, který driver je blíž k ESP
  (když ukazují digitrony 456123 místo 123456, přepni ji).
- **STR** – HV5222 nemá latch. Podle [datasheetu](https://datasheetq.com/pdf-view/HV5222-SUTEX.pdf) STR v LOW
  na driveru sepne **všechny výstupy** bez ohledu na OE, takže pulz po přenosu na okamžik rozsvítí všechny
  číslice. Doporučené nastavení je **Pulz STR = 0** (jen drží klidovou úroveň) a zapnuté *Zhasnout během přenosu*.
  Polarita *STR aktivní v HIGH / LOW* podle toho, jestli vede přes tranzistor.

### Signály

Stránka **Signály** mění přenos i spínání za chodu – posouvej a sleduj digitrony. Ukazuje průběhy na pinech ESP
a délku snímku změřenou v hodinách.

| Volba | Rozsah | K čemu |
|---|---|---|
| Pulz CLK | 1–200 µs | když se číslice trhají, prodloužit; musí pokrýt pomalou hranu tranzistorového převodníku |
| Data před CLK / po CLK | 0–50 µs | setup a hold na DIN |
| Pulz STR | 0–200 µs | 0 = nepulzovat (viz výše) |
| Zhasnout během přenosu, pauza po zhasnutí | 0–1000 µs | skryje probliknutí při posouvání bitů |
| Obnova snímku | jen při změně až 10× za s | opraví číslici rozhozenou rušením |
| Poslat každý snímek | 1–3× | |
| Frekvence PWM přes OE | 30 Hz – 20 kHz | při vyšší jsou pulzy kratší a při nízkém jasu nemusí číslice zapálit |
| Frekvence PWM přes VN zdroj | 50–5000 Hz | pokusné stmívání pinem SHDN |
| Nejkratší rozsvícení | 0–1000 µs | aby zapálily i při nízkém jasu; nejvyšší jas nikdy nepřekročí |

Rozlišení PWM se dopočítá samo (10–13 bitů podle frekvence).

### Test digitronů

**Systém → Zapojení a test digitronů → Test digitronů**:

- **Všechny číslice** – všechny digitrony ukazují postupně stejnou číslici.
- **Výstupy driverů** – svítí vždy jen jeden výstup HV5222 (0–31 driver digitronů 1–3, 32–63 driver 4–6).
  Stránka ukáže číslo výstupu a kterou číslici na něm čeká podle mapování – tak se najde, kam který výstup vede.

Pauza / Zpět / Další jde i ručně, test sám skončí po 30 minutách.

### Mapování výstupů a dvojtečky

**Systém → Zapojení a test digitronů → Mapování výstupů** – tabulka 6 digitronů × 10 číslic. Do každého políčka
se zadá výstup HV5222 (0–31 první driver, 32–63 druhý, prázdné = nezapojeno). Kliknutím do políčka se ten
výstup hned rozsvítí, výstup použitý víckrát je červeně. Pod tabulkou jsou výstupy dvou dvojteček
(HH:MM a MM:SS) a jejich režim, a tlačítka 0–63 pro rozsvícení libovolného výstupu.
Nastavení `cmap` ze starších verzí (2.7–2.9) se převede samo.

Záloha a kopírování nastavení do dalších hodin – viz [Výroba dalších hodin](#výroba-dalších-hodin-kopírování-nastavení).

### Průvodce „Hledat zapojení“

Když nevíš, na kterých pinech co je: **Systém → Zapojení a test digitronů → Najít zapojení automaticky**. Hodiny postupně zkoušejí
piny a ty u každého kroku stiskneš tlačítko, jakmile se na digitronech něco stane:

1. **CLK** – rozsvítí se nějaké číslice,
2. **DIN1** – vlevo 1 2 3 (do série celé 1 2 3 4 5 6),
3. **DIN2** – vpravo 4 5 6 (jen paralelně),
4. **OE** – displej bliká.

**Hledat STR** (až když CLK, DIN a OE fungují) zkouší každý pin s oběma polaritami: dokud displej
bliká, není to ono; správný STR = 1 2 3 4 5 6 svítí klidně. Tento krok počítá s driverem s latchem –
u HV5222 nejspíš STR nenajde, pin nastav ručně.

Během hledání jsou vybrané piny výstupy – odškrtni ty, na kterých je zapojené něco jiného.
Průvodce počítá s invertujícími tranzistory na CLK, DIN i OE.

## Sestavení ze zdrojáků

[PlatformIO](https://platformio.org/) (VS Code nebo příkazová řádka):

```
pio run                      # sestavení
pio run -t upload            # nahrání přes USB
pio run -e ota -t upload     # nahrání přes Wi-Fi (hodiny.local)
```

Ověřeno s Arduino core 2.0.17 (platform espressif32 6.x), ESPAsyncWebServer 3.12, AsyncTCP 3.5,
ElegantOTA 3.1.7, RTClib 2.1.4. Na Macu s Apple Silicon potřebuje toolchain Rosettu
(`softwareupdate --install-rosetta`).

Zdrojáky: `src/main.cpp` (firmware), `src/beta_checks.h` (výpočty a kontroly hodnot), `src/web_ui.h` (webová stránka),
`src/icons.h` (ikony). Test výpočtů na počítači: `c++ -std=c++17 tests/settings_clock.cpp -o /tmp/t && /tmp/t`.

## API

Stránka používá jednoduché JSON API – `GET /api/status`, `GET/POST /api/config`, `POST /api/settime`,
`/api/ntpsync`, `/api/clean`, `/api/test`, `/api/pinscan`, `/api/wifi`, `GET /api/scan`, `/api/restart`, `/api/factory`.
Mapování je v `/api/config` jako `omap` (60 čísel: digitron 1 číslice 0–9, digitron 2 …, −1 = nezapojeno),
dvojtečky `col1`, `col2`, `colmode` (0 vyp., 1 svítí, 2 bliká), nejvyšší jas `maxbright` (1–100 %).
Signály: `srsetup`, `srpulse`, `srhold`, `srstr`, `srwait` (µs), `srrefr` (ms), `srrep`, `srblank`, `pwmfreq`, `hvfreq` (Hz),
`minon` (µs), `dimmode` (0 OE, 1 VN); hodnota mimo rozsah vrátí 400 a nic nezmění. Ve stavu je `tx` (délka a počet
přenosů) a `pwm` (frekvence, bity, svícení v µs). `POST /api/test` s `cmd=out&idx=N` rozsvítí výstup N.
