#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>

typedef struct {
    uint64_t value;
} ngx_http_cache_key_loc_conf_t;

static ngx_http_output_header_filter_pt ngx_http_next_header_filter;

static void *ngx_http_cache_key_create_loc_conf(ngx_conf_t *conf);

static char *ngx_http_cache_key_enable(ngx_conf_t *cf, ngx_command_t *cmd, void *conf);

static char *ngx_http_cache_key_merge_loc_conf(ngx_conf_t *conf, void *parent, void *child);

static ngx_int_t ngx_http_cache_key_filter(ngx_http_request_t *r);

static ngx_int_t
ngx_http_cache_key_filter_init(ngx_conf_t *cf) {
    ngx_http_next_header_filter = ngx_http_top_header_filter;
    ngx_http_top_header_filter = ngx_http_cache_key_filter;

    return NGX_OK;
}

static ngx_http_module_t ngx_http_cache_key_module_ctx = {
        NULL,                          /* preconfiguration */
        ngx_http_cache_key_filter_init,/* postconfiguration */

        NULL,                          /* create main configuration */
        NULL,                          /* init main configuration */

        NULL,                          /* create server configuration */
        NULL,                          /* merge server configuration */

        ngx_http_cache_key_create_loc_conf,  /* create location configuration */
        ngx_http_cache_key_merge_loc_conf /* merge location configuration */
};

static ngx_command_t ngx_http_cache_key_commands[] = {
        {
                ngx_string("cache_key"),
                NGX_HTTP_LOC_CONF | NGX_CONF_TAKE1,
                ngx_http_cache_key_enable,
                NGX_HTTP_LOC_CONF_OFFSET,
                offsetof(ngx_http_cache_key_loc_conf_t, value),
                NULL
        },
        ngx_null_command
};

ngx_module_t ngx_http_cache_key_module = {
        NGX_MODULE_V1,
        &ngx_http_cache_key_module_ctx, /* module context */
        ngx_http_cache_key_commands,   /* module directives */
        NGX_HTTP_MODULE,               /* module type */
        NULL,                          /* init master */
        NULL,                          /* init module */
        NULL,                          /* init process */
        NULL,                          /* init thread */
        NULL,                          /* exit thread */
        NULL,                          /* exit process */
        NULL,                          /* exit master */
        NGX_MODULE_V1_PADDING
};

static void *ngx_http_cache_key_create_loc_conf(ngx_conf_t *conf) {
    ngx_http_cache_key_loc_conf_t *my_conf;

    my_conf = ngx_pcalloc(conf->pool, sizeof(ngx_http_cache_key_loc_conf_t));
    if (my_conf == NULL) return NGX_CONF_ERROR;

    my_conf->value = NGX_CONF_UNSET_UINT;
    return my_conf;
}

static char *ngx_http_cache_key_merge_loc_conf(ngx_conf_t *cf, void *parent, void *child) {
    ngx_http_cache_key_loc_conf_t *prev = parent;
    ngx_http_cache_key_loc_conf_t *conf = child;

    ngx_conf_merge_uint_value(conf->value, prev->value, 1);

    return NGX_CONF_OK;
}

static ngx_int_t ngx_http_cache_key_filter(ngx_http_request_t *r) {
    if (r->cache == NULL) {
        return ngx_http_next_header_filter(r);
    }

    ngx_http_cache_key_loc_conf_t *conf;
    conf = ngx_http_get_module_loc_conf(r, ngx_http_cache_key_module);

    if (conf->value == 0) return ngx_http_next_header_filter(r);

    static const u_char hex_chars[] = "0123456789abcdef";

    ngx_table_elt_t *cache_header;
    u_char hex_hash1[32];

    cache_header = ngx_list_push(&r->headers_out.headers);
    if (cache_header == NULL) return ngx_http_next_header_filter(r);

    cache_header->hash = 1;
    ngx_str_set(&cache_header->key, "X-Cache-Key");

    cache_header->value.len = 32;
    cache_header->value.data = ngx_pnalloc(r->pool, 32);
    if (cache_header->value.data == NULL) return ngx_http_next_header_filter(r);

    for (int i = 0; i < 16; i++) {
        hex_hash1[i * 2] = hex_chars[r->cache->key[i] >> 4];
        hex_hash1[i * 2 + 1] = hex_chars[r->cache->key[i] & 0x0f];
    }

    ngx_memcpy(cache_header->value.data, hex_hash1, 32);

    return ngx_http_next_header_filter(r);
}

static char *ngx_http_cache_key_enable(ngx_conf_t *cf, ngx_command_t *cmd, void *conf) {
    ngx_http_cache_key_loc_conf_t *cache_key_conf = conf;
    ngx_str_t *value;

    if (cache_key_conf->value != NGX_CONF_UNSET_UINT) {
        return "is duplicate";
    }

    value = cf->args->elts;

    cache_key_conf->value = ngx_atoi(value[1].data, value[1].len);

    if (cache_key_conf->value == (uint64_t) NGX_ERROR) {
        ngx_conf_log_error(NGX_LOG_EMERG, cf, 0, "invalid value: \"%V\"", &value[1]);
    }

    if (cache_key_conf->value != 0 && cache_key_conf->value != 1) {
        ngx_conf_log_error(NGX_LOG_EMERG, cf, 0, "value must be 0 (off) or 1 (on)");
    }

    return NGX_CONF_OK;
}
