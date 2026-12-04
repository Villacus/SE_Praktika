# SE_Praktika

compile:
```bash
    gcc -DDEBUG -Wall -pthread main.c threads.c -o main
```
## TODO

- Fix `ProcessQueue` insertion: new nodes currently link from `tail` while `head` stays unchanged, so nodes after the first are not reachable from `head`.
- Ensure every thread releases `clock_mutex` before returning, especially `dispatcher`, before destroying synchronization primitives.
- Handle partial `pthread_create` failure without joining uninitialized thread IDs.
- Remove the stale Live Share link before publishing the repository.

## Dokumentazioa

### Bigarren zatia

Scheduler-ak ready ilarako prozesurik zaharrena aukeratzen du, eta Dispatcher-ak hautatutako prozesua hardware-thread libre batean esleitzen du. FCFS politikak iritsi den ordena mantentzen du; Round Robin-ek prozesuak txandakatzea ahalbidetzen du, prozesu bakar batek CPUa monopoliza ez dezan.

Round Robin-en quantum-a hardware-thread bakoitzean gordetzen da. Erloju-ziklo bakoitzean decrementatzen da, baina iraungitzea timer tick bakoitzean bakarrik egiaztatzen da; beraz, prozesuak quantum-a gainditu dezake hurrengo tick-era arte, eta granularitatea `timer-freq`-ekoa da. `-policy fcfs|rr` aukerarekin politika hautatzen da, eta `-quantum N`-ek quantum-a ezartzen du (`1..255`, lehenetsia `4`).

Blokeo ordena beti mantentzen da: `machine_mutex -> queue_mutex`, eta `queue_mutex -> dispatch_mutex`. Ordena koherente horrek ez du interblokeorik sortzen.

### Lehenengo zatia


#### Datu egiturak
Lehenik, sortu structak sortu egin ditugu behar den datu egitura bakoitzarako eta definitu ditugu structures.h-en. Egitura hautaketa nabarmenea izango zen prozesuen ilararen egitura. Lehenik definitu dugu prozesuen ilararen prozesuak nodoak bezala, non gordetzen zen Data struct-a, hau da haien PID-ea eta iraupena, eta hurrengo nodoaren helbidea. Eta egitura osoa Process Queue struct-aren bidez definitzen da, non gordetzen dira lehen prozesuaren eta momentuko azken prozesuaren helbideak.

#### Parametroak
Jaso behar diren paramentroak aurretik definitutak ditugu eta balio bat jarrita, horrela ez baldin badira esleitzen exekuzioan, aldagaiak badauzkate balioak. Konprobatzeko ze parametro esleitu diren, joaten da begiratzen parametro zerrenda binaka, ikusiz lehenik zer definitzen ari den(-cpu, -hwthreads, -timer-freq...) eta gero hartuz hurrengo argumentua zenbaki bezala(ez baldin bada zenbakia 0 itzultzen du eta 0 eta negatiboak deskartatzen dira eta gelditzen dute hasieraketa) definitzen da aldagai globaletan eta pasatzen dira exekutatu behar diren funtzioetara.

#### Sistemako hariak

##### Aldagaiak
Mutex-ak eta kondizioak aurredefinituak eta hasieratu eta definitu threadInfo struct-a,non gordeko dira hari bakoitzaren informazioa

##### Erlojua
threadClock() funtzioan egongo da erlojua, jasoko du parametro bezala bere frekuentzia, beraz aldatu beharko da segunduetara. Unitate aldaketa egitean, sleep ez du onartzen zenbaki ez osoak(ez int), beraz timespeck erabiltzen degu jartzeko denbora nanosegundutan eta horrela nanosleep erabili ahal izateko. mutex aktibatzen da whilean sartzeko eta gero desbloketatzen da. Ondoren nanosleep exekutatzen da hautatu den periodoarekin, blokeatzen da mutex-a eta hasten da itxoiten timer-a buelta bat ematea. Behin timeraren emaitza jasotan erlojua bidaltzen dio bueltan seinalea jarraitzeko hurrengo buelta ea hurrengoa timerra tick egin behar duen. Gehitzen du ziko kontagailura bat eta ziklo maximoa pasa denean, bukatzen du exekuzio osoa while-atik ateratzen.

##### Timerra
timer() funtzioa egongo da timerra, jasoko du parametro bezala erlojuarekiko izango duen maiztasuna, zenbat erloju ziklo izango ditu tick bat egin arte. Lehenik mutex-a blokeatzen da eta gehitzen da kontagailua, gehitzen da tmp kontagailua eta konparatzen da jasotako maiztasunarekin, berdina bada, zerora bueltatzen da eta broadcast egingo du tick bat gertatu dela abisatzeko beste hariei. Jarraitzen du, berdina atera bada edo ez,bidaliko dio seinalea erlojuari, eta itxoingo du erlojua bidaliko duen seinalea berriro hasteko begizta, eta horrela jarraituko du begizta erlojua ziklo maximoetara iritsi arte.

##### Prozesu sortzailea
processGenerator() funtzioa arduratuko da prozesu sorketaz, jasoko du argumentu bezala prozesu ilara osoa, hasieran hutsik, mutex bloketatuko du sartzeko begizta eta itxoin egingo du tick-aren seinalea jasotzea (ziklo maximora iristean, puntu honetan ateratzen da begiztatik, sortu gabe prozesuak). Orduan, jasotzean tick-aren seinalea, hasiko da prozeusa sortzen, jartzen id-a ordenean, hau da lehenengo prozesua id 1 izango du, hurrengoa 2 eta horrela; eta bizitza ausazkoa jarriko da, gehienez 100 izanda. Orduan ilarako nodo berri bat sortzen da eta sortutako PCB-a jarriko da nodoaren datu bezela, nodo berria jarriko da prozesu ilararen bukaeran eta konprobatuko da ea ilara buru bat badaukan, ez baldun badauka, nodoa ere ilararen hasieran jarriko da, zeren hori lehenengo prozesua izango da. Mutex-a blokeatzen.

##### Scheduler eta Dispatcher
scheduler() izango da lehenengo schedulerraren bertsio hau kontrolatzen duen funtzioa. Oraingoz jasoko duen argumentua ez dugu erabiliko, schedulerra kasu honetan bakarrik aktibatu behar da tick bat gertatzean eta gero blokeatu. Beraz kasu honetan bakarrik itxoin beharko dute tick seinalea iristea, idatzi zerbait eta ondoren desbloketatu erloju mutex-a jasotzeko bere seinalea, eta gero bloketau tick-a iritsi arte.

##### Harien hasieraketa
threadlist[] zerrendan jasotzen dira sortuko diren funtzioen hari guztiak eta banan banan hasieratzen dira p_thread funtzioa erabiliz, bakoitzean begiratuz hasieraketa erroreren bat izaten badu gelditzea programa osoaren exekuzioa.

##### Harien bukaera
Hari bakoitzari p_thread(NULL) egiten zaio jasotzeko eta ez uzteko exekuzio bukaezinan, jarraituz mutex eta kontagailuen bukaeraketekin.

#### Exekuzioa






