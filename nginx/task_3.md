### Zadanie

- **Navrhnete alogritmus resici vyhodnocovani platnosti tzv. DNS wildcard
  zaznamu (https://en.wikipedia.org/wiki/Wildcard_DNS_record) s nejhure konstantni casovou
  slozitosti vzhledem k poctu ulozenych zaznamu. Predpokladejme, ze zaznamy mame k dispozici
  rozparsovane v libovolne standardni datove strukture (array, set, hashmap, tree, heap, ...) dle
  naseho uvazeni a cas nutny k rozparsovani zaznamu zanedbame.**

### Riešenie

- Idea algoritmu je jednoducha, myslim, ze sa najlepsie vysvetli na priklade.
- Majme zadane zaznamy **\*.bbb.cc.d** a **aaaa.bbb.cc.\*'** a prichadzajuci zaznam je **q.w.e.r.t.y.bbb.cc.d**
- Wildcard zaznamy budeme delit podla pozicie hviezdicky (prefix na zaciatku, suffix na konci) a pre
  kazdy druh budeme mat hash table.

- Do hash table vlozime „telo“ bez \*, teda **\*.bbb.cc.d** → **bbb.cc.d** a **aaaa.bbb.cc.\*'** → **aaaa.bbb.cc** (toto
  sa vlozi do hash tabulky).

- Ked chceme zistit, ci prichadzajuci zaznam odpoveda nejakej wildcard maske, z prichadzajuceho
  zaznamu budeme vytvarat subdomeny a tie hladat v hashtables (aj prefix a suffix), takto:

- **q.w.e.r.t.y.bbb.cc.d** → **q**, **q.w**, **q.w.e**, **q.w.e.r**, ...
- Danu subdomenu potom hladame v hash table pre suffix wildcard zaznamy.
- Pre prefix tvorime subdomeny takto: **d**, **cc.d**, **bbb.cc.d**, ...
- Preco to funguje? Predstavme si, ze prehladavame **suffix** hashtable so subdomenou q.w a zistime, ze
  uz to v hash table je. To znamena, ze musime mat wildcard zaznam q.w.\*. Tento zaznam ale urcite pasuje na nas kvoli
  sposobu akym vyhladavame

- Napad je velmi jednoduchy a intuitivny, tazka cast pre mna bola pochopit, ako je to implementovane
  v **nginx**.

- Logika je v podstate rovnaka, ale pre drobne optimalizacne triky mi to dalo zabrat.
- Nginx ma tiez dve hash table pre wildcard zaznamy, rozdiel je pri vkladani prefix wildcardov – \*
  .example.com otoci a do hash table vlozi com.example.

- Vkladanie ale tiez robi inym sposobom, namiesto vlozenia celej subdomeny com.example vlozi com a
  vytvori novu hash tabulku, do ktorej vlozi example.

- Rozdiel pri vkladani sa preukaze aj pri vyhladavani. Ked mame zaznam www.example.com, tiez to
  otocime (ked hladame v prefix hash table) a berieme subdomeny medzi bodkami, teda com, example a www. Ak najdeme v
  hash tabulke com, ziskame pointer na vnorenú hash tabulku a vnej vyhladavame example a tak dalej. Asi neprekvapi, ze
  treba rozlisit rozne situacie pri najdeni v hash tabulke. Mozno je to uz koniec, alebo sa este pokracuje. Nginx
  pouziva dva LSB pre rozlisenie tychto situacii, konkretne:
  ```c
  /*
       * the 2 low bits of value have the special meaning:
       *     00 - value is data pointer for both "example.com"
       *          and "*.example.com";
       *     01 - value is data pointer for "*.example.com" only;
       *     10 - value is pointer to wildcard hash allowing
       *          both "example.com" and "*.example.com";
       *     11 - value is pointer to wildcard hash allowing
       *          "*.example.com" only.
       */
  ```