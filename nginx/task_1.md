### Zadanie

- **Predpokladejme webovy server nginx nastaveny v modu reverzni proxy se zapnutou cache (
  viz http://nginx.org/en/docs/http/ngx_http_proxy_module.html, zejmena direktivy proxy_cache\*).**

### Riešenie

1. **Zjistete podle jakeho klice nginx v cache vyhledava.**
    - nginx ma direktivu **proxy_cache_key**, ktorá definuje, ako sa tvori kľúč z prichadzajucich
      requestov. Defaultna hodnota je nastavena na **\$scheme\$proxy_host\$uri\$is_args$args**
    - ak nam napriklad pride takýto request: **https://example.com/products?id=5&color=red**
        - **$scheme**: https
        - **$proxy_host**: example.com
        - **$uri**: /products
        - **$is_args**: ? (toto neznamena neviem, naozaj to je "?", pretoze su v requeste nejake
          query parametre, inak by bol prazdny)
        - **$args**: id=5&color=red
    - nginx nehlada pomocou presne tohoto kluca, ale jeho hashu (vid otazka 2)


2. **Urcete, jak se tento klic vypocitava**
    - zahashuje sa pomocou md5 kluc ziskany z predchadzajucej otazky


3. **K cemu vsemu se pouziva**
    - na odpoved dalsich otazok som si stiahol source code nginx a precital som snad podstatne
      subory
    - kluc sa pouziva pri vkladani, mazani a hladani v cache. Nginx musi zistit, ci ma ulozene v
      cache odpoved na
      request. Cache data su ulozene v suboroch na disku. Meno suboru je hash kluca. Aby nginx
      nemusel interagovat s FS pri kazdom zisteni, ci dany subor existuje alebo nie, udrzuje si
      rbtree strukturu v pamati. Tak vie rychlo zistit, ci moze precitat odpoved z ulozeneho suboru
      alebo nie. Ked nejaku odpoved prida do cache - prida subor do FS, updatuje aj rbtree - je
      ulozeny v zdielanej pamati vsetkych workerov


4. **Popiste jeho lokaci z hlediska datovych struktur nginxu**
    - kluc je ulozeny v strukture ngx_http_cache_t - to je alias pre ngx_http_cache_s
    - ```c
         struct ngx_http_cache_s {
             ngx_file_t                       file;
             ngx_array_t                      keys;
             uint32_t                         crc32;
             u_char                           key[NGX_HTTP_CACHE_KEY_LEN];
             u_char                           main[NGX_HTTP_CACHE_KEY_LEN];
         ...
         ```


5. **i z hlediska typu pametoveho umisteni tak, jak na nej nahlizi OS**
    - nerozumiem otazke, zahashovany kluc je iba pole unsigned char, je ulozeny obycajne v RAM
  