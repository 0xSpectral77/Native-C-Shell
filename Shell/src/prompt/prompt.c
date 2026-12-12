#include <string.h>
#include <stdlib.h>
#include <stdio.h>

//Posterior consulta a las páginas man -> man 3 getpwuid
#include <pwd.h>
#include <unistd.h>

int check_if_root() {
    int is_root = getuid();
    if (is_root != 0) {
        return 0;
    }
    return 1;
}

char get_symbol(int is_root) {
    char symbol = '$';
    if (is_root) {
        symbol = '#';
    }
    return symbol;
}

//Función para devolver el nombre de usuario
char *get_username() {
    /*
        Estructura obtenida que contiene datos referentes al parseo del /etc/passwd
        A partir de esta estructura extraemos el nombre del usuario
        Llamamos a la función getpwuid que espera un uid y devuelve dicha struct
    */
    struct passwd *passwd_user = getpwuid(geteuid());
    if (passwd_user == NULL) {
        free(passwd_user);
        return NULL;
    }
    size_t size = 0;
    while(passwd_user->pw_name[size] != '\0') {
        size++;
    }
    char *username = malloc(size+1);
    if (username == NULL) {
        free(username);
        return NULL;
    }
    memcpy(username, passwd_user->pw_name, size);
    username[size] = '\0';
    return username;
}

char *get_path() {
    size_t size = 16;
    char *path = malloc(size);
    if (path == NULL) {
        free(path);
        return NULL;
    }
    while(getcwd(path, size) == NULL) {
        char *tmp = realloc(path, size*2);
        if(!tmp) {
            free(path);
            return NULL;
        }
        path = tmp;
        size*=2;
    }
    return path;
}

char *get_hostname() {
    size_t size = 16;
    char *hostname = malloc(size);
    if (hostname == NULL) {
        free(hostname);
        return NULL;
    }
    while(gethostname(hostname, size) != 0) {
        char *tmp = realloc(hostname, size*2);
        if(!tmp) {
            free(hostname);
            return NULL;
        }
        hostname = tmp;
        size*=2;
    }
    return hostname;
}

void display_prompt() {
    char *hostname = get_hostname();
    char *username = get_username();
    int is_root = check_if_root();
    char symbol = get_symbol(is_root);
    char *path = get_path();

    char *words[] = {hostname, username, path};
    size_t len = 0;
    for (size_t i = 0; i < 3; i++) {
        len += strlen(words[i])+1;
    }
    len+=1;
    char * msg = malloc(len+8);
    snprintf(msg, len+8,"%s@%s:[%s]:%c ", username, hostname, path, symbol);
    printf("%s", msg);
}


