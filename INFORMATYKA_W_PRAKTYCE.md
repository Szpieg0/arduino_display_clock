# Informatyka w praktyce: serwery, sieci, dyski i szyfrowanie

> Poradnik powstał 11 grudnia 2026 r. jako trzecia część po [PLAN_NAUKI.md](PLAN_NAUKI.md) i [PLAN_PROGRAMISTA_INFORMATYK.md](PLAN_PROGRAMISTA_INFORMATYK.md). Zbiera to, czego informatycy uczą się o sprzęcie, dyskach, sieciach, serwerach i bezpieczeństwie, i przekłada to na Twój sprzęt: Maca mini, serwer z OpenMediaVault (OMV), iPhone'a i zegar na Arduino.
>
> Przykłady w Pythonie, skrypt w Bashu, polecenia restic i podpisywanie commitów zostały przetestowane. Nazwy menu w OMV są po angielsku, tak jak w jego dokumentacji. Polecenia, które coś zmieniają na dyskach, przeczytaj dwa razy, zanim je uruchomisz.

## Spis treści

1. [Jak korzystać z tego pliku](#1-jak-korzystać-z-tego-pliku)
2. [Jak działa komputer](#2-jak-działa-komputer)
3. [Dyski, systemy plików i kopie zapasowe](#3-dyski-systemy-plików-i-kopie-zapasowe)
4. [Sieci komputerowe](#4-sieci-komputerowe)
5. [Serwery i usługi](#5-serwery-i-usługi)
6. [Szyfrowanie i kryptografia](#6-szyfrowanie-i-kryptografia)
7. [Bezpieczeństwo w praktyce](#7-bezpieczeństwo-w-praktyce)
8. [Projekty do domowego laboratorium](#8-projekty-do-domowego-laboratorium)
9. [Słowniczek polsko-angielski](#9-słowniczek-polsko-angielski)
10. [Źródła](#10-źródła)

---

## 1. Jak korzystać z tego pliku

- Każdy rozdział ma teorię w skrócie, polecenia do wypróbowania na Macu albo na serwerze i listę „Umiesz, jeśli…". Kiedy odhaczysz całą listę, idź dalej.
- Nie musisz czytać po kolei. Wracaj do rozdziału wtedy, gdy przyda Ci się w projekcie.
- Ten plik rozwija etap 3 z PLAN_NAUKI i ścieżkę informatyka z PLAN_PROGRAMISTA_INFORMATYK. Czas na niego bierz z tych samych 3–6 h tygodniowo.

| Rozdział | Kiedy | Ile czasu (orientacyjnie) |
|---|---|---|
| 2. Jak działa komputer | w dowolnym momencie | 4–6 h |
| 3. Dyski i kopie zapasowe | **od razu**, zanim zaczniesz trzymać na serwerze coś ważnego | 6–8 h |
| 4. Sieci | etap 3 w PLAN_NAUKI (część 3b) | 12–16 h |
| 5. Serwery i usługi | etap 3 (części 3a i 3c) | 12–16 h |
| 6. Szyfrowanie | ćwiczenia w Pythonie już w etapie 1, reszta w etapie 3 | 8–10 h |
| 7. Bezpieczeństwo | od razu, po trochu | 2–3 h na start |

Dwie zasady na cały plik:

1. **Psuj na kopiach.** Ryzykowne rzeczy (RAID, partycje, zaporę, nowe usługi) ćwicz w maszynie wirtualnej albo w kontenerze, a nie na dysku z danymi.
2. **Zapisuj, co robisz.** Załóż prywatne repozytorium albo notatnik i zapisuj w nim polecenia, które zadziałały, adresy urządzeń i schemat sieci. Haseł tam nie wpisuj, od tego jest menedżer haseł. Administratorzy robią tak na co dzień, a na lekcjach informatyków nazywa się to dokumentacją sieci.

---

## 2. Jak działa komputer

### 2.1 Najważniejsze części

| Część | Co robi | Mac mini (2024) | Typowy serwer domowy |
|---|---|---|---|
| procesor (CPU) | wykonuje instrukcje programów | Apple M4 albo M4 Pro, architektura ARM | Intel albo AMD (x86-64), czasem ARM (np. Raspberry Pi) |
| pamięć RAM | trzyma dane działających programów; po wyłączeniu prądu znika | wspólna dla procesora i grafiki, w jednym układzie z procesorem | moduły DDR4 albo DDR5 na płycie głównej |
| dysk | przechowuje dane na stałe | SSD | HDD na dane, SSD albo pendrive na system |
| grafika (GPU) | obraz i obliczenia równoległe | w układzie M4 | zwykle wbudowana w procesor albo brak |
| płyta główna | łączy wszystkie części | procesor, RAM i grafika są w jednym układzie (SoC) | osobne gniazda na procesor, RAM i dyski |
| karta sieciowa | Ethernet i Wi-Fi | Ethernet 1 Gb/s (opcjonalnie 10 Gb/s), Wi-Fi 6E | zwykle Ethernet 1 Gb/s albo 2,5 Gb/s |
| oprogramowanie układowe (firmware) | uruchamia się jako pierwsze po włączeniu prądu | iBoot (Apple) | UEFI (dawniej BIOS) |

Twój zegar też ma w środku komputer. Arduino Uno R4 WiFi ma mikrokontroler Renesas RA4M1 (Arm Cortex-M4, 48 MHz, 32 KB RAM-u), a Wi-Fi obsługuje osobny moduł ESP32-S3. To ten sam podział na części co w dużym komputerze, tylko w miniaturze.

### 2.2 System operacyjny od środka

Na Arduino nie ma systemu operacyjnego: `loop()` to jedyny program, a `millis()` odczytuje licznik sprzętowy. Na Macu i na serwerze system operacyjny:

- dzieli procesor między setki **procesów** (działających programów) i ich **wątków**, przełączając je tysiące razy na sekundę,
- daje każdemu procesowi własną **pamięć wirtualną**, więc programy nie mogą sobie nawzajem nadpisać danych; gdy brakuje RAM-u, część danych trafia na dysk (swap),
- obsługuje sprzęt przez **sterowniki**, a programy proszą go o dostęp do plików i sieci przez **wywołania systemowe**,
- pilnuje **uprawnień**: zwykły użytkownik nie może zmieniać plików systemu, a `root` (administrator) może wszystko.

Tym wszystkim zajmuje się **jądro** (kernel). Na serwerze jest to jądro Linuksa, a na Macu jądro XNU.

| Do czego | Mac | Serwer (Linux) |
|---|---|---|
| lista procesów | Monitor aktywności albo `ps aux` | `ps aux`, `htop` |
| zakończenie procesu | `kill PID` | `kill PID` |
| pamięć i swap | `top -l 1 \| grep PhysMem` | `free -h` |
| usługi działające w tle | `launchctl list` | `systemctl list-units --type=service --state=running` |

### 2.3 Co się dzieje po naciśnięciu przycisku zasilania

Na typowym PC z Linuksem:

1. Firmware UEFI sprawdza sprzęt (test POST) i szuka dysku, z którego można uruchomić system.
2. Program rozruchowy (zwykle GRUB) wczytuje jądro Linuksa.
3. Jądro uruchamia sterowniki i montuje dysk systemowy.
4. Jądro startuje pierwszy proces, systemd (proces numer 1).
5. systemd uruchamia usługi: sieć, SSH, Dockera i panel OMV.

Na Macu z Apple Silicon łańcuch wygląda podobnie: Boot ROM, iBoot, jądro XNU i launchd (odpowiednik systemd). Każdy etap sprawdza podpis cyfrowy następnego (Secure Boot), więc nikt nie podmieni systemu niezauważenie. Jak działają podpisy cyfrowe, przeczytasz w [rozdziale 6.6](#66-podpisy-cyfrowe-i-certyfikaty).

Na serwerze możesz to podejrzeć:

```bash
systemd-analyze         # ile trwało uruchamianie
systemd-analyze blame   # które usługi startowały najdłużej
journalctl -b -p err    # błędy od ostatniego uruchomienia
```

### 2.4 Sprawdź swój sprzęt

| Co | Mac (Terminal) | Serwer (przez SSH) |
|---|---|---|
| wszystko w skrócie | `system_profiler SPHardwareDataType` | `hostnamectl` |
| procesor | `sysctl -n machdep.cpu.brand_string` | `lscpu` |
| architektura | `uname -m` | `uname -m` |
| RAM | `sysctl -n hw.memsize` (w bajtach) | `free -h` |
| dyski | `diskutil list` | `lsblk -f` |
| wolne miejsce | `df -h` | `df -h` |
| wersja systemu | `sw_vers` | `cat /etc/os-release` |

**Ćwiczenie:** wypełnij tę tabelę dla Maca i serwera i zapisz wyniki w notatkach. To pierwsza strona dokumentacji Twojego laboratorium. Informatycy robią to samo na przedmiotach o sprzęcie (I02 i I06).

### 2.5 ARM i x86: dlaczego to ważne

- Mac mini ma procesor ARM (`uname -m` pokaże `arm64`). Większość PC i wiele serwerów ma procesory x86-64 (`x86_64`, w Dockerze nazywane `amd64`). Raspberry Pi to znowu ARM (`aarch64`).
- Program skompilowany na jedną architekturę nie uruchomi się na drugiej. Na Macu programy na x86 tłumaczy Rosetta 2.
- **Docker:** popularne obrazy z Docker Huba są wydawane w wersjach na obie architektury, więc działają wszędzie. Obraz, który zbudujesz sam na Macu, jest jednak domyślnie przeznaczony na ARM. Jeśli serwer ma procesor x86, zbuduj go tak:

```bash
docker buildx build --platform linux/amd64 -t stacja-api .
```

- Windows Server oficjalnie działa tylko na x86. Co z tym zrobić, opisuje [PLAN_PROGRAMISTA_INFORMATYK.md](PLAN_PROGRAMISTA_INFORMATYK.md#62-windows-i-windows-server-i04-i09).

### 2.6 Jednostki, które mylą wszystkich

- **Bit i bajt:** 1 bajt (B) = 8 bitów (b). Łącze 300 Mb/s pobiera najwyżej ok. 37 MB/s.
- **TB na pudełku i w systemie:** producent liczy 1 TB = 1 000 000 000 000 B. Windows liczy w potęgach 1024, więc ten sam dysk pokaże jako ok. 931 GiB (podpisane „GB"). macOS liczy tak jak producent i pokaże 1 TB. Na Linuksie `df -h` liczy w potęgach 1024, a `df -H` w potęgach 1000.
- **Sieć 1 Gb/s** to teoretycznie 125 MB/s, a przy kopiowaniu plików w praktyce ok. 110–118 MB/s. Dlatego kopiowanie na serwer po kablu 1 Gb/s nie przyspieszy powyżej ok. 115 MB/s, nawet jeśli oba dyski są dużo szybsze.

**Umiesz, jeśli:**

- [ ] wymienisz części komputera i powiesz, do czego służą,
- [ ] wyjaśnisz, czym są proces, pamięć wirtualna i jądro systemu,
- [ ] opiszesz uruchamianie systemu od UEFI do systemd,
- [ ] wiesz, jaką architekturę mają Twój Mac, serwer i Arduino,
- [ ] przeliczysz Mb/s na MB/s i TB na GiB.

**Źródła:** e-materiały INF.02 na [ZPE](https://zpe.gov.pl/a/Da2H5MMUM), odcinki o sprzęcie na kanale Pasja informatyki, darmowa książka o systemach operacyjnych [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/), a dla elektronika [Nand2Tetris](https://www.nand2tetris.org/) (budujesz komputer od bramek logicznych w górę) i filmy [Bena Eatera](https://eater.net/) (komputer 8-bitowy na płytkach stykowych).

---

## 3. Dyski, systemy plików i kopie zapasowe

### 3.1 Rodzaje dysków

| Rodzaj | Jak działa | Prędkość (orientacyjnie) | Do czego |
|---|---|---|---|
| HDD | wirujące talerze magnetyczne i głowica | 100–280 MB/s przy dużych plikach, wolny przy wielu małych | dużo danych tanio: serwer, archiwum |
| SSD SATA | pamięć flash na złączu SATA | do ok. 550 MB/s | system, przyspieszenie starego PC |
| SSD NVMe (M.2) | pamięć flash na szynie PCIe | 2000–7000 MB/s, najnowsze jeszcze więcej | system, bazy danych |
| karta SD, pendrive | pamięć flash z prostym kontrolerem | wolne; przy częstym zapisie szybko się zużywają | Raspberry Pi, przenoszenie plików |

Pamięć flash wytrzymuje ograniczoną liczbę zapisów. Producenci podają ją jako TBW, czyli ile terabajtów można zapisać na dysku w czasie gwarancji. HDD psują się z kolei mechanicznie. Według statystyk Backblaze, obejmujących setki tysięcy dysków, co roku psuje się ok. 1,5–2% z nich. Jeśli masz kilka dysków przez kilka lat, awaria jest więc całkiem prawdopodobna.

Linux nazywa dyski tak: `/dev/sda` i `/dev/sdb` (SATA i USB), `/dev/nvme0n1` (NVMe), `/dev/mmcblk0` (karta SD). Partycje dostają kolejne numery, np. `/dev/sda1` albo `/dev/nvme0n1p1`.

### 3.2 Partycje: MBR i GPT

Partycja to wydzielony fragment dysku z własnym systemem plików. Gdzie partycje się zaczynają i kończą, zapisuje tablica partycji.

| | MBR (stary) | GPT (nowy) |
|---|---|---|
| największy dysk | 2 TiB | praktycznie bez limitu |
| liczba partycji | 4 podstawowe | w Windowsie do 128 |
| uruchamianie systemu | stary BIOS | UEFI |

Nowe dyski zawsze dziel w GPT. Partycje podejrzysz poleceniem `diskutil list` na Macu, `lsblk` albo `sudo fdisk -l` na Linuksie i w Zarządzaniu dyskami (`diskmgmt.msc`) albo w `diskpart` w Windowsie. W OMV dyski czyścisz w **Storage → Disks**, a systemy plików tworzysz i montujesz w **Storage → File Systems**.

### 3.3 Systemy plików

System plików decyduje, jak pliki i katalogi są zapisane na partycji.

| System plików | Gdzie | Zalety | Uwagi |
|---|---|---|---|
| FAT32 | pendrive'y, karty SD, mikrokontrolery | odczyta go każde urządzenie | plik najwyżej 4 GiB, brak uprawnień |
| exFAT | pendrive'y i dyski przenośne | działa na Macu, w Windowsie i w Linuksie, duże pliki | bez księgowania, więc łatwiej o uszkodzenie po wyrwaniu z gniazda |
| NTFS | Windows | uprawnienia, księgowanie | macOS bez dodatków tylko go czyta |
| APFS | macOS, iOS | migawki, szyfrowanie, błyskawiczne kopiowanie | Windows i Linux go nie obsługują |
| ext4 | Linux | sprawdzony i prosty, dobry wybór w OMV | brak migawek |
| XFS | Linux | szybki przy dużych plikach | nie da się go zmniejszyć |
| Btrfs | Linux | migawki, sumy kontrolne, kompresja | RAID 5 i 6 w Btrfs wciąż nie jest stabilny; w OMV migawki tylko z terminala |
| ZFS | serwery (w OMV przez wtyczkę z omv-extras) | sumy kontrolne, migawki, własny RAID | dużo opcji i duże zużycie RAM-u; nie na początek |

- **Księgowanie (journaling):** system plików najpierw zapisuje w dzienniku, co zamierza zmienić. Dzięki temu po zaniku prądu szybko się naprawia.
- **Migawka (snapshot):** zapis stanu plików z danej chwili. Ratuje, gdy przypadkiem usuniesz plik albo aktualizacja coś zepsuje.
- **Montowanie:** w Linuksie nie ma liter dysków. Każdy system plików jest „podpięty" w jakimś katalogu. OMV montuje dyski w katalogach `/srv/dev-disk-by-uuid-…`. Co i gdzie jest zamontowane, pokażą `findmnt` i `lsblk -f`, a zajętość dysków `df -h`.
- **Nie edytuj ręcznie plików konfiguracyjnych, którymi zarządza OMV** (np. `/etc/fstab`). Dokumentacja OMV ostrzega, że ręczne zmiany prędzej czy później zostaną nadpisane. Ustawienia zmieniaj w panelu.

**Co wybrać:** pendrive do Maca i Windowsa sformatuj jako exFAT, dysk z danymi w OMV jako ext4, a dysk USB tylko do Maca jako APFS.

### 3.4 RAID

RAID łączy kilka dysków w jeden, żeby był szybszy, bezpieczniejszy albo jedno i drugie.

| Poziom | Min. dysków | Pojemność | Ile dysków może się zepsuć | Kiedy |
|---|---|---|---|---|
| RAID 0 | 2 | suma wszystkich | żaden | tylko na dane, których nie szkoda |
| RAID 1 | 2 | jeden dysk | wszystkie oprócz jednego | 2 dyski w domowym serwerze |
| RAID 5 | 3 | suma minus jeden dysk | jeden | 3–5 dysków; odbudowa dużych dysków trwa długo |
| RAID 6 | 4 | suma minus dwa dyski | dwa | wiele dużych dysków |
| RAID 10 | 4 | połowa sumy | jeden na pewno, czasem więcej | szybkość i bezpieczeństwo, np. bazy danych |

W OMV klasyczny RAID programowy (mdadm) skonfigurujesz w panelu po zainstalowaniu wtyczki openmediavault-md.

W domach popularna jest też para wtyczek z omv-extras: **SnapRAID i mergerfs**. mergerfs pokazuje kilka dysków jako jeden folder, a SnapRAID co jakiś czas (np. raz na dobę) zapisuje dane parzystości na osobnym dysku. Dyski mogą mieć różne rozmiary, ale dysk parzystości musi być co najmniej tak duży jak największy dysk z danymi. To dobre rozwiązanie na zdjęcia i filmy, które rzadko się zmieniają.

> **RAID to nie kopia zapasowa.** Chroni przed awarią dysku, ale nie przed usunięciem pliku, ransomware, przepięciem, pożarem czy pomyłką w poleceniu. Usunięty plik znika ze wszystkich dysków naraz.

**Ćwiczenie (bezpieczne, w maszynie wirtualnej):** dodaj do Ubuntu Server w UTM dwa małe wirtualne dyski, zbuduj z nich RAID 1, zapisz plik, „zepsuj" jeden dysk i odbuduj macierz. Nazwy dysków sprawdź najpierw poleceniem `lsblk`. Przy tworzeniu macierzy `mdadm` zapyta, czy kontynuować: odpowiedz `y`.

```bash
sudo mdadm --create /dev/md0 --level=1 --raid-devices=2 /dev/vdb /dev/vdc
cat /proc/mdstat                                  # stan macierzy
sudo mkfs.ext4 /dev/md0
sudo mount /dev/md0 /mnt
echo "test" | sudo tee /mnt/plik.txt
sudo mdadm --manage /dev/md0 --fail /dev/vdc      # symulowana awaria
cat /mnt/plik.txt                                 # plik dalej jest
sudo mdadm --manage /dev/md0 --remove /dev/vdc
sudo mdadm --manage /dev/md0 --add /dev/vdc       # „nowy" dysk
watch cat /proc/mdstat                            # odbudowa na żywo (Ctrl+C kończy)
```

### 3.5 SMART: zdrowie dysku

SMART to samodiagnostyka wbudowana w dysk. Dysk sam liczy błędy i umie przeprowadzić test.

| Atrybut (HDD i SSD SATA) | Co znaczy | Kiedy się martwić |
|---|---|---|
| 5 Reallocated_Sector_Ct | sektory zastąpione zapasowymi | gdy liczba rośnie |
| 187 Reported_Uncorrect | błędy, których dysk nie umiał naprawić | każda wartość powyżej 0 |
| 197 Current_Pending_Sector | sektory czekające na sprawdzenie | każda wartość powyżej 0 |
| 198 Offline_Uncorrectable | sektory, których nie da się odczytać | każda wartość powyżej 0 |
| 199 UDMA_CRC_Error_Count | błędy transmisji | zwykle winny jest kabel albo złącze, a nie dysk |

W dyskach NVMe patrz na `Percentage Used` (zużycie), `Available Spare` (zapas pamięci) i `Media and Data Integrity Errors`.

```bash
sudo smartctl -a /dev/sda            # pełny raport
sudo smartctl -t short /dev/sda      # krótki test (kilka minut)
sudo smartctl -l selftest /dev/sda   # wyniki testów
```

Na Macu zainstaluj `brew install smartmontools`, a potem `smartctl -a disk0` pokaże zużycie wbudowanego SSD.

W OMV włącz monitorowanie w **Storage → S.M.A.R.T.**, zaplanuj testy (krótki co tydzień, długi co miesiąc) i ustaw powiadomienia e-mail w **System → Notification**. Wtedy serwer sam da znać, że dysk zaczyna się psuć.

### 3.6 Kopie zapasowe: zasada 3-2-1

- **3** kopie danych (oryginał i dwie kopie),
- na **2** różnych nośnikach,
- w tym **1** poza domem.

| Dane | Oryginał | Kopia 1 | Kopia 2 (poza domem) |
|---|---|---|---|
| pliki z Maca | Mac | Time Machine na serwer OMV | iCloud (dokumenty, zdjęcia) albo zaszyfrowana kopia w chmurze |
| ważne foldery z serwera | serwer | dysk USB (restic, Borg albo rsync) | zaszyfrowana kopia w chmurze albo dysk trzymany u rodziny |
| kod | Mac | klon na serwerze | GitHub |
| bazy danych | kontener z bazą | nocny zrzut (`pg_dump`, `mariadb-dump`) do folderu objętego kopią | razem z tym folderem |

**Kopia to nie synchronizacja.** iCloud Drive, Dysk Google i `rsync --delete` skopiują też usunięcie pliku albo pliki zaszyfrowane przez ransomware. Prawdziwa kopia ma wersje, więc możesz cofnąć się w czasie.

| Narzędzie | Do czego |
|---|---|
| Time Machine | kopie Maca z wersjami, wbudowane w macOS |
| rsync | szybkie kopiowanie i synchronizacja folderów (bez wersji) |
| restic | szyfrowane kopie z wersjami i deduplikacją: na dysk, przez SFTP albo do chmury |
| BorgBackup | podobny do restic; w OMV jest do niego wtyczka |
| rclone | kopiowanie i synchronizacja z dziesiątkami usług w chmurze |

**Time Machine na serwer OMV:**

1. W OMV utwórz folder współdzielony (np. `timemachine`) i osobnego użytkownika, który ma dostęp tylko do niego.
2. W **Services → SMB/CIFS → Shares** udostępnij ten folder, włącz opcję Time Machine i ustaw limit rozmiaru, żeby kopie nie zajęły całego dysku.
3. Na Macu otwórz **Ustawienia systemowe → Ogólne → Time Machine → Dodaj dysk kopii zapasowej**, wybierz udział i zaznacz szyfrowanie kopii.

**Kopia folderu resticiem** (`brew install restic`). Restic łączy się przez SSH, więc wystarczy alias `omv` z [rozdziału 5.2](#52-ssh-jak-należy). Ścieżkę na serwerze zmień na swoją:

```bash
export RESTIC_REPOSITORY=sftp:omv:/srv/dev-disk-by-uuid-XXXX/kopie/mac

restic init                                # raz: tworzy repozytorium i pyta o hasło
restic backup ~/Projekty                   # kopia (kolejne są szybkie, bo tylko zmiany)
restic snapshots                           # lista kopii
restic check                               # czy repozytorium jest całe
restic restore latest --target ~/odtworzone
```

Pliki odtworzą się w `~/odtworzone` razem z pełną ścieżką. Hasła do repozytorium nie da się odzyskać, więc zapisz je w menedżerze haseł. Bez niego kopia jest bezużyteczna.

> **Sprawdzaj odtwarzanie.** Kopia, z której nigdy nie odtworzyłeś danych, to tylko nadzieja. Raz w miesiącu odtwórz jakiś losowy plik.

### 3.7 Bezpieczne usuwanie danych

- Usunięcie pliku i opróżnienie kosza nie niszczy danych. System tylko oznacza miejsce jako wolne, a programy do odzyskiwania danych (np. PhotoRec) potrafią je odczytać.
- **HDD:** wystarczy raz nadpisać cały dysk, np. `sudo shred -v -n 1 /dev/sdX`. Pomyłka w nazwie dysku oznacza skasowanie innego dysku, więc sprawdź ją w `lsblk` dwa razy.
- **SSD i pendrive:** nadpisywanie nie daje gwarancji, bo kontroler rozkłada zapisy po całej pamięci i część starych danych zostaje tam, gdzie system nie sięga. Użyj funkcji Secure Erase albo Sanitize z programu producenta. Najlepiej od początku szyfruj dysk: wtedy wystarczy zniszczyć klucz.
- **Mac:** opcja „Wymaż zawartość i ustawienia" działa w kilka sekund, bo dane na Macu z Apple Silicon są zawsze zaszyfrowane i wystarczy usunąć klucz.

**Ćwiczenie:** zapisz na starym pendrivie kilka zdjęć, usuń je i odzyskaj PhotoRekiem (`brew install testdisk`). Potem szybko sformatuj pendrive i spróbuj jeszcze raz. Zobaczysz, że szybkie formatowanie zwykle nie usuwa danych.

### 3.8 Serwer na karcie SD albo pendrivie

Jeśli system OMV jest na karcie SD albo pendrivie (np. w Raspberry Pi), zainstaluj wtyczkę **openmediavault-flashmemory**. Przenosi ona część częstych zapisów (np. logi) do RAM-u, więc nośnik wolniej się zużywa. Co jakiś czas rób też obraz całej karty, żeby po awarii szybko wrócić do działania.

**Umiesz, jeśli:**

- [ ] wiesz, czym różnią się HDD, SSD SATA i NVMe,
- [ ] dobierzesz system plików do pendrive'a, dysku w serwerze i dysku tylko do Maca,
- [ ] odczytasz raport SMART i powiesz, czy dysk jest zdrowy,
- [ ] wyjaśnisz, dlaczego RAID nie jest kopią zapasową,
- [ ] masz kopie według zasady 3-2-1 i przynajmniej raz odtworzyłeś z nich dane,
- [ ] wiesz, jak bezpiecznie wymazać HDD, a jak SSD.

**Źródła:** [dokumentacja OMV](https://docs.openmediavault.org/), [wiki omv-extras](https://wiki.omv-extras.org/), [dokumentacja restic](https://restic.readthedocs.io/), [BorgBackup](https://www.borgbackup.org/), [Backblaze Drive Stats](https://www.backblaze.com/cloud-storage/resources/hard-drive-test-data) (statystyki awarii dysków), [ArchWiki](https://wiki.archlinux.org/) (artykuły o RAID-zie, SMART i systemach plików).

---

## 4. Sieci komputerowe

### 4.1 Warstwy, czyli jak dane podróżują

| Warstwa TCP/IP | Warstwy ISO/OSI | Za co odpowiada | Przykłady | Adres |
|---|---|---|---|---|
| aplikacji | 7, 6, 5 | co program chce przekazać | HTTP, DNS, NTP, SSH, MQTT | nazwa, np. `api.open-meteo.com` |
| transportowa | 4 | do którego programu i czy niezawodnie | TCP, UDP | port, np. 443 |
| internetowa | 3 | do którego komputera i przez które routery | IP, ICMP (`ping`) | adres IP |
| dostępu do sieci | 2, 1 | przez kabel albo radio do najbliższego urządzenia | Ethernet, Wi-Fi | adres MAC |

Każda warstwa dokłada do danych swój nagłówek, jak kolejną kopertę (to tzw. enkapsulacja). Odbiorca otwiera koperty w odwrotnej kolejności.

**Przykład: Twój zegar pobiera pogodę.**

- Warstwa aplikacji: zapytanie HTTP `GET` do `api.open-meteo.com`, zaszyfrowane TLS (`WiFiSSLClient`).
- Warstwa transportowa: TCP, port 443.
- Warstwa internetowa: pakiet IP z adresu zegara na adres serwera Open-Meteo, przez router domowy i sieć operatora.
- Warstwa dostępu do sieci: Wi-Fi 2,4 GHz do routera.

Czas zegar pobiera inaczej: przez NTP, czyli UDP na port 123. UDP wystarcza, bo to jedno małe zapytanie i jedna odpowiedź. Gdy pakiet zginie, zegar po prostu pyta jeszcze raz. Właśnie dlatego Twój kod ponawia próbę co 5,5 s.

### 4.2 TCP i UDP

| | TCP | UDP |
|---|---|---|
| połączenie | nawiązywane na początku (SYN, SYN-ACK, ACK) | brak, pakiety wysyła się od razu |
| dostarczenie | gwarantowane, w dobrej kolejności | bez gwarancji |
| szybkość | wolniejszy start, większy narzut | szybki i lekki |
| przykłady | HTTP i HTTPS, SSH, SMB, bazy danych | DNS, NTP, DHCP, rozmowy wideo, WireGuard, HTTP/3 |

### 4.3 Adresy IPv4, maska i podsieci

- Adres IPv4 ma 32 bity, zapisane jako cztery liczby od 0 do 255, np. `192.168.1.10`.
- **Maska** mówi, która część adresu oznacza sieć, a która urządzenie (host). Zapis `/24` znaczy, że pierwsze 24 bity to sieć. Odpowiada mu maska `255.255.255.0`.
- **Brama domyślna** to router, do którego komputer wysyła wszystko, co nie jest w jego sieci.

| Zakres | Do czego |
|---|---|
| `10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16` | adresy prywatne w domach i firmach, niewidoczne w internecie |
| `127.0.0.0/8` (zwykle `127.0.0.1`) | localhost, czyli „ten sam komputer" |
| `169.254.0.0/16` | adres awaryjny, gdy nie odpowiada serwer DHCP; jeśli go widzisz, coś jest nie tak |
| `100.64.0.0/10` | CGNAT u operatorów; z tego zakresu Tailscale nadaje adresy Twoim urządzeniom |
| `0.0.0.0` | „wszystkie interfejsy": serwer nasłuchujący na `0.0.0.0` przyjmuje połączenia z każdej sieci |
| `255.255.255.255` | rozgłoszenie do wszystkich w sieci lokalnej |

**Podział na podsieci na przykładzie `192.168.10.0/26`:**

1. Na urządzenia zostaje 32 − 26 = 6 bitów, czyli 2⁶ = 64 adresy.
2. Pierwszy adres to adres sieci, a ostatni to adres rozgłoszeniowy, więc urządzeń może być 64 − 2 = 62.
3. Maska: 256 − 64 = 192, czyli `255.255.255.192`.
4. Sieć `/24` dzieli się na cztery podsieci `/26` co 64 adresy: `.0`, `.64`, `.128` i `.192`.

Sprawdź to w Pythonie:

```python
import ipaddress

siec = ipaddress.ip_network("192.168.10.0/26")
hosty = list(siec.hosts())
print("Maska:          ", siec.netmask)
print("Adresów:        ", siec.num_addresses)
print("Hostów:         ", len(hosty))
print("Adres sieci:    ", siec.network_address)
print("Pierwszy host:  ", hosty[0])
print("Ostatni host:   ", hosty[-1])
print("Rozgłoszeniowy: ", siec.broadcast_address)

print("Sieć /24 podzielona na /26:")
for podsiec in ipaddress.ip_network("192.168.10.0/24").subnets(new_prefix=26):
    print(podsiec)
```

Wynik:

```
Maska:           255.255.255.192
Adresów:         64
Hostów:          62
Adres sieci:     192.168.10.0
Pierwszy host:   192.168.10.1
Ostatni host:    192.168.10.62
Rozgłoszeniowy:  192.168.10.63
Sieć /24 podzielona na /26:
192.168.10.0/26
192.168.10.64/26
192.168.10.128/26
192.168.10.192/26
```

| Prefiks | Maska | Adresów | Urządzeń |
|---|---|---|---|
| /24 | 255.255.255.0 | 256 | 254 |
| /25 | 255.255.255.128 | 128 | 126 |
| /26 | 255.255.255.192 | 64 | 62 |
| /27 | 255.255.255.224 | 32 | 30 |
| /28 | 255.255.255.240 | 16 | 14 |
| /29 | 255.255.255.248 | 8 | 6 |
| /30 | 255.255.255.252 | 4 | 2 |

**Ćwiczenie:** napisz własny kalkulator podsieci bez modułu `ipaddress`, na operacjach bitowych (`&`, `|`, `~`, `<<`), i porównaj wyniki z modułem. Operacje bitowe znasz z Arduino. Zadania z podsieci są też w testach INF.02.

### 4.4 IPv6 w skrócie

- Adres ma 128 bitów i zapisuje się go szesnastkowo, np. `2001:db8::10`, gdzie `::` zastępuje ciąg zer.
- `::1` to localhost. Adresy `fe80::…` działają tylko w sieci lokalnej i ma je każde urządzenie. Adresy publiczne zaczynają się zwykle od `2` albo `3`, a prywatne od `fd`.
- Zwykle nie ma NAT-u i każde urządzenie może mieć publiczny adres. Dlatego przy IPv6 zapora w routerze jest jeszcze ważniejsza.
- Swoje adresy sprawdzisz poleceniem `ifconfig | grep inet6` na Macu i `ip -6 addr` na serwerze. Czy operator daje Ci IPv6, pokaże [test-ipv6.com](https://test-ipv6.com/).

### 4.5 Twoja sieć domowa

```mermaid
flowchart LR
    I(("Internet")) --- R["Router od operatora<br/>NAT, DHCP, DNS, Wi-Fi<br/>192.168.1.1"]
    R ---|kabel| S["Serwer OMV<br/>192.168.1.10"]
    R ---|kabel| M["Mac mini<br/>192.168.1.20"]
    R -.-|"Wi-Fi 5 GHz"| P["iPhone"]
    R -.-|"Wi-Fi 2,4 GHz"| Z["Zegar na Arduino"]
```

Adresy na schemacie są przykładowe. Swoje znajdziesz w panelu routera.

**DHCP** rozdaje adresy w czterech krokach (DORA):

1. Discover: urządzenie pyta całą sieć, czy jest w niej serwer DHCP.
2. Offer: router proponuje adres, np. `192.168.1.37`.
3. Request: urządzenie prosi o ten adres.
4. Acknowledge: router potwierdza i wypożycza adres na określony czas (dzierżawa).

Serwer powinien mieć zawsze ten sam adres. Najprościej ustawisz to w routerze jako rezerwację DHCP dla adresu MAC serwera.

**DNS** tłumaczy nazwy na adresy. Komputer pyta resolver (zwykle router albo serwer operatora). Jeśli resolver nie zna odpowiedzi, pyta po kolei serwery główne, serwery domeny najwyższego poziomu (np. `.com`) i na końcu serwer konkretnej domeny.

| Rekord | Co zawiera | Przykład |
|---|---|---|
| A | adres IPv4 | `stacja.example.pl → 203.0.113.10` |
| AAAA | adres IPv6 | `stacja.example.pl → 2001:db8::10` |
| CNAME | alias innej nazwy | `www.example.pl → example.pl` |
| MX | serwer poczty domeny | `example.pl → mail.example.pl` |
| TXT | dowolny tekst: weryfikacja domeny, SPF, wyzwanie DNS-01 przy certyfikatach | `"v=spf1 …"` |
| NS | serwery DNS odpowiedzialne za domenę | `example.pl → ns1.dostawca.pl` |
| PTR | odwrotnie: adres → nazwa | `10.113.0.203.in-addr.arpa → stacja.example.pl` |

```bash
dig api.open-meteo.com        # pełna odpowiedź
dig +short AAAA google.com    # tylko adresy IPv6
dig +trace pl.pool.ntp.org    # cała droga od serwerów głównych
```

Mac i OMV ogłaszają się też w sieci lokalnej przez mDNS (Bonjour), dlatego serwer zwykle odpowiada pod adresem `nazwa-serwera.local`.

**NAT:** router dostaje od operatora jeden adres publiczny i ukrywa za nim prywatne adresy wszystkich Twoich urządzeń. Z zewnątrz nikt sam nie nawiąże połączenia z Twoim serwerem, chyba że przekierujesz port (port forwarding). Nie rób tego (o tym jest też PLAN_NAUKI).

**CGNAT:** niektórzy operatorzy (zwłaszcza w internecie mobilnym) dają klientom adres prywatny i robią drugi NAT u siebie. Jesteś za CGNAT-em, jeśli adres WAN w panelu routera jest inny niż ten, który pokazuje `curl ifconfig.me`, albo jeśli zaczyna się od `10.`, `192.168.` lub mieści się w zakresie `100.64`–`100.127`. Wtedy przekierowanie portów w ogóle nie zadziała, ale Tailscale działa bez problemu.

### 4.6 Porty, które warto znać

| Port | Protokół | Usługa |
|---|---|---|
| 20, 21 | TCP | FTP (nieszyfrowany, unikaj go) |
| 22 | TCP | SSH i SFTP |
| 25 | TCP | SMTP (poczta między serwerami) |
| 53 | UDP i TCP | DNS |
| 67, 68 | UDP | DHCP |
| 80 | TCP | HTTP |
| 123 | UDP | NTP (Twój zegar) |
| 143, 993 | TCP | IMAP, IMAP z TLS |
| 443 | TCP (i UDP dla HTTP/3) | HTTPS |
| 445 | TCP | SMB (udziały Windowsa i Samba) |
| 1883, 8883 | TCP | MQTT, MQTT z TLS |
| 3306 | TCP | MySQL i MariaDB |
| 3389 | TCP | pulpit zdalny Windowsa (RDP) |
| 5432 | TCP | PostgreSQL |
| 51820 | UDP | WireGuard (domyślnie) |

```bash
sudo ss -tulpn                         # serwer: kto nasłuchuje na portach
sudo lsof -nP -iTCP -sTCP:LISTEN       # to samo na Macu
nc -vz nazwa-serwera.local 22          # czy port na serwerze jest otwarty
```

### 4.7 Przełączniki, VLAN-y i routing

- **Przełącznik (switch)** łączy urządzenia w jednej sieci. Zapamiętuje, pod którym portem jest który adres MAC, i wysyła dane tylko tam, gdzie trzeba.
- **Router** łączy różne sieci. Dla każdego pakietu sprawdza tablicę routingu i wybiera, dokąd go wysłać. Domowy router to w praktyce router, przełącznik, punkt dostępowy Wi-Fi oraz serwer DHCP i DNS w jednym pudełku.
- **VLAN** dzieli jeden przełącznik na kilka osobnych sieci, np. domową, dla gości i dla urządzeń IoT. Port typu access należy do jednego VLAN-u, a port typu trunk przenosi wiele VLAN-ów oznaczonych tagami (standard 802.1Q).
- **STP** wyłącza pętle w sieci. Bez niego jeden kabel wpięty oboma końcami w ten sam przełącznik potrafi zatrzymać całą sieć (burza rozgłoszeniowa).

| Do czego | Mac | Linux | Windows |
|---|---|---|---|
| tablica routingu | `netstat -rn` | `ip route` | `route print` |
| sąsiedzi w sieci (ARP) | `arp -a` | `ip neigh` | `arp -a` |

Konfigurację przełączników i routerów (VLAN-y, routing, ACL) przećwiczysz w Packet Tracerze, patrz [PLAN_PROGRAMISTA_INFORMATYK.md, rozdział 6.4](PLAN_PROGRAMISTA_INFORMATYK.md#64-sieci-i07-i08). W domu wystarczy prosty krok: jeśli router ma sieć dla gości, podłącz do niej gości i urządzenia IoT, np. zegar, żeby nie widziały Twojego Maca ani serwera. Wyjątek to urządzenia, które muszą rozmawiać z serwerem, np. w projekcie stacji pomiarowej.

### 4.8 Wi-Fi

- **2,4 GHz:** większy zasięg, mniejsza prędkość, więcej zakłóceń (sąsiednie sieci, mikrofalówki, Bluetooth). Twój zegar działa tylko w tym paśmie, bo moduł ESP32-S3 nie obsługuje 5 GHz.
- **5 GHz i 6 GHz:** dużo szybciej, ale mniejszy zasięg i słabszy sygnał za ścianami. Do 6 GHz potrzebne jest Wi-Fi 6E albo Wi-Fi 7. Mac mini 2024 ma Wi-Fi 6E.
- W paśmie 2,4 GHz kanały nachodzą na siebie, dlatego sąsiednie sieci powinny używać kanałów, które się nie pokrywają (zwykle 1, 6 i 11).
- **Zabezpieczenia:** używaj WPA3 albo WPA2 z AES. WEP i WPA z TKIP są złamane. Wyłącz WPS, bo jego PIN da się odgadnąć.
- Na Macu kliknij ikonę Wi-Fi z wciśniętym klawiszem Option, a zobaczysz kanał, pasmo, siłę sygnału (RSSI) i poziom szumu.

### 4.9 Szukanie usterek

| Do czego | Mac | Linux | Windows |
|---|---|---|---|
| moje adresy | `ifconfig`, `ipconfig getifaddr en0` | `ip addr` | `ipconfig /all` |
| czy host odpowiada | `ping` | `ping` | `ping` |
| którędy idą pakiety | `traceroute` | `traceroute`, `tracepath` | `tracert` |
| DNS | `dig` | `dig` | `nslookup`, `Resolve-DnsName` |
| czy port jest otwarty | `nc -vz host port` | `nc -vz host port` | `Test-NetConnection host -Port port` |
| prędkość łącza | `networkQuality` | `iperf3` | `iperf3` |
| podgląd pakietów | Wireshark | `tcpdump`, Wireshark | Wireshark |

Na Macu `networksetup -listallhardwareports` pokaże, który interfejs (`en0`, `en1`…) to Ethernet, a który Wi-Fi. Brakujące narzędzia na serwerze doinstalujesz poleceniem `sudo apt install dnsutils iperf3 traceroute`.

**Metoda „od dołu do góry".** Gdy „internet nie działa", sprawdzaj warstwy po kolei:

1. Czy kabel jest podłączony, a Wi-Fi połączone?
2. Czy masz adres IP? Adres `169.254.x.x` oznacza, że nie odpowiada serwer DHCP.
3. `ping` do bramy (routera). Nie działa? Problem jest w sieci lokalnej.
4. `ping 1.1.1.1`. Nie działa? Problem jest w routerze albo u operatora.
5. `dig +short github.com`. Brak adresu, choć poprzedni krok działał? Problem z DNS.
6. `curl -I https://github.com`. Nie działa? Problem z HTTPS, certyfikatem albo zaporą.

Tej samej metody uczą się informatycy na przedmiocie o szukaniu usterek (I11).

### 4.10 Ćwiczenia

1. **DNS i NTP w Wiresharku.** Pobierz Wiresharka ze strony [wireshark.org](https://www.wireshark.org/), zacznij przechwytywanie na swoim interfejsie i wpisz filtr `dns or ntp`. W Terminalu uruchom `dig github.com` i `sntp pool.ntp.org`. Znajdź zapytania i odpowiedzi, sprawdź porty i czas odpowiedzi. Tak samo wygląda ruch Twojego zegara.
2. **Prędkość sieci domowej.** Na serwerze uruchom `iperf3 -s`, a na Macu `iperf3 -c nazwa-serwera.local`. Zmierz prędkość po kablu i przez Wi-Fi i porównaj wyniki z [rozdziałem 2.6](#26-jednostki-które-mylą-wszystkich).
3. **Droga pakietów.** Uruchom `traceroute github.com` i `traceroute pl.pool.ntp.org`. Ile routerów jest po drodze i gdzie kończy się sieć Twojego operatora?
4. **Własne rekordy DNS.** Na [messwithdns.net](https://messwithdns.net/) tworzysz rekordy w prawdziwej domenie i na żywo widzisz zapytania o nie.
5. **Kalkulator podsieci** z rozdziału 4.3.
6. **Mapa sieci domowej.** Spisz urządzenia z panelu routera i z wyniku `arp -a`: nazwa, adres IP, adres MAC, kabel czy Wi-Fi. Narysuj schemat w Mermaidzie (jak wyżej) i ustaw w routerze rezerwację DHCP dla serwera.

**Umiesz, jeśli:**

- [ ] opowiesz, jak zapytanie zegara do `api.open-meteo.com` przechodzi przez wszystkie warstwy,
- [ ] podzielisz sieć na podsieci dla dowolnej maski,
- [ ] wiesz, co robią DHCP, DNS i NAT, i sprawdzisz je poleceniami,
- [ ] wiesz, czy jesteś za CGNAT-em,
- [ ] znajdziesz usterkę metodą „od dołu do góry",
- [ ] odczytasz proste przechwycenie w Wiresharku.

**Źródła:** kursy Networking Basics i Packet Tracer w [Cisco Networking Academy](https://www.netacad.com/), [Practical Networking](https://www.practicalnetworking.net/), [messwithdns.net](https://messwithdns.net/), [Wireshark](https://www.wireshark.org/), [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/) (programowanie sieciowe w C, przyda się przy C++), książka „Computer Networking: A Top-Down Approach" (Kurose, Ross).

---

## 5. Serwery i usługi

### 5.1 Czym jest serwer

Serwerem nazywa się zarówno program, który czeka na zapytania i na nie odpowiada, jak i komputer, na którym takie programy działają. Twój OMV to Debian z panelem WWW do zarządzania dyskami, udziałami, użytkownikami i usługami.

Usługi działają w tle, a zarządza nimi systemd:

```bash
systemctl status ssh                    # czy usługa działa
sudo systemctl restart ssh              # restart usługi
journalctl -u ssh -n 50                 # ostatnie 50 linii logów usługi
journalctl -u ssh --since "1 hour ago"  # logi z ostatniej godziny
```

Zasada w OMV: **ustawienia systemu zmieniaj w panelu, a własne aplikacje uruchamiaj w kontenerach** (wtyczka Compose z omv-extras). Wtedy aktualizacje OMV nie zepsują Twoich aplikacji, a Twoje aplikacje nie zepsują OMV.

### 5.2 SSH jak należy

1. Na Macu utwórz klucz poleceniem z ramki poniżej i ustaw dla niego hasło. Komentarz (`mac-mini`) pomoże rozpoznać klucz, gdy kiedyś trzeba będzie go usunąć, np. po zgubieniu urządzenia.
2. W OMV utwórz zwykłego użytkownika i dodaj go do grup `_ssh` (logowanie przez SSH) i `sudo` (polecenia administratora).
3. Skopiuj klucz publiczny i wklej go w **Users → Users → (Twój użytkownik) → Edit → Public keys**.
4. Sprawdź, czy logowanie kluczem działa.
5. Dopiero teraz w **Services → SSH** wyłącz logowanie roota i logowanie hasłem. Uwierzytelnianie kluczem zostaw włączone. Dokumentacja OMV zaleca wyłączenie logowania roota zaraz po instalacji.

```bash
ssh-keygen -t ed25519 -C "mac-mini"       # krok 1
pbcopy < ~/.ssh/id_ed25519.pub            # krok 3: klucz publiczny do schowka
ssh twoj-login@nazwa-serwera.local        # krok 4
```

Przy pierwszym połączeniu SSH pokaże odcisk klucza serwera. Co z nim zrobić, opisuje [rozdział 6.8](#68-klucze-ssh-od-środka).

Plik `~/.ssh/config` na Macu skraca polecenia:

```
Host omv
    HostName 192.168.1.10
    User twoj-login
    IdentityFile ~/.ssh/id_ed25519
    AddKeysToAgent yes
    UseKeychain yes
```

Od teraz wystarczy `ssh omv`. Opcja `UseKeychain` zapisuje hasło klucza w pęku kluczy macOS, więc nie musisz go wpisywać za każdym razem.

Przydatne na co dzień:

```bash
rsync -avh --progress ~/Projekty/ omv:/srv/dev-disk-by-uuid-XXXX/kopie/projekty/
ssh -L 8081:localhost:8081 omv   # tunel: http://localhost:8081 na Macu prowadzi do portu 8081 na serwerze
```

- W `rsync` ukośnik na końcu źródła znaczy „zawartość katalogu". Bez niego na serwerze powstanie dodatkowy katalog `Projekty`. Na Macu zainstaluj aktualne rsync: `brew install rsync`.
- Tunel przydaje się do usług, które na serwerze nasłuchują tylko na `127.0.0.1`, np. phpMyAdmin ze stosu z [PLAN_PROGRAMISTA_INFORMATYK.md](PLAN_PROGRAMISTA_INFORMATYK.md#55-programowanie-aplikacji-javascript-i-php-i16), gdy uruchomisz go na serwerze. W OMV tunele trzeba włączyć w **Services → SSH** (opcja tunneling).
- Jeśli chcesz mieć na serwerze katalog domowy, włącz **Users → Settings → User home directory** i wybierz dla niego folder współdzielony.

### 5.3 Usługi warte poznania

| Usługa | Do czego | Jak na Twoim serwerze |
|---|---|---|
| SMB (Samba) | udziały plików dla Maca i Windowsa | panel OMV: Services → SMB/CIFS |
| NFS | udziały plików między Linuksami | panel OMV: Services → NFS |
| SFTP i rsync | bezpieczne kopiowanie przez SSH | działa razem z SSH |
| Docker Compose | aplikacje w kontenerach | wtyczka Compose z omv-extras |
| VPN (Tailscale, WireGuard) | dostęp do domu spoza domu | [rozdział 5.5](#55-vpn-dostęp-do-domu-spoza-domu) |
| odwrotne proxy (Caddy, Nginx Proxy Manager) | jeden adres HTTPS dla wielu aplikacji | kontener, [rozdział 5.6](#56-odwrotne-proxy-domeny-i-https-w-domu) |
| DNS z blokowaniem reklam (Pi-hole, AdGuard Home) | własny serwer DNS dla całej sieci | kontener, a w routerze adres serwera jako DNS |
| bazy danych (PostgreSQL, MariaDB) | dane Twoich aplikacji | kontener |
| monitoring (Uptime Kuma, Netdata, Grafana) | czy wszystko działa, wykresy | kontener, [rozdział 5.7](#57-monitoring-i-logi) |
| Git (Forgejo) | własny „GitHub" w domu | kontener |
| powiadomienia (ntfy) | powiadomienia na iPhone'a z Twoich skryptów | kontener albo publiczny serwer ntfy.sh |
| broker MQTT (Mosquitto) | komunikacja urządzeń IoT, np. Arduino | kontener |
| multimedia (Jellyfin) | filmy i muzyka w sieci domowej | kontener |
| Home Assistant | automatyka domowa | kontener |

Panel OMV domyślnie działa na porcie 80. Jeśli odwrotne proxy ma używać portów 80 i 443, przenieś panel na inny port w **System → Workbench**.

**Pułapka: kontenery i porty.** Port opublikowany w Dockerze jako `8080:80` jest dostępny z całej sieci, nawet jeśli zapora (np. ufw) go blokuje, bo Docker sam dopisuje swoje reguły. Usługę, która ma być dostępna tylko na serwerze, publikuj jako `127.0.0.1:8080:80`, a do reszty dochodź tunelem SSH albo przez odwrotne proxy.

### 5.4 Maszyny wirtualne i kontenery

| | Maszyna wirtualna | Kontener |
|---|---|---|
| co uruchamia | cały system z własnym jądrem | odizolowany proces na jądrze gospodarza |
| start | minuty | sekundy |
| zasoby | dużo, RAM przydzielony na stałe | mało |
| inny system | tak, np. Windows na Macu | nie, kontener z Linuksem potrzebuje jądra Linuksa |
| przykłady | UTM, VirtualBox, KVM, Proxmox | Docker, Podman |
| kiedy | inny system, ćwiczenia z administracji, Windows Server | aplikacje i usługi |

Docker Desktop i OrbStack na Macu uruchamiają w tle małą maszynę wirtualną z Linuksem, a kontenery działają dopiero w niej. Na serwerze OMV maszyny wirtualne uruchomisz wtyczką KVM z omv-extras, jeśli serwer ma procesor x86 z włączoną w UEFI wirtualizacją.

### 5.5 VPN: dostęp do domu spoza domu

VPN tworzy zaszyfrowany tunel między urządzeniem a siecią domową.

- **Tailscale** (polecany na start) działa na WireGuardzie. Sam łączy Twoje urządzenia, działa za CGNAT-em i nie wymaga otwierania portów. Zainstaluj go na Macu, iPhonie i serwerze. Urządzenia dostaną adresy `100.x.y.z`, a dzięki MagicDNS serwer będzie dostępny pod swoją nazwą z każdego miejsca.
- **Sam WireGuard** (wtyczka z omv-extras) uczy więcej (klucze, adresacja, routing), ale wymaga przekierowania jednego portu UDP i publicznego adresu IP. Za CGNAT-em nie zadziała.

Na serwerze:

```bash
tailscale status                  # urządzenia w Twojej sieci Tailscale
tailscale ping nazwa-telefonu     # czy połączenie jest bezpośrednie, czy przez przekaźnik
```

**Ćwiczenie:** na iPhonie wyłącz Wi-Fi i przez internet komórkowy otwórz panel OMV, korzystając z Tailscale. Potem sprawdź na serwerze `tailscale status`.

### 5.6 Odwrotne proxy, domeny i HTTPS w domu

Gdy na serwerze działa kilka aplikacji, każda ma swój port (8000, 3000, 3001…), a przeglądarka ostrzega, że połączenie nie jest bezpieczne. Odwrotne proxy rozwiązuje oba problemy: przyjmuje wszystkie połączenia HTTPS na porcie 443 i po nazwie przekazuje je do właściwej aplikacji.

```mermaid
flowchart LR
    P["Przeglądarka<br/>na Macu albo iPhonie"] -->|"HTTPS, port 443"| C["Odwrotne proxy<br/>(Caddy)"]
    C -->|"stacja.twojadomena.pl"| A["API stacji<br/>port 8000"]
    C -->|"grafana.twojadomena.pl"| G["Grafana<br/>port 3000"]
    C -->|"status.twojadomena.pl"| U["Uptime Kuma<br/>port 3001"]
```

**Wariant A: Tailscale Serve (najprostszy).** Na serwerze:

```bash
tailscale serve --bg 8000
```

Aplikacja z portu 8000 będzie dostępna pod adresem `https://nazwa-serwera.nazwa-sieci.ts.net` z prawdziwym certyfikatem, ale tylko dla Twoich urządzeń w Tailscale. Wcześniej włącz w panelu administracyjnym Tailscale MagicDNS i certyfikaty HTTPS. `tailscale serve status` pokaże, co jest udostępnione, a `tailscale serve reset` wszystko wyłączy.

Nazwy z certyfikatów trafiają do publicznych rejestrów (Certificate Transparency), więc nazwa serwera i sieci w Tailscale nie powinny zdradzać niczego prywatnego.

**Wariant B: własna domena, Caddy i Let's Encrypt.** Tak to wygląda w firmach.

1. Kup domenę albo sprawdź, czy GitHub Student Developer Pack ma akurat ofertę darmowej domeny.
2. W DNS domeny ustaw rekordy A dla nazw, np. `stacja.twojadomena.pl`, na adres serwera w Tailscale (`100.x.y.z`) albo w sieci domowej. Z internetu i tak nikt się wtedy nie połączy.
3. Certyfikat wyda Let's Encrypt po wyzwaniu DNS-01. Caddy przez API dostawcy DNS dopisze rekord TXT i w ten sposób udowodni, że domena jest Twoja. Nie trzeba otwierać żadnych portów.

`Caddyfile` dla domeny w Cloudflare:

```
stacja.twojadomena.pl {
	tls {
		dns cloudflare {env.CF_API_TOKEN}
	}
	reverse_proxy stacja-api:8000
}

grafana.twojadomena.pl {
	tls {
		dns cloudflare {env.CF_API_TOKEN}
	}
	reverse_proxy grafana:3000
}
```

Zwykły Caddy nie ma modułów do obsługi dostawców DNS, więc obraz trzeba zbudować samemu:

```dockerfile
FROM caddy:2-builder AS builder
RUN xcaddy build --with github.com/caddy-dns/cloudflare

FROM caddy:2
COPY --from=builder /usr/bin/caddy /usr/bin/caddy
```

Token API trzymaj w pliku `.env`, nie w `Caddyfile` i nie w repozytorium. Jeśli wolisz klikać, [Nginx Proxy Manager](https://nginxproxymanager.com/) robi to samo z panelu WWW i obsługuje wielu dostawców DNS. Niektóre routery blokują odpowiedzi DNS z adresami prywatnymi (ochrona przed tzw. DNS rebinding). Jeśli nazwa nie działa w domu, dodaj w routerze wyjątek dla swojej domeny.

**Wariant C: własny urząd certyfikacji (do nauki).** Narzędzie [mkcert](https://github.com/FiloSottile/mkcert) tworzy na Macu lokalny urząd certyfikacji (CA) i dodaje go do zaufanych:

```bash
brew install mkcert
mkcert -install              # tworzy lokalny urząd i dodaje go do zaufanych
mkcert stacja.home.arpa      # certyfikat i klucz dla tej nazwy
```

Nazwa `home.arpa` jest zarezerwowana dla sieci domowych. Na iPhonie certyfikat urzędu trzeba zainstalować jako profil, a potem włączyć zaufanie w **Ustawienia → Ogólne → To urządzenie → Ustawienia zaufania certyfikatów**. Klucz urzędu (`mkcert -CAROOT` pokaże, gdzie leży) chroń jak hasło: kto go zdobędzie, może podszyć się pod dowolną stronę na Twoich urządzeniach. Ten wariant najlepiej pokazuje, jak działa łańcuch zaufania z [rozdziału 6.6](#66-podpisy-cyfrowe-i-certyfikaty).

**Nie wystawiaj usług do internetu przez przekierowanie portów.** Jeśli kiedyś zechcesz coś pokazać światu, użyj Tailscale Funnel albo hostingu.

### 5.7 Monitoring i logi

```bash
journalctl -p err -b                  # błędy od ostatniego uruchomienia
docker compose logs -f --tail 50 db   # logi kontenera na żywo
```

- W OMV logi i wykresy wydajności znajdziesz w menu **Diagnostics**.
- **Uptime Kuma** co minutę sprawdza, czy usługi odpowiadają (strona, port, ping, kontener), i wysyła powiadomienie, np. przez ntfy na iPhone'a.
- **Netdata** pokazuje na żywo szczegółowe wykresy procesora, pamięci, dysków i sieci.
- **Prometheus i Grafana** to standard w firmach. Są trudniejsze, ale warto je poznać w etapie 3.

**Skrypt: powiadomienie, gdy kończy się miejsce na dysku.**

```bash
#!/usr/bin/env bash
set -euo pipefail

PROG=90                               # próg w procentach
KATALOG="/srv/dev-disk-by-uuid-XXXX"  # punkt montowania dysku z danymi
TEMAT="twoj-dlugi-losowy-temat"       # temat w ntfy, wymyśl własny

UZYCIE=$(df --output=pcent "$KATALOG" | tail -n 1 | tr -dc '0-9')
if [ "$UZYCIE" -ge "$PROG" ]; then
    curl -s -d "Dysk serwera zajęty w ${UZYCIE}%" "https://ntfy.sh/$TEMAT"
fi
```

Nadaj skryptowi prawo wykonywania (`chmod +x sprawdz_dysk.sh`) i uruchamiaj go co godzinę, np. w **System → Scheduled Tasks** w OMV. Temat w publicznym ntfy.sh działa jak hasło: kto go zna, ten czyta powiadomienia. Dlatego wymyśl długą, losową nazwę albo postaw własny serwer ntfy. Taki skrypt możesz zgłosić do programu BASHED opisanego w PLAN_NAUKI.

### 5.8 Windows Server i Active Directory w skrócie

| Pojęcie | Co znaczy |
|---|---|
| domena | wspólna baza kont i komputerów w firmie albo szkole |
| kontroler domeny | serwer z Active Directory, który sprawdza logowania |
| Active Directory (AD) | katalog użytkowników, grup, komputerów i uprawnień |
| jednostka organizacyjna (OU) | „folder" w AD, np. Uczniowie i Nauczyciele |
| zasady grupy (GPO) | ustawienia narzucane komputerom i użytkownikom, np. tapeta albo blokada Panelu sterowania |
| DNS w domenie | AD nie działa bez DNS, bo przez DNS komputery szukają kontrolera domeny |
| Kerberos | logowanie za pomocą biletów, bez przesyłania hasła przez sieć |

Tak zwykle działają sieci w szkołach i firmach: jedno konto pozwala zalogować się na każdym komputerze w pracowni. Ćwiczenia znajdziesz w [PLAN_PROGRAMISTA_INFORMATYK.md, rozdział 6.2](PLAN_PROGRAMISTA_INFORMATYK.md#62-windows-i-windows-server-i04-i09).

### 5.9 Chmura

Chmura to cudze serwery wynajmowane na godziny albo miesiące. Najprostsza forma to VPS, czyli wirtualny serwer z Linuksem i publicznym adresem IP. Wszystko z tego rozdziału działa tam tak samo, ale serwer od pierwszej minuty jest wystawiony do internetu. Dlatego od razu włączasz SSH tylko z kluczem, zaporę i automatyczne aktualizacje. Dostawcy zwykle wymagają pełnoletności i karty płatniczej, więc to raczej plan na później. Na razie wystarczy Ci domowe laboratorium.

**Umiesz, jeśli:**

- [ ] logujesz się na serwer kluczem, a logowanie hasłem i logowanie roota masz wyłączone,
- [ ] sprawdzisz, która usługa nasłuchuje na którym porcie,
- [ ] odróżniasz maszynę wirtualną od kontenera i wiesz, kiedy użyć której,
- [ ] łączysz się z serwerem spoza domu bez otwierania portów,
- [ ] Twoja aplikacja działa pod adresem HTTPS z ważnym certyfikatem,
- [ ] dostajesz powiadomienie, gdy usługa przestaje działać albo kończy się miejsce na dysku.

**Źródła:** [dokumentacja OMV](https://docs.openmediavault.org/), [wiki omv-extras](https://wiki.omv-extras.org/), [Docker: Get started](https://docs.docker.com/get-started/), [Tailscale Serve](https://tailscale.com/kb/1312/serve), [HTTPS w Tailscale](https://tailscale.com/kb/1153/enabling-https), [dokumentacja Caddy](https://caddyserver.com/docs/), [Linux Upskill Challenge](https://linuxupskillchallenge.org/), [dokumentacja Ubuntu Server](https://documentation.ubuntu.com/server/).

---

## 6. Szyfrowanie i kryptografia

### 6.1 Kodowanie, skrót i szyfrowanie to trzy różne rzeczy

| | Kodowanie | Funkcja skrótu (hash) | Szyfrowanie |
|---|---|---|---|
| po co | zapisać dane w innej postaci | „odcisk palca" danych | ukryć dane przed obcymi |
| czy da się odwrócić | tak, każdy może | nie | tak, ale tylko z kluczem |
| klucz | brak | brak | jest |
| przykłady | Base64, UTF-8, zapis szesnastkowy | SHA-256, SHA-3, BLAKE3 | AES, ChaCha20, RSA |
| uwaga | Base64 to nie szyfr! | MD5 i SHA-1 są złamane, nie używaj ich do zabezpieczeń | nie wymyślaj własnych algorytmów |

```bash
printf 'Ala ma kota' | base64                 # QWxhIG1hIGtvdGE=
printf 'QWxhIG1hIGtvdGE=' | base64 --decode   # Ala ma kota
```

### 6.2 Funkcje skrótu

Funkcja skrótu zamienia dowolne dane na krótki „odcisk palca" o stałej długości. SHA-256 daje 256 bitów, czyli 64 znaki szesnastkowe. Dobra funkcja skrótu:

- dla tych samych danych zawsze daje ten sam wynik,
- przy najmniejszej zmianie danych daje zupełnie inny wynik (efekt lawinowy),
- nie pozwala odtworzyć danych ze skrótu ani znaleźć dwóch różnych danych z tym samym skrótem (kolizji).

```
$ printf 'Ala ma kota' | shasum -a 256
124bfb6284d82f3b1105f88e3e7a0ee02d0e525193413c05b75041917022cd6e  -
$ printf 'Ala ma kota.' | shasum -a 256
9b9ae722342758f4bb6a5dd94470ddfab3c95cda15186231f53bb4666e657605  -
```

Jedna kropka zmieniła 139 z 256 bitów skrótu. Na Linuksie zamiast `shasum -a 256` użyj `sha256sum`.

Do czego służą skróty:

- do sprawdzania, czy pobrany plik nie jest uszkodzony ani podmieniony (np. obraz systemu Ubuntu i plik `SHA256SUMS` z jego strony),
- w Gicie: identyfikator każdego commita to skrót jego zawartości i całej historii, więc przeszłości nie da się niezauważenie zmienić,
- w podpisach cyfrowych ([rozdział 6.6](#66-podpisy-cyfrowe-i-certyfikaty)) i przy przechowywaniu haseł ([rozdział 6.5](#65-hasła-jak-przechowuje-je-serwer)).

### 6.3 Szyfrowanie symetryczne

Ten sam klucz szyfruje i odszyfrowuje dane. To szybkie, dlatego tak szyfruje się prawie wszystkie dane.

- **AES** (klucze 128 albo 256 bitów) to światowy standard. Procesory Apple, Intela i AMD mają do niego specjalne instrukcje.
- **ChaCha20** jest szybki także bez takich instrukcji, dlatego używa go np. WireGuard.
- Wybieraj zawsze tryb uwierzytelniony (AES-GCM, ChaCha20-Poly1305). Wykrywa on także próbę zmiany zaszyfrowanych danych.

Czy klucza nie da się po prostu zgadnąć? Kluczy 128-bitowych jest 2¹²⁸, czyli ok. 3,4 × 10³⁸. Nawet przy bilionie prób na sekundę sprawdzenie wszystkich zajęłoby ok. 10¹⁹ lat, setki milionów razy dłużej, niż istnieje wszechświat. Dlatego atakujący celują w ludzi, hasła i błędy w programach, a nie w sam algorytm.

W Pythonie (`pip install cryptography`):

```python
from cryptography.fernet import Fernet

klucz = Fernet.generate_key()   # przechowuj go jak hasło
f = Fernet(klucz)
token = f.encrypt(b"tajne dane")
print(token)              # za każdym razem inny wynik
print(f.decrypt(token))   # b'tajne dane'
```

Fernet łączy AES z podpisem HMAC, więc przy odszyfrowaniu wykryje też zmienione dane.

Największy problem szyfrowania symetrycznego: jak bezpiecznie przekazać klucz drugiej stronie? Rozwiązuje go szyfrowanie asymetryczne.

### 6.4 Szyfrowanie asymetryczne

Każdy ma parę kluczy: **publiczny**, który możesz dać każdemu, i **prywatny**, który masz tylko Ty.

- Co ktoś zaszyfruje Twoim kluczem publicznym, odczytasz tylko Ty swoim kluczem prywatnym. Klucz publiczny działa jak otwarta kłódka: zatrzasnąć ją może każdy, a otworzyć tylko właściciel klucza.
- Co podpiszesz kluczem prywatnym, każdy sprawdzi Twoim kluczem publicznym. To podpis cyfrowy.

| Algorytm | Do czego | Gdzie go spotkasz |
|---|---|---|
| RSA | szyfrowanie i podpisy; duże klucze (2048–4096 bitów) | starsze certyfikaty i klucze SSH |
| Ed25519 | podpisy; krótkie klucze | klucze SSH, podpisy commitów |
| X25519 | uzgadnianie wspólnego klucza (Diffie–Hellman) | TLS 1.3, SSH, WireGuard, Signal |

Szyfrowanie asymetryczne jest wolne, dlatego w praktyce stosuje się **szyfrowanie hybrydowe**. Obie strony uzgadniają kluczami asymetrycznymi jednorazowy klucz symetryczny, a same dane szyfrują już AES-em albo ChaCha20. Tak działają HTTPS, SSH, WireGuard i komunikatory.

Przyszłe komputery kwantowe mogłyby złamać RSA i krzywe eliptyczne, dlatego wprowadza się algorytmy postkwantowe, takie jak ML-KEM. Nowe wersje OpenSSH, przeglądarek i systemów Apple już dziś łączą klasyczne X25519 z ML-KEM.

### 6.5 Hasła: jak przechowuje je serwer

Serwer nie powinien znać Twojego hasła. Przechowuje tylko jego skrót, a przy logowaniu porównuje skróty. Zwykły SHA-256 się do tego nie nadaje, bo karta graficzna liczy miliardy takich skrótów na sekundę. Do haseł używa się funkcji celowo powolnych i z **solą**, czyli losowym dodatkiem do każdego hasła: **Argon2id** (zalecana), bcrypt albo scrypt. Dzięki soli te same hasła mają różne skróty, a gotowe tablice skrótów popularnych haseł nic nie dają.

W Pythonie (`pip install argon2-cffi`):

```python
from argon2 import PasswordHasher
from argon2.exceptions import VerifyMismatchError

ph = PasswordHasher()
hash_hasla = ph.hash("moje-tajne-haslo")
print(hash_hasla)   # $argon2id$v=19$m=65536,t=3,p=4$... (sól i parametry są w środku)

print(ph.verify(hash_hasla, "moje-tajne-haslo"))  # True
try:
    ph.verify(hash_hasla, "zle-haslo")
except VerifyMismatchError:
    print("Złe hasło")
```

Twoje własne konta:

- **menedżer haseł** (np. aplikacja Hasła w macOS i iOS albo Bitwarden): inne, długie i losowe hasło do każdej strony,
- **weryfikacja dwuetapowa (2FA)**: aplikacja z kodami albo klucz sprzętowy, a SMS tylko wtedy, gdy nie ma innej możliwości,
- **klucze dostępu (passkeys)**: logowanie bez hasła, oparte na kryptografii asymetrycznej. Klucz prywatny zostaje na iPhonie, a strona zna tylko klucz publiczny, więc nie ma czego ukraść z serwera ani wyłudzić na fałszywej stronie. Obsługują je m.in. GitHub, Google i Microsoft.
- [Have I Been Pwned](https://haveibeenpwned.com/) pokaże, czy Twój e-mail był w jakimś wycieku.

### 6.6 Podpisy cyfrowe i certyfikaty

**Podpis cyfrowy** powstaje tak: liczysz skrót dokumentu i podpisujesz go kluczem prywatnym. Każdy, kto ma Twój klucz publiczny, sprawdzi, że dokument jest od Ciebie i nikt go nie zmienił.

**Certyfikat** to „dowód osobisty" serwera. Zawiera nazwę domeny, klucz publiczny serwera, daty ważności i podpis urzędu certyfikacji (CA).

**Łańcuch zaufania:**

1. Certyfikat główny (root CA) jest wbudowany w system i przeglądarkę.
2. Urząd główny podpisuje certyfikat pośredni.
3. Certyfikat pośredni podpisuje certyfikat serwera, np. `api.open-meteo.com`.

Przeglądarka sprawdza wszystkie podpisy aż do certyfikatu głównego, któremu ufa. Na tej samej zasadzie Mac sprawdza podpisy programów, a iPhone podpisy aplikacji.

**Let's Encrypt** automatycznie wydaje darmowe certyfikaty (protokół ACME). Dziś są one ważne 90 dni, od 10 lutego 2027 r. domyślnie 64 dni, a od 2028 r. tylko 45 dni. Dlatego odnawianie musi działać automatycznie. Caddy i Tailscale robią to same.

Każdy publiczny certyfikat trafia do jawnych rejestrów Certificate Transparency. Na [crt.sh](https://crt.sh/) wpiszesz dowolną domenę i zobaczysz wszystkie wydane dla niej certyfikaty.

Certyfikat strony sprawdzisz z terminala:

```bash
openssl s_client -connect api.open-meteo.com:443 -servername api.open-meteo.com </dev/null 2>/dev/null \
  | openssl x509 -noout -subject -issuer -dates
```

Zobaczysz, dla kogo jest certyfikat (`subject`), kto go wydał (`issuer`) i do kiedy jest ważny. Jeśli w sieci szkolnej albo firmowej jako wydawca pojawi się nazwa tej szkoły albo firmy zamiast znanego urzędu (np. Let's Encrypt, DigiCert albo Google Trust Services), to ruch przechodzi przez filtr, który podmienia certyfikaty. Komputery w tej sieci ufają mu tylko dlatego, że administrator zainstalował na nich jego certyfikat główny. Na Twoim Macu taka podmiana skończyłaby się ostrzeżeniem w przeglądarce.

### 6.7 Jak działa HTTPS (TLS 1.3)

```mermaid
sequenceDiagram
    participant K as Klient (przeglądarka albo zegar)
    participant S as Serwer (np. api.open-meteo.com)
    K->>S: ClientHello: algorytmy, jednorazowy klucz publiczny, nazwa serwera (SNI)
    S->>K: ServerHello: wybrane algorytmy, jednorazowy klucz publiczny
    Note over K,S: Obie strony wyliczają wspólny tajny klucz. Dalej wszystko jest zaszyfrowane.
    S->>K: certyfikat, podpis i Finished
    K->>K: sprawdzenie certyfikatu (łańcuch, nazwa, daty)
    K->>S: Finished
    K->>S: zapytanie HTTP
    S->>K: odpowiedź HTTP
```

- Klucze jednorazowe dają **poufność przyszłą** (forward secrecy): nawet jeśli ktoś kiedyś ukradnie klucz prywatny serwera, nie odszyfruje nagranego wcześniej ruchu.
- **Co widzi ktoś w tej samej sieci** (np. administrator albo operator): adres IP serwera, nazwę domeny (z pola SNI i z zapytań DNS, chyba że są szyfrowane), a także kiedy i ile danych płynie.
- **Czego nie widzi:** dalszej części adresu (np. `/v1/forecast?...`), treści stron, haseł ani ciasteczek.

Twój zegar też przeprowadza takie uzgadnianie (`WiFiSSLClient`), zanim wyśle zapytanie `GET`.

### 6.8 Klucze SSH od środka

- `~/.ssh/id_ed25519` to klucz prywatny: nigdy go nie kopiuj ani nie wysyłaj i zabezpiecz go hasłem. `~/.ssh/id_ed25519.pub` to klucz publiczny: ten dajesz serwerom i GitHubowi.
- Przy pierwszym połączeniu SSH pokazuje odcisk klucza serwera (`ED25519 key fingerprint is SHA256:…`). Porównaj go z odciskiem odczytanym na samym serwerze, np. przy podłączonym monitorze, poleceniem z ramki poniżej.
- Zaakceptowany odcisk trafia do pliku `~/.ssh/known_hosts`. Komunikat `REMOTE HOST IDENTIFICATION HAS CHANGED!` znaczy, że serwer został przeinstalowany albo ktoś się pod niego podszywa. Nie usuwaj wpisu w ciemno, najpierw sprawdź, co się stało.
- Używaj jednego klucza na urządzenie (Mac, laptop) i opisz go komentarzem. Gdy zgubisz urządzenie, usuń jego klucz z serwera i z GitHuba.

```bash
ssh-keygen -lf /etc/ssh/ssh_host_ed25519_key.pub   # na serwerze: odcisk jego klucza
ssh-add --apple-use-keychain ~/.ssh/id_ed25519     # na Macu: klucz do agenta, hasło do pęku kluczy
ssh -T git@github.com                              # czy GitHub rozpoznaje Twój klucz
```

### 6.9 Szyfrowanie dysków

| Gdzie | Narzędzie | Uwagi |
|---|---|---|
| Mac | FileVault | dysk Maca z Apple Silicon jest zawsze zaszyfrowany sprzętowo, a FileVault dodatkowo wymaga Twojego hasła do odblokowania; zapisz klucz odzyskiwania w bezpiecznym miejscu |
| iPhone | wbudowane | szyfrowanie działa, gdy masz ustawiony kod blokady |
| Windows | BitLocker (wersja Pro) albo szyfrowanie urządzenia (wersja Home) | sprawdź, gdzie jest klucz odzyskiwania (często na koncie Microsoft) |
| Linux | LUKS | w OMV przez wtyczkę openmediavault-luksencryption |
| wszędzie | VeraCrypt | zaszyfrowane kontenery (pliki) i dyski przenośne na Macu, w Windowsie i w Linuksie |
| pendrive do Maca | Finder | kliknij pendrive prawym przyciskiem i wybierz „Zaszyfruj" (pendrive musi być sformatowany jako APFS) |

- Szyfrowanie dysku chroni dane na wyłączonym albo zablokowanym urządzeniu, np. po kradzieży. Nie chroni przed wirusem ani przed kimś, kto ma dostęp do włączonego i odblokowanego komputera.
- Kopie zapasowe szyfruj osobno: Time Machine ma opcję szyfrowania, a restic i Borg szyfrują zawsze.
- Na serwerze szyfrowanie dysków z danymi ma wadę: po każdym restarcie, np. po zaniku prądu, trzeba je ręcznie odblokować, a do tego czasu usługi nie ruszą. Dlatego w domu często szyfruje się tylko kopie zapasowe i najbardziej prywatne foldery.

### 6.10 Szyfrowanie end-to-end i PGP

- **End-to-end (E2EE):** wiadomość szyfruje Twoje urządzenie, a odszyfrowuje dopiero urządzenie odbiorcy. Serwer ją przekazuje, ale nie umie jej odczytać. Tak działają Signal, WhatsApp i iMessage. Zaawansowana ochrona danych w iCloud szyfruje w ten sposób także kopie zapasowe w iCloud.
- **PGP (GnuPG)** służy do szyfrowania i podpisywania e-maili i plików oraz do sprawdzania podpisów pobranych programów. Klucz PGP już masz, więc przy najbliższym pobieraniu obrazu systemu sprawdź jego podpis poleceniem `gpg --verify`.

### 6.11 Podpisywanie commitów

Najprościej podpisywać commity tym samym kluczem SSH, którym łączysz się z GitHubem:

```bash
git config --global gpg.format ssh
git config --global user.signingkey ~/.ssh/id_ed25519.pub
git config --global commit.gpgsign true
```

Potem dodaj ten sam klucz publiczny na GitHubie: **Settings → SSH and GPG keys → New SSH key**, typ klucza **Signing Key**. Przy Twoich commitach pojawi się znaczek **Verified**. Klucz PGP też się do tego nadaje, ale SSH jest prostszy w konfiguracji.

### 6.12 Ćwiczenia

1. **Szyfr Cezara** (typowe zadanie z INF.04 i z matury):

```python
def szyfr_cezara(tekst: str, klucz: int) -> str:
    wynik = []
    for znak in tekst:
        if "a" <= znak <= "z":
            wynik.append(chr((ord(znak) - ord("a") + klucz) % 26 + ord("a")))
        elif "A" <= znak <= "Z":
            wynik.append(chr((ord(znak) - ord("A") + klucz) % 26 + ord("A")))
        else:
            wynik.append(znak)  # spacje, cyfry i polskie znaki bez zmian
    return "".join(wynik)


zaszyfrowany = szyfr_cezara("Ala ma kota", 3)
print(zaszyfrowany)                    # Dod pd nrwd
print(szyfr_cezara(zaszyfrowany, -3))  # Ala ma kota

# Łamanie: klucz ma tylko 26 możliwości, więc sprawdzamy wszystkie
for klucz in range(26):
    print(klucz, szyfr_cezara("Dod pd nrwd", -klucz))
```

Z 26 wierszy tylko jeden ma sens: `3 Ala ma kota`. Przy dłuższych tekstach pomaga analiza częstości liter: w polskich tekstach najczęstsze są a, i, o i e. Potem spróbuj szyfru Vigenère'a.

2. **Efekt lawinowy.** Policz, ile bitów skrótu zmienia jedna kropka:

```python
import hashlib


def bity(tekst: str) -> str:
    skrot = hashlib.sha256(tekst.encode()).digest()
    return "".join(f"{bajt:08b}" for bajt in skrot)


a = bity("Ala ma kota")
b = bity("Ala ma kota.")
rozne = sum(x != y for x, y in zip(a, b))
print(f"Różnych bitów: {rozne} z {len(a)}")   # Różnych bitów: 139 z 256
```

3. **Szyfrowanie plików.** Napisz program `szyfruj.py`, który szyfruje i odszyfrowuje plik Fernetem. Nazwę pliku i tryb podajesz w terminalu (`argparse`), a klucz trzymasz w pliku poza repozytorium.
4. **Logowanie z Argon2.** Zrób małą aplikację z bazą SQLite (tabela `uzytkownicy` z loginem i skrótem hasła), z rejestracją i logowaniem. Połączysz w niej rozdział 6.5 z bazami danych z PLAN_NAUKI.
5. **Czy hasło wyciekło, bez wysyłania hasła.** API Pwned Passwords (`https://api.pwnedpasswords.com/range/` i pierwsze 5 znaków skrótu SHA-1 hasła) zwraca listę końcówek skrótów z wycieków. Napisz skrypt, który sprawdza na tej liście resztę skrótu u Ciebie. W ten sposób serwer nie poznaje ani hasła, ani jego pełnego skrótu.
6. **Certyfikaty.** Sprawdź poleceniem `openssl s_client` certyfikaty trzech stron i znajdź je na crt.sh.
7. **TLS w Wiresharku.** Przechwyć ruch podczas `curl https://example.com` z filtrem `tls.handshake`. Znajdź ClientHello i nazwę serwera (pole `server_name`). Dalej zobaczysz już tylko „Application Data". Strona [The Illustrated TLS 1.3 Connection](https://tls13.xargs.org/) objaśnia bajt po bajcie, co jest w każdej wiadomości.
8. **Wyzwania.** [Cryptopals](https://cryptopals.com/) (zestaw 1, w Pythonie), kategoria Cryptography w [picoCTF](https://picoctf.org/) i [CyberChef](https://gchq.github.io/CyberChef/) do zabawy z Base64, XOR i AES w przeglądarce.

**Umiesz, jeśli:**

- [ ] odróżniasz kodowanie, skrót i szyfrowanie,
- [ ] wyjaśnisz szyfrowanie symetryczne, asymetryczne i hybrydowe,
- [ ] wiesz, jak bezpiecznie przechowywać hasła w swojej aplikacji,
- [ ] opiszesz, co się dzieje, gdy łączysz się z adresem `https://…`,
- [ ] sprawdzasz odcisk klucza SSH i podpisujesz commity,
- [ ] masz zaszyfrowany dysk w Macu i zaszyfrowane kopie zapasowe.

**Złote zasady:**

- nie wymyślaj własnych algorytmów ani protokołów; używaj sprawdzonych bibliotek (`cryptography`, `argon2-cffi`, libsodium),
- liczby losowe do haseł i tokenów bierz z modułu `secrets`, a nie `random`, np. `secrets.token_urlsafe(32)`,
- klucze i hasła trzymaj poza repozytorium,
- aktualizuj biblioteki, bo błędy częściej siedzą w implementacji niż w samym algorytmie.

**Źródła:** [Practical Cryptography for Developers](https://cryptobook.nakov.com/) (darmowa książka), [dokumentacja `cryptography`](https://cryptography.io/), [argon2-cffi](https://argon2-cffi.readthedocs.io/), [Let's Encrypt: jak to działa](https://letsencrypt.org/how-it-works/), [The Illustrated TLS 1.3 Connection](https://tls13.xargs.org/), [Cryptopals](https://cryptopals.com/), [CyberChef](https://gchq.github.io/CyberChef/).

---

## 7. Bezpieczeństwo w praktyce

### 7.1 Lista kontrolna

**Mac i iPhone**

- [ ] automatyczne aktualizacje systemu i aplikacji
- [ ] FileVault włączony, a klucz odzyskiwania w bezpiecznym miejscu
- [ ] zapora włączona (Ustawienia systemowe → Sieć → Zapora)
- [ ] menedżer haseł oraz 2FA albo klucze dostępu na koncie Apple, na GitHubie i w poczcie
- [ ] zaszyfrowane kopie Time Machine
- [ ] programy tylko z App Store, Homebrew albo ze stron producentów

**Serwer OMV**

- [ ] zmienione domyślne hasło do panelu (użytkownik `admin`, hasło `openmediavault`)
- [ ] regularne aktualizacje (System → Update Management)
- [ ] SSH tylko z kluczem, bez logowania roota
- [ ] żadnych przekierowanych portów na routerze; dostęp z zewnątrz tylko przez Tailscale
- [ ] porty kontenerów, które mają być lokalne, opublikowane jako `127.0.0.1:…`
- [ ] SMART i powiadomienia e-mail włączone
- [ ] kopie według zasady 3-2-1, sprawdzone odtwarzaniem

**Sieć domowa** (jeśli masz dostęp do routera; najlepiej razem z rodzicami)

- [ ] zmienione hasło do panelu routera
- [ ] WPA2 albo WPA3, wyłączone WPS
- [ ] wyłączone UPnP, które pozwala programom samodzielnie otwierać porty (może to przeszkadzać w grach online na konsoli, więc ustal to z domownikami)
- [ ] osobna sieć dla gości i urządzeń IoT
- [ ] aktualne oprogramowanie routera

**GitHub i kod**

- [ ] 2FA na GitHubie
- [ ] żadnych sekretów w repozytoriach (`.gitignore`, plik `secrets.h` jak w zegarze)
- [ ] podpisane commity
- [ ] włączone alerty Dependabota o podatnych bibliotekach
- [ ] w kodzie: zapytania z parametrami (przeciw SQL injection), escapowanie danych na stronach (przeciw XSS), hasła tylko jako skróty Argon2

### 7.2 Najczęstsze ataki i obrona

| Atak | Na czym polega | Obrona |
|---|---|---|
| phishing | fałszywa strona albo wiadomość wyłudza hasło | sprawdzaj adres strony; menedżer haseł nie wpisze hasła na fałszywej stronie; klucze dostępu |
| użycie hasła z wycieku | hasło wykradzione z jednej strony próbuje się na innych | inne hasło na każdej stronie, 2FA, Have I Been Pwned |
| ransomware | program szyfruje pliki i żąda okupu | kopie z wersjami, w tym jedna odłączona od sieci; aktualizacje |
| zgadywanie haseł SSH | boty próbują tysięcy haseł na porcie 22 | brak otwartych portów, logowanie tylko kluczem |
| SQL injection | dane od użytkownika stają się częścią zapytania SQL | zapytania z parametrami (prepared statements) |
| XSS | ktoś wstrzykuje JavaScript do Twojej strony | escapowanie danych (`htmlspecialchars`), szablony |
| man-in-the-middle | podsłuch albo podmiana danych w sieci, np. w publicznym Wi-Fi | HTTPS, sprawdzanie certyfikatów i odcisków SSH, VPN |
| podrobione biblioteki | pakiet o nazwie podobnej do popularnego, np. z literówką | przed `pip install` sprawdź nazwę i popularność pakietu |
| socjotechnika | „Cześć, tu admin, podaj kod z SMS-a" | nikt uczciwy nie prosi o hasło ani o kod 2FA |

### 7.3 Prawo: gdzie wolno ćwiczyć

Włamywanie się do cudzych systemów jest przestępstwem, nawet „dla sprawdzenia" i nawet wtedy, gdy nic nie zepsujesz. Dotyczy to też sieci szkolnej. Kodeks karny karze m.in. za:

- uzyskanie dostępu do systemu albo informacji bez uprawnienia, np. przez obejście zabezpieczeń, oraz za podsłuch (art. 267),
- niszczenie, usuwanie albo zmienianie cudzych danych (art. 268a),
- zakłócanie pracy systemów i sieci (art. 269a),
- wytwarzanie i udostępnianie programów przystosowanych do takich przestępstw (art. 269b).

Ćwicz legalnie:

- na własnym sprzęcie i we własnych maszynach wirtualnych,
- na celowo dziurawych aplikacjach uruchomionych u siebie: [OWASP Juice Shop](https://owasp.org/www-project-juice-shop/) i [DVWA](https://github.com/digininja/DVWA) (obie działają w Dockerze),
- na platformach, które do tego zapraszają: [OverTheWire](https://overthewire.org/wargames/), [picoCTF](https://picoctf.org/), [TryHackMe](https://tryhackme.com/) i [Hack The Box](https://www.hackthebox.com/).

Jeśli przypadkiem znajdziesz lukę w cudzym systemie, nie sprawdzaj jej dalej. Zgłoś ją właścicielowi albo do CERT Polska.

### 7.4 Gdzie śledzić bezpieczeństwo po polsku

- [CERT Polska](https://cert.pl/): ostrzeżenia i analizy. Incydenty zgłosisz na [incydent.cert.pl](https://incydent.cert.pl/), a podejrzane SMS-y przekażesz na numer 8080.
- [Niebezpiecznik](https://niebezpiecznik.pl/): wycieki, ataki i porady dla zwykłych użytkowników.
- [Sekurak](https://sekurak.pl/): bardziej techniczne artykuły i szkolenia.
- [Zaufana Trzecia Strona](https://zaufanatrzeciastrona.pl/): przegląd najważniejszych wydarzeń, m.in. w cotygodniowej Weekendowej Lekturze.

---

## 8. Projekty do domowego laboratorium

| # | Projekt | Czego się nauczysz | Trudność | Rozdział |
|---|---|---|---|---|
| 1 | dokumentacja laboratorium: sprzęt, adresy, usługi i schemat sieci w prywatnym repozytorium | dokumentowanie, Mermaid | ★ | [2.4](#24-sprawdź-swój-sprzęt), [4.10](#410-ćwiczenia) |
| 2 | SSH tylko z kluczem i alias `omv` | SSH, użytkownicy w OMV | ★ | [5.2](#52-ssh-jak-należy) |
| 3 | Time Machine na serwer | SMB, uprawnienia, kopie | ★ | [3.6](#36-kopie-zapasowe-zasada-3-2-1) |
| 4 | Tailscale na Macu, iPhonie i serwerze | VPN, NAT | ★ | [5.5](#55-vpn-dostęp-do-domu-spoza-domu) |
| 5 | SMART z powiadomieniami e-mail | zdrowie dysków | ★ | [3.5](#35-smart-zdrowie-dysku) |
| 6 | Uptime Kuma i powiadomienia ntfy na iPhone'a | kontenery, monitoring | ★★ | [5.7](#57-monitoring-i-logi) |
| 7 | kopie resticiem: skrypt, harmonogram i test odtwarzania | restic, harmonogram zadań, Bash | ★★ | [3.6](#36-kopie-zapasowe-zasada-3-2-1) |
| 8 | Pi-hole albo AdGuard Home dla całej sieci | DNS, DHCP | ★★ | [4.5](#45-twoja-sieć-domowa) |
| 9 | HTTPS dla aplikacji: najpierw Tailscale Serve, potem Caddy z domeną | TLS, certyfikaty, odwrotne proxy | ★★ | [5.6](#56-odwrotne-proxy-domeny-i-https-w-domu) |
| 10 | broker MQTT i Arduino albo ESP32 wysyłające pomiary | MQTT, IoT | ★★ | [4.6](#46-porty-które-warto-znać) |
| 11 | RAID 1 w maszynie wirtualnej: awaria i odbudowa | mdadm, macierze | ★★ | [3.4](#34-raid) |
| 12 | DNS, NTP i TLS w Wiresharku | protokoły | ★★ | [4.10](#410-ćwiczenia), [6.12](#612-ćwiczenia) |
| 13 | logowanie w Pythonie z SQLite i Argon2 | hasła, bazy danych | ★★ | [6.5](#65-hasła-jak-przechowuje-je-serwer) |
| 14 | własny serwer Git (Forgejo) z kopią zapasową | usługi, kopie | ★★ | [5.3](#53-usługi-warte-poznania) |
| 15 | sieć z VLAN-ami i ACL w Packet Tracerze | przełączniki, routing | ★★★ | [4.7](#47-przełączniki-vlan-y-i-routing) |
| 16 | domena Windows Server (na komputerze x86) | AD, GPO, DNS, DHCP | ★★★ | [5.8](#58-windows-server-i-active-directory-w-skrócie) |
| 17 | Cryptopals, zestaw 1 | kryptografia, bity, XOR | ★★★ | [6.12](#612-ćwiczenia) |

Projekty 1–5 zrób w pierwszym miesiącu, po jednym w tygodniu. Każdy zajmie jeden albo dwa wieczory i od razu lepiej zabezpieczy Twoje dane. Skrypt z projektu 7 i skrypt z rozdziału 5.7 możesz zgłosić do programu BASHED.

---

## 9. Słowniczek polsko-angielski

| Po polsku | Po angielsku |
|---|---|
| adres rozgłoszeniowy | broadcast address |
| brama domyślna | default gateway |
| dzierżawa (DHCP) | lease |
| funkcja skrótu | hash function |
| jądro systemu | kernel |
| klucz dostępu | passkey |
| klucz prywatny, klucz publiczny | private key, public key |
| kontener | container |
| kopia zapasowa | backup |
| księgowanie | journaling |
| łańcuch zaufania | chain of trust |
| maska podsieci | subnet mask |
| maszyna wirtualna | virtual machine (VM) |
| migawka | snapshot |
| montowanie, punkt montowania | mounting, mount point |
| odcisk klucza | fingerprint |
| odwrotne proxy | reverse proxy |
| oprogramowanie układowe | firmware |
| parzystość | parity |
| podpis cyfrowy | digital signature |
| poufność przyszła | forward secrecy |
| przekierowanie portów | port forwarding |
| przełącznik | switch |
| rozruch | boot |
| sól | salt |
| system plików | file system |
| szyfrowanie end-to-end | end-to-end encryption (E2EE) |
| tablica routingu | routing table |
| udział sieciowy | network share |
| urząd certyfikacji | certificate authority (CA) |
| usługa działająca w tle | service, daemon |
| uwierzytelnianie dwuskładnikowe | two-factor authentication (2FA) |
| uzgadnianie połączenia | handshake |
| wolumen | volume |
| wywołanie systemowe | system call |
| zapora sieciowa | firewall |
| zasady grupy | Group Policy (GPO) |

---

## 10. Źródła

### Po polsku

- e-materiały INF.02 na [Zintegrowanej Platformie Edukacyjnej](https://zpe.gov.pl/a/Da2H5MMUM)
- Pasja informatyki (YouTube): sprzęt, sieci, systemy
- [CERT Polska](https://cert.pl/), [Niebezpiecznik](https://niebezpiecznik.pl/), [Sekurak](https://sekurak.pl/), [Zaufana Trzecia Strona](https://zaufanatrzeciastrona.pl/)

### Komputer i systemy operacyjne

- [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/) (darmowa książka)
- [Nand2Tetris](https://www.nand2tetris.org/)
- [Ben Eater](https://eater.net/)

### Dyski i kopie zapasowe

- [dokumentacja OpenMediaVault](https://docs.openmediavault.org/)
- [wiki omv-extras](https://wiki.omv-extras.org/)
- [restic](https://restic.readthedocs.io/)
- [BorgBackup](https://www.borgbackup.org/)
- [Backblaze Drive Stats](https://www.backblaze.com/cloud-storage/resources/hard-drive-test-data)

### Sieci

- [Cisco Networking Academy i Packet Tracer](https://www.netacad.com/)
- [Practical Networking](https://www.practicalnetworking.net/)
- [messwithdns.net](https://messwithdns.net/)
- [Wireshark](https://www.wireshark.org/)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [test-ipv6.com](https://test-ipv6.com/)

### Serwery i usługi

- [Docker: Get started](https://docs.docker.com/get-started/)
- [Tailscale Serve](https://tailscale.com/kb/1312/serve) i [HTTPS w Tailscale](https://tailscale.com/kb/1153/enabling-https)
- [dokumentacja Caddy](https://caddyserver.com/docs/)
- [Nginx Proxy Manager](https://nginxproxymanager.com/)
- [mkcert](https://github.com/FiloSottile/mkcert)
- [Linux Upskill Challenge](https://linuxupskillchallenge.org/)
- [dokumentacja Ubuntu Server](https://documentation.ubuntu.com/server/)
- [ArchWiki](https://wiki.archlinux.org/)

### Kryptografia

- [Practical Cryptography for Developers](https://cryptobook.nakov.com/)
- [dokumentacja `cryptography`](https://cryptography.io/) i [argon2-cffi](https://argon2-cffi.readthedocs.io/)
- [Let's Encrypt: jak to działa](https://letsencrypt.org/how-it-works/) i [zapowiedź krótszych certyfikatów](https://letsencrypt.org/2025/12/02/from-90-to-45)
- [crt.sh](https://crt.sh/)
- [The Illustrated TLS 1.3 Connection](https://tls13.xargs.org/)
- [Cryptopals](https://cryptopals.com/) i [CyberChef](https://gchq.github.io/CyberChef/)
- [Have I Been Pwned](https://haveibeenpwned.com/)

### Bezpieczeństwo i legalne ćwiczenia

- [OWASP Top 10](https://owasp.org/www-project-top-ten/)
- [OWASP Juice Shop](https://owasp.org/www-project-juice-shop/) i [DVWA](https://github.com/digininja/DVWA)
- [OverTheWire](https://overthewire.org/wargames/), [picoCTF](https://picoctf.org/), [TryHackMe](https://tryhackme.com/), [Hack The Box](https://www.hackthebox.com/)
