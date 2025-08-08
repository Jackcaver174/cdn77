Forma odevzdani je na tobe, podstatna je nejaka rozprava - proc jsi to resil, tak jak jsi to resil; na cem ses zaseknul
a jak si to vyresil; jak by to slo resit jinak; jak by to reseni skalovalo; jak se to bude chovat z hlediska
{performance, udrzitelnosti kodu, security, …}; kde to reseni je optimalni a kde naopak neni; co by slo zlepsit ale proc
to right now nezlepsujes; jak dlouho ti to realne trvalo (research/implementace/debug/…); ...

Ac nechci rict, ze ten vyslednej kod “neni zas tak podstatnej”, tak nas zaroven velice zajima zpusob premysleni, co te
vsechno u tech reseni napadnulo, co si zavrhnul a co naopak udelal, co bys udelal kdyby to melo jit realne do produkce
atp.

Dotazy jsou welcomed, kdyby cokoliv tak proste pis/volej :)

# Rozprava

## Výber zadania

- po prvotnom prečítaní som vylúčil dve úlohy - **rust** a **c++**. **Rust** preto, pretože som v tomto
  jazyku žiadny kód ešte nenapísal a **c++** úloha na mňa pôsobila strašidelne

- po opätovnom, dôkladnom prečítaní vyhrala **cache** a **DNS**, hlavne pre nginx. S nginx som sa stretol, keď som chcel
  mať svoje strańky verejne dostupné na internete - hostujem ich na Raspi 5 (používam nginx ale každé pridatie novej
  stránky nebola príjemná záležitosť, pretože nginx bola pre mňa čierna skrinka) a cez cloudflare tunnel robím viditeľné

- taktiež som mal pocit, že je nginx populárny a urcčte sa mi jeho bližšia znalost bude hodiť

- druhým favoritom bola úloha **devops**, na nej ma ale odradilo príliš veľa pojmov, o ktorých som maximálne počul, ale
  ani neviem čo robia - **Prometheus**, **Grafana**, **Kafka**

- do riešenia úloh som sa vrhol s tým, že ak narazím na veľké problémy v **cache** a **dns**, skúsim **devops**

## Cache

- toto bola pre mňa určite ťažšia úloha z týchto dvoch
- myslím si, že tu má zmysel rozprávať iba o úlohách, kde som písal nejaký kód, 1. a 3. úloha majú vlastný .md súbor

  ### 2. úloha

    - začal som vytvorením jednoduchého backend serveru a frontendu, ktorý naň posiela requesty, aby som mohol vidieť
      caching na vlastné oči

    - potom som prešiel na pridanie hlavičky. Asi po hodine hrania sa s konfiguráciou som si overil, že zadanie hovorí
      pravdu a ten hash takýmto spôsobom nedostanem. Začalo mi pomaly dochádzať, že tento kľúč musím nejako vytiahnuť zo
      samotného vnútra nginxu a asi sa nevyhnem písaniu nejakého .c kódu.

    - začal som s researchom ako to spraviť. Zistil som, že sa dajú písať custom moduly k
      nginx a dokonca aj dynamické, teda že nemusím prekompilovať celý nginx, ale iba môj nový kód a to pridať k
      bežiacemu
      nginx.

    - mojou záchranou následne bolo objavenie tejto stránky: https://www.evanmiller.org/nginx-modules-guide.html
    - tu som zistil, že potrebujem napísať header filter module

    - potom som strávil veľa času pri pridávaní hashu do hlavičky - vedel som, že hash už je niekde vypočítaný, tak už
      ho
      stačí iba vytiahnúť.

    - po niekoľkých neúspešných pokusoch som si pomyslel, že ľahšie si bude hash spočítať sám. (pri
      spätnom pohľade je toto veľmi nelogická myšlienka)

    - po ešte väčsom počte neúspechov som sa vrátil k nápadu, že použijem
      už vypočítaný hash, o ktorom som však nevedel kde je. To sa mi nakoniec podarilo a hash som našiel. Kód je k tomu
      lepšie čitateľný a rýchlejší.

    - alternatívny prístup, ktorý splňuje zadanie, teda nie openresty a lua, by bol njs - javascript module

    - tento modul pridáva iba 1 hlavičku, problém so škálovaním by nemal byť. Modul iba prevádza bity na hex, to je
      konštantná časová zložitosť

    - zapnutie/vypnutie posielania hlavičky sa robí pomocou direktívy cache_key 1/0; prehladnejšie by bolo cache_key
      on/off;

    - pri tomto malom príklade si myslím, že to je jedno, ak by toto ale mal byť malý pomocný debug module, ktorý by sa
      reálne využil, spravil by som on/off

## DNS

- ### 1. a 2. úloha

  - popis som spojil do ```dns/tasks.md```, tu iba pridám odpovede na otázky v rozprave

  - rýchlosť je optimálna (konštanta), problém je s pamäťou pri škálovaní

  - ideálna dátová štruktúra je radix tree, no momentálne som implementoval jednoduchší **trie**. Po viacerých pokusoch o
    implementáciu radix tree sa mi to zatiaľ nepodarilo dotiahnuť do funkčného stavu. Radšej preženiem a poviem, že by mi
    to trvalo tak týždeň na dokončenie, ten ale tento mesiac nemám. Preto to posielam aj bez implementácie **radix tree**,
    pretože ak je hlavný problém v tomto, môžem ho dokončiť a poslať neskôr. Ak je problém aj v iných veciach, budem
    vedieť, že toto nevyšlo a môžem sa posunúť ďalej. Taktiež prosím o spätnú väzbu, čo je zle a ako by to malo byť
    správne.

## Záver

- odhadujem, že úlohy mi mohli zabrať 60-80 hodín. Nemám to rozdelené na research, implementáciu a debug, príde mi, že
  som robil všetky 3 naraz.