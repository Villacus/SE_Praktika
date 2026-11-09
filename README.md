# SE_Praktika

compile:
```bash
    gcc -DDEBUG -Wall -pthread main.c threads.c -o main
```
## TODO

- Fix `ProcessQueue` insertion: new nodes currently link from `tail` while `head` stays unchanged, so nodes after the first are not reachable from `head`.
- Ensure every thread releases `clock_mutex` before returning, especially `dispatcher`, before destroying synchronization primitives.
- Handle partial `pthread_create` failure without joining uninitialized thread IDs.
- Validate command-line values and use a portable format/conversion for `uint64_t duration`.
- Remove the stale Live Share link before publishing the repository.

## Dokumentazioa

### Lehenengo zatia


#### Datu egiturak
Lehenik, sortu structak sortu egin ditugu behar den datu egitura bakoitzarako eta definitu ditugu structures.h-en. Egitura hautaketa nabarmenea izango zen prozesuen ilararen egitura. Lehenik definitu dugu prozesuen ilararen prozesuak nodoak bezala, non gordetzen zen Data struct-a, hau da haien PID-ea eta iraupena, eta hurrengo nodoaren helbidea. Eta egitura osoa Process Queue struct-aren bidez definitzen da, non gordetzen dira lehen prozesuaren eta momentuko azken prozesuaren helbideak.

#### Parametroak
Jaso behar diren paramentroak aurretik definitutak ditugu eta balio bat jarrita, horrela ez baldin badira esleitzen exekuzioan, aldagaiak badauzkate balioak. Konprobatzeko ze parametro esleitu diren, joaten da begiratzen parametro zerrenda binaka, ikusiz lehenik zer definitzen ari den(-cpu, -hwthreads, -timer-freq...) eta gero hartuz hurrengo argumentua zenbaki bezala(ez baldin bada zenbakia 0 itzultzen du eta 0 eta negatiboak deskartatzen dira eta gelditzen dute hasieraketa) definitzen da aldagai globaletan eta pasatzen dira exekutatu behar diren funtzioetara.

#### Sistemako hariak

##### Aldagaiak
Mutex-ak eta kondizioak aurredefinituak eta hasieratu eta definitu threadInfo struct-a,non gordeko dira hari bakoitzaren informazioa

##### Erlojua
threadClock() funtzioan egongo da erlojua, jasoko ditu parametro bezala bere frekuentzia, beraz aldatu beharko da segunduetara. Unitate aldaketa egitean, sleep ez du onartzen zenbaki ez osoak(ez int), beraz timespeck erabiltzen degu jartzeko denbora nanosegundutan eta horrela nanosleep erabili ahal izateko. mutex aktibatzen da whilean sartzeko eta gero desbloketatzen da. Ondoren nanosleep exekutatzen da hautatu den periodoarekin, blokeatzen da mutex-a eta hasten da itxoiten timer-a buelta bat ematea. Behin timeraren emaitza jasotan erlojua bidaltzen dio bueltan seinalea jarraitzeko hurrengo buelta ea hurrengoa timerra tick egin behar duen. Gehitzen du ziko kontagailura bat eta ziklo maximoa pasa denean, bukatzen du exekuzio osoa while-atik ateratzen.

##### Timerra





