### Zadanie

**Autoritativní DNS server (dále jen server) se na základě client subnetu příchozí query (ECS) rozhoduje, jak odpoví.
Podrobně viz RFC 7871, Section 7.2.1.**

**Uvažujme query typu A s IPv6 ECS. Server má v paměti datovou strukturu, pomocí které musí rozhodnout:**

**1. Jakou IP adresou odpoví (chceme vybrat nejbližší CDN POP).**

**2. Jaký bude scope prefix-length odpovědi (viz specifikace).**

**Datová struktura v paměti serveru obsahuje tzv. routing data. Pro jednoduchost nechť jsou to dvojice (IPv6 subnet,
identifikátor CDN Popu), tj. každému subnetu je přiřazen nejbližší CDN POP.**

**Ukázka routing dat**
**Například prvním řádku máme 2001:49f0:d0b8::/48 174. Pokud tedy přijde query, které má ECS 2001:49f0: d0b8:8a00::/56,
odpovíme IP adresou pro PoP s ID 174, protože specifičtější subnet než ten na první řádku v routing datech není. Scope
prefix-length odpovědi bude 48.**

**1. Navrhni datovou strukturu serveru tak, aby:**

- **a. časová náročnost určení odpovědi byla lepší než lineární vzhledem velikosti routing dat,**

- **b. její prostorová náročnost byla při splnění a. optimální.**

### Riešenie

po chvili premyslania mi napadlo pouzit datovu strukturu pismenkovy strom - **trie**, ale namiesto 26 deti bude mat iba
2

nas trie bude pozostavat z nodes, kde kazdy node ma 0-2 deti. Deti su ulozene v poli a ich index urcuje bit, na ktory sa
do nich prechadza. Najskor som chcel, aby mal 16 deti, nakolko zaznamy su v hexadecimalnom zapise, ale pri pohlade na
routing data a scope, ktory je niekedy nedelitelny 4 mi toto prislo ako lepsi napad

node si bude este pamatat, ci je koncom nejakeho zaznamu a id cdn PoPu daneho zaznamu

pri vkladani zaznamu do nasej struktury si zaznam dame do binarnej podoby a pojdeme bit po bite az do konca scope

napr mame zaznam: 2001:49f0:d0b8::/48 174, zaujima nas prvych 48 bitov, ktore su: 0010 0000 0000 0001 0100 1001 1111
0000 1101 0000 1011 1000

teraz staci vkladat bit po bite a to takymto sposobom: koren trie si nastavime ako aktualny node a pozrieme sa, ci uz ma
0 alebo 1 ako syna.
Ak nie, vytvorime novy node a presunieme sa donho - nastavime ho ako novy aktualny node. Ak uz ho ma, iba sa presunieme
doneho. Ideme na dalsi bit a opakujeme. Takto vlozime vsetky bity a na
konci iba nastavime, ze tu je koniec zaznamu a ulozime do node id CDN PoPu - 174

pri hladani prechadzame strukturou podobnym sposobom. V kazdom navstivenom node skontrolujeme, ci to nie je koniec
nejakeho zaznamu a ak ano, ulozime si odpoved - id PoPu a scope, to je index aktualneho bitu. Ak sa nam stane, ze node
nema daneho syna a este sme nevideli ziadny node, ktory by bol koncom zaznamu, vieme, ze pre prichadzajuci zaznam nemame
odpoved. Moze sa nam stat, ze pri prechadzani strukturou narazime na viacej nodes, ktore budu koncom zaznamu, vzdy nas
ale zaujima iba ten posledny, teda staci si nam udrzovat iba 2 premenne ako odpoved a tie pripadne updatovat

je zrejme, ze rychlost hladania nema nic spolocne s poctom ulozenych zaznamov, ale iba s poctom bitov, ktore ma dany
zaznam. ipv6 ma 128 bitov, teda najdlhsie nam to potrva 128 krokov, teda rychlost je konstantna vzhladom k poctu
ulozenych zaznamov



struktura je implementovana v subore **trie.c**, pre otestovanie pozite subor **trie_test.c**. Toto riesenie vsak
nesplna bod 2, pretoze ked som si chcel skontrolovat, ci je toto naozaj optimalne riesenie, objavil som lepsiu
strukturu - radix tree (PATRICIA tree, komprimovany trie)

nevyhoda prveho navrhu je, ze nam budu vznikat linie nodes, ktore vyzeraju nejak tatko: 0->1->1->1->0->1->1->0, teda
node ma iba 1 syna ktory ma tiez jedneho syna atd.. Idea za radix tree je, ze nemusime mat v pamati vsetky tieto nodes,
ale iba jeden ktory bude mat ulozene, ze zodpoveda za bity: 01110110. Toto prinasa komplikacie, najma pri vkladani,
pretoze budeme musiet splitovat nodes.

radix trie je pre mna podstatne tazsi na implementaciu a po dlhsom case skusania som to vzdal a uspokojil sa s
obycajnym trie.
