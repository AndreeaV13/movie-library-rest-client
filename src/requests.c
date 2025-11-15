#include <stdlib.h>     /* exit, atoi, malloc, free */
#include <stdio.h>
#include <unistd.h>     /* read, write, close */
#include <string.h>     /* memcpy, memset */
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>
#include "helper.h"
#include "requests.h"

char *compute_get_request(char *host, char *url, char *query_params,
                          char **cookies, int cookies_count)
{
    //Aloc memorie pentru mesajul HTTP si pentru linia de header
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    //Formez linia de GET request, adaugand parametrii de query daca exista
    if (query_params) {
        snprintf(line, LINELEN, "GET %s?%s HTTP/1.1", url, query_params);
    } else {
        snprintf(line, LINELEN, "GET %s HTTP/1.1", url);
    }

    //Adaug linia de request la mesaj
    compute_message(message, line);

    //Adaug header-ul Host
    snprintf(line, LINELEN, "Host: %s", host);
    compute_message(message, line);

    //Daca exista cookies, le adaug in header
    if (cookies && cookies_count > 0) {
        strcpy(line, "Cookie: ");
        for (int i = 0; i < cookies_count; i++) {
            strcat(line, cookies[i]);
            if (i < cookies_count - 1) strcat(line, "; ");
        }
        compute_message(message, line);
    }

    //Adaug linia goala care semnaleaza sfarsitul header-ului
    compute_message(message, "");

    free(line);
    return message;
}


char *compute_post_request(char *host, char *url, char *content_type,
                           char **body_data, int body_fields, 
                           char **cookies, int cookies_count)
{
    //Aloc spatiu pentru mesaj, linie si body-ul request-ului
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));
    char *body_buffer = calloc(LINELEN, sizeof(char));

    //Formez body-ul request-ului, in functie de tipul de content
    if (strcmp(content_type, "application/json") == 0) {
        //Daca este JSON, copiez direct corpul din body_data
        strcpy(body_buffer, body_data[0]);
    } else {
        //Daca nu este JSON, formez body-ul din campurile de tip key-value
        for (int i = 0; i < body_fields; i++) {
            strcat(body_buffer, body_data[2*i]);
            strcat(body_buffer, "=");
            strcat(body_buffer, body_data[2*i+1]);
            if (i < body_fields - 1) strcat(body_buffer, "&");
        }
    }

    // Restul codului e la fel
    snprintf(line, LINELEN, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    snprintf(line, LINELEN, "Host: %s", host);
    compute_message(message, line);

    snprintf(line, LINELEN, "Content-Type: %s", content_type);
    compute_message(message, line);
    snprintf(line, LINELEN, "Content-Length: %zu", strlen(body_buffer));
    compute_message(message, line);

    if (cookies && cookies_count > 0) {
        strcpy(line, "Cookie: ");
        for (int i = 0; i < cookies_count; i++) {
            strcat(line, cookies[i]);
            if (i < cookies_count - 1) strcat(line, "; ");
        }
        compute_message(message, line);
    }

    compute_message(message, "");
    compute_message(message, body_buffer);

    free(line);
    free(body_buffer);
    return message;
}

