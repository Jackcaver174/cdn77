cmake_minimum_required(VERSION 3.26)
project(ngx_http_hello_module C)

set(CMAKE_C_STANDARD 17)

set(NGINX_SRC_DIR "/Users/karolkostelansky/nginx-1.27.5")

include_directories(
        ${NGINX_SRC_DIR}/src/core
        ${NGINX_SRC_DIR}/src/event
        ${NGINX_SRC_DIR}/src/event/modules
        ${NGINX_SRC_DIR}/src/os/unix
        ${NGINX_SRC_DIR}/src/http
        ${NGINX_SRC_DIR}/src/http/modules
        ${NGINX_SRC_DIR}/src/http/v2
        ${NGINX_SRC_DIR}/src/mail
        ${NGINX_SRC_DIR}/src/stream
        ${NGINX_SRC_DIR}/objs
        ${NGINX_SRC_DIR}
)

add_executable(ngx_http_hello_module
        ngx_http_cache_key_module.c)
