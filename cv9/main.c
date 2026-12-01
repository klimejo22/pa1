#include <stdio.h>
#include <stdlib.h>

struct polozka {
    char *album;
    char *skupina;
    char *skladba;
    int rok;
}

struct database {
    int capacity, size;
    polozka *data;
}

void db_init(database *db) {
    db->size = 0;
    db->capacity = 0;
    db->data=NULL;
}
void db_list(database *db) {
    int i;
    for (i = 0; i < db->size; i++) {
        printf("%d %s %s %s", db->data[i].rok, db->data[i].skupina, db->data[i].album, db->data[i].skladba);
    }
}
void db_destroy(database *db) {
    free(db->data);
}
void db_add(database *db, int rok, char *sku, char *al, char *skl) {
    if (db->capacity <= db_size) {
        db->capacity = 2 * db->capacity + 2;
        db->data = (polozka *)realloc(db->data, sizeof(polozka) * db->capacity);
    }
    db->data[db->size].rok = rok;
    db->data[db->size].skupina = sku;
    db->data[db->size].album = al;
    db->data[db->size].skladba = skl;
    db->size++;
}

int najdi_zacatek(char *s) {
    int i = 0;
    char c;

    for (;;) {
        c=s[i];
        if (c == 0) return -1;
        if (!isspace(c)) return i;
        i++;
    }
}

int najdi_konec(char *s) {

}

void nactiRadek(database *db) {
    char *response = NULL;
    size_t len;
    ssize_t ret;

    ret = getline(&response, &len, stdin);
    if (ret<0) {
        return -1;
    }
    if (response[ret-1]=='\n') {
        response[ret-1] = 0;
    }
    int b1 = najdi_zacatek(response);
    int e1 = najdi_konec(response + b1);
    int b2 = najdi_zacatek(response + e1);
    int e2 = najdi_konec(response + b2);
    int b3 = najdi_zacatek(response + e2);
    int e3 = najdi_konec(response + b3);
    int b4 = najdi_zacatek(response + e3);
    int e4 = najdi_konec(response + b4);
    printf("ret=%ld resp=%p len=%lu resp=>%s<\n", ret, response, len, response);
    free(response);

    return 1;
}
int main() {
    database db;
    db_init(&db);
    while (1) {
        nactiRadek();
    }
    db_sort(&db);
    db_list(&db);
    db_destroy(&db);
}