#include "buffer.h"

// Creeaza un buffer gol: fara memorie alocata, marime zero
buffer buffer_init(void) {
    buffer buffer;

    buffer.data = NULL;  // nu exista inca nicio locatie de stocare
    buffer.size = 0;     // nu avem niciun octet in buffer

    return buffer;       // returneaza buffer initializat
}

// Elibereaza memoria folosita de buffer si reseteaza campurile
void buffer_destroy(buffer *buffer) {
    if (buffer->data != NULL) {
        free(buffer->data);     // elibereaza zona de memorie alocata anterior
        buffer->data = NULL;     // evita dangling pointer
    }

    buffer->size = 0;           // marimea devine zero
}

// Verifica daca buffer-ul este gol (nu are memorie alocata)
int buffer_is_empty(buffer *buffer) {
    return buffer->data == NULL;  // returneaza 1 daca nu exista memorie, altfel 0
}

// Adauga date noi la sfarsitul buffer-ului
void buffer_add(buffer *buffer, const char *data, size_t data_size) {
    if (buffer->data != NULL) {
        // extinde zona de memorie existenta cu data_size octeti
        buffer->data = realloc(buffer->data, buffer->size + data_size);
    } else {
        // aloca pentru prima data memorie exact cat e nevoie
        buffer->data = calloc(data_size, 1);
    }

    // copiaza data_size octeti din data in buffer, de la pozitia buffer->size
    memcpy(buffer->data + buffer->size, data, data_size);

    buffer->size += data_size;  // actualizeaza marimea totala
}

// Cauta secventa data in buffer (senzitiv la case) si returneaza pozitia, sau -1 daca nu gaseste
int buffer_find(buffer *buffer, const char *data, size_t data_size) {
    if (data_size > buffer->size) {
        return -1;  // nu exista suficiente octeti pentru cautare
    }

    size_t last_pos = buffer->size - data_size + 1;  // ultima pozitie posibila de start

    for (size_t i = 0; i < last_pos; ++i) {
        size_t j;
        // verificam fiecare octet din data pe pozitiile consecutive
        for (j = 0; j < data_size; ++j) {
            if (buffer->data[i + j] != data[j]) {
                break;  // mismatch, iesim din comparatie
            }
        }
        if (j == data_size) {
            return i;  // am gasit secventa incepe la pozitia i
        }
    }
    return -1;  // nu am gasit secventa
}

// Cauta secventa data in buffer ignorand diferenta intre litere mari si mici
int buffer_find_insensitive(buffer *buffer, const char *data, size_t data_size) {
    if (data_size > buffer->size) {
        return -1;  // prea putine date pentru comparatie
    }

    size_t last_pos = buffer->size - data_size + 1;

    for (size_t i = 0; i < last_pos; ++i) {
        size_t j;
        for (j = 0; j < data_size; ++j) {
            // comparatie ignorand majuscule/minuscule
            if (tolower(buffer->data[i + j]) != tolower((unsigned char)data[j])) {
                break;
            }
        }
        if (j == data_size) {
            return i;  // secventa gasita la pozitia i
        }
    }
    return -1;  // nu s-a gasit secventa
}
