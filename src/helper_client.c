#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "requests.h"
#include "helper.h"
#include "parson.h"
#include "helper_client.h"
#include <sys/socket.h>
#include <netinet/in.h>

void command_login_admin(char **session_cookie_ptr) {
    // Verific daca deja am un session_cookie(reautentificare cand esti deja logat)
    if (*session_cookie_ptr != NULL) {
        printf("ERROR: Sunteti deja autentificat ca admin\n");
        return;
    }

    char *username = malloc(100 * sizeof(char));  //Alocare dinamica pentru username
    char *password = malloc(100 * sizeof(char));  //Alocare dinamica pentru password

    if (username == NULL || password == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    //Citesc username de la tastatura
    printf("username=\n");
    if (!fgets(username, 100, stdin)) {
        free(username);
        free(password);
        return;
    }
    char *p = strchr(username, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Citesc parola de la tastatura
    printf("password=\n");
    if (!fgets(password, 100, stdin)) {
        free(username);
        free(password);
        return;
    }
    char *p2 = strchr(password, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    //Deschid conexiunea la server
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Payload-ul pentru autentificare
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256, "{\"username\":\"%s\",\"password\":\"%s\"}", username, password);

    //Un array de pointeri la char cu un singur element
    char *p_payload[1];
    //Pun pointerul catre payload(stringul cu JSON) pe pozitia 0 in array
    p_payload[0] = payload;
    char *request = compute_post_request(
        HOST_IP,
        "/api/v1/tema/admin/login",
        "application/json",
        p_payload,
        1, //numarul de elemente din array
        NULL, 0 //fara header suplimentar
    );

    //Trimit cererea catre server
    send_to_server(sockfd, request);

    //Pun raspunsul de la server intr-o variabila
    char *response = receive_from_server(sockfd);

    //Extrag cookie de sesiune
    char *cookie = extract_cookie(response);

    //Daca am primit cookie, autentificarea a avut succes
    if (cookie) {
        if (*session_cookie_ptr) {
            free(*session_cookie_ptr); //eliberez vechiul cookie daca exista
        }
        *session_cookie_ptr = cookie; //salvez noul cookie
        printf("SUCCESS: Admin autentificat cu succes\n");
    } else {
        printf("ERROR: Credentialele nu se potrivesc\n");
    }

    //Eliberez memoria alocata
    close_connection(sockfd);
    free(request);
    free(response);
    free(username);
    free(password);
    free(payload);
}

void command_add_user(char *session_cookie) {
    //Verific daca sunt autentificat ca admin
    if (!session_cookie) {
        printf("ERROR: Nu esti autentificat ca admin\n");
        return;
    }

    char *username = malloc(100 * sizeof(char));  //Alocare dinamica pentru username
    char *password = malloc(100 * sizeof(char));  //Alocare dinamica pentru password

    if (username == NULL || password == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    //Citesc username de la tastatura
    printf("username=\n");
    if (!fgets(username, 100, stdin)) {
        free(username);
        free(password);
        return;
    }
    char *p = strchr(username, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Citesc parola de la tastatura
    printf("password=\n");
    if (!fgets(password, 100, stdin)) {
        free(username);
        free(password);
        return;
    }
    char *p2 = strchr(password, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Payload-ul pentru autentificare
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256, "{\"username\":\"%s\",\"password\":\"%s\"}", username, password);

    //Seteaza coockie
    char *cookies[1];
    cookies[0] = session_cookie;

    char *request = compute_post_request(
        HOST_IP,
        "/api/v1/tema/admin/users",
        "application/json",
        (char*[]){payload}, 1, //payload-ul(un singur element)
        cookies, 1 //cookies(unul singur)
    );

    //Trimit cererea catre server prin socket
    send_to_server(sockfd, request);
    //Raspunsul serverului
    char *response = receive_from_server(sockfd);

    //Daca raspunsul contine "error" sau "ERROR"
    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Informatii incomplete/incorecte\n");
    } else {
        printf("SUCCESS: Utilizator adaugat cu succes\n");
    }

    //Eliberez memoria alocata
    close_connection(sockfd);
    free(request);
    free(response);
    free(username);
    free(password);
    free(payload);
}

void command_get_users(char *session_cookie) {
    if (!session_cookie) {
        printf("ERROR: Nu esti autentificat ca admin\n");
        return;
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    char *cookies[1];
    cookies[0] = session_cookie;

    //Construiesc cererea Get catre rut de users
    char *request = compute_get_request(
        HOST_IP,
        "/api/v1/tema/admin/users",
        NULL, //fara parametrii de query
        cookies, 1
    );

    //Cerere si raspuns
    send_to_server(sockfd, request);
    char *response = receive_from_server(sockfd);

    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu ai permisiuni de admin\n");
    } else {
        //Am permisiuni, deci extrag datele JSON
        char *json_start = strstr(response, "{"); //caut inceputul
        //Parsez obiectul JSON din raspuns
        JSON_Value *json_value = json_parse_string(json_start);
        JSON_Object *obj = json_value_get_object(json_value);
        JSON_Array *users = json_object_get_array(obj, "users");
        printf("SUCCESS: Lista utilizatorilor\n");
        // Parcurg array-ul de utilizatori si afisez fiecare user cu username si password
        for (size_t i = 0; i < json_array_get_count(users); i++) {
            JSON_Object *user = json_array_get_object(users, i);
            const char *user_name = json_object_get_string(user, "username");
            const char *pwd = json_object_get_string(user, "password");
            printf("#%zu %s:%s\n", i+1, user_name, pwd);
        }
        //Eliberez memoria alocata de parson
        json_value_free(json_value);
    }

    close_connection(sockfd);
    free(request);
    free(response);
}

void command_delete_user(char *session_cookie) {
    if (!session_cookie) {
        printf("ERROR: Nu esti autentificat ca admin\n");
        return;
    }

    char *username = malloc(100 * sizeof(char));  //Alocare dinamica pentru username

    if (username == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    //Citesc username de la tastatura
    printf("username=\n");
    if (!fgets(username, 100, stdin)) {
        free(username);
        return;
    }
    char *p = strchr(username, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Construiește url-ul pentru delete
    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/admin/users/%s", username);

    //Aloc memorie pentru mesajul HTTP si pentru linia de header
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    //Scriu metoda DELETE si url in header
    snprintf(line, LINELEN, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    //Adaug header-ul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Daca am cookie de sesiune(adica sunt logat), il pun in header
    if (session_cookie) {
        snprintf(line, LINELEN, "Cookie: %s", session_cookie);
        compute_message(message, line);
    }

    //Adaug o linie goala (terminator de headeruri)
    compute_message(message, "");
    //Eliberez memoria alocata pentru linia de header
    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    // Verific daca raspunsul contine eroare (http 4xx sau cuvantul error/ERROR)
    if (strstr(response, "HTTP/1.1 4") ||
        strstr(response, "\"error\"") ||
        strstr(response, "ERROR")) {
        printf("ERROR: Username invalid\n");
    } else {
        printf("SUCCESS: Utilizator sters\n");
    }

    //Eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(username);
    free(url);
}


void command_logout_admin(char **session_cookie_ptr) {
    if (!*session_cookie_ptr) {
        printf("ERROR: Esti deja autentificat\n");
        return;
    }

    //Deschid conexiunea cu serverul
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Aloc  memorie pentru mesajul de request si pentru linia curenta
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    //Formulez linia de request GET
    snprintf(line, LINELEN, "GET /api/v1/tema/admin/logout HTTP/1.1");
    compute_message(message, line);

    //Adaug headerul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Verific daca exista un cookie de sesiune si il adaug in header
    if (*session_cookie_ptr) {
        snprintf(line, LINELEN, "Cookie: %s", *session_cookie_ptr);
        compute_message(message, line);
    }

    //Adaug linia goala (terminator de headeruri)
    compute_message(message, "");
    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Delogare esuată!\n");
    } else {
        printf("SUCCESS: Admin delogat\n");
        free(*session_cookie_ptr);
        *session_cookie_ptr = NULL; //resetez cookie-ul de sesiune
    }

    close_connection(sockfd);
    free(message);
    free(response);
}

void command_login_user(char **session_cookie_ptr) {
    //Verific daca utilizatorul este autentificat (are session cookie)
    if (*session_cookie_ptr != NULL) {
        printf("ERROR: Esti deja autentificat\n");
        return;
    }
    
    char *admin_username = malloc(100 * sizeof(char));  //Alocare dinamica pentru admin_username
    char *username = malloc(100 * sizeof(char));  //Alocare dinamica pentru username
    char *password = malloc(100 * sizeof(char));  //Alocare dinamica pentru password

    if (admin_username == NULL || username == NULL || password == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    printf("admin_username=\n");
    if (!fgets(admin_username, 100, stdin)) {
        free(admin_username);
        return;
    }
    char *p = strchr(admin_username, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    printf("username=\n");
    if (!fgets(username, 100, stdin)) {
        free(username);
        return;
    }
    char *p2 = strchr(username, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    printf("password=\n");
    if (!fgets(password, 100, stdin)) {
        free(password);
        return;
    }
    char *p3 = strchr(password, '\n');
    if (p3) {
        *p3 = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Creez payload-ului JSON cu datele introduse de utilizator
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256, "{\"admin_username\":\"%s\",\"username\":\"%s\",\"password\":\"%s\"}", admin_username, username, password);

    char *request = compute_post_request(
        HOST_IP,
        "/api/v1/tema/user/login",
        "application/json",
        (char*[]){payload}, 1,
        NULL, 0 //nu sunt trimise cookies suplimentare
    );

    //Cerere si raspuns
    send_to_server(sockfd, request);
    char *response = receive_from_server(sockfd);

    //Extrag cookie-ul de sesiune
    char *cookie = extract_cookie(response);

    //Verifica daca s-a extras un cookie
    if (cookie) {
        if (*session_cookie_ptr) {
            free(*session_cookie_ptr);
        }
        *session_cookie_ptr = cookie;
        printf("SUCCESS: Autentificare reușită\n");
    } else {
        printf("ERROR: Credentialele nu se potrivesc\n");
    }

    close_connection(sockfd);
    free(request);
    free(response);
    free(admin_username);
    free(username);
    free(password);
    free(payload);
}

void command_get_access(char *session_cookie, char **jwt_token_ptr) {
    //Verific daca utilizatorul este autentificat (are session cookie)
    if (!session_cookie) {
        printf("ERROR: Nu ești autentificat\n");
        return;
    }

    //Deschid conexiunea la server
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Setez cookie-ul de sesiune pentru cerere
    char *cookies[1];
    cookies[0] = session_cookie;

    char *request = compute_get_request(
        HOST_IP,
        "/api/v1/tema/library/access",
        NULL,
        cookies, 1
    );

    send_to_server(sockfd, request);
    char *response = receive_from_server(sockfd);

    //Caut inceputul JSON-ului in raspuns
    char *json_start = strstr(response, "{");
    if (json_start) {
        //Parsez JSON-ul pentru a extrage token-ul
        JSON_Value *json_value = json_parse_string(json_start);
        if (json_value) {
            //Extrag obiectul JSON si cautam token-ul
            JSON_Object *obj = json_value_get_object(json_value);
            const char *token = json_object_get_string(obj, "token");
            //Daca token-ul a fost gasit, il salvez si afisez mesajul de succes
            if (token) {
                //Eliberez memoria alocata pentru token-ul vechi, daca exista
                if (*jwt_token_ptr) {
                    free(*jwt_token_ptr);
                }
                //Salvez noul token JWT
                *jwt_token_ptr = strdup(token);
                printf("SUCCESS: Token JWT primit\n");
            }
            //Eliberez memoria alocata pentru obiectul JSON
            json_value_free(json_value);
        }
    }

    close_connection(sockfd);
    free(request);
    free(response);
}

void command_get_movies(char *jwt_token) {
    //Verific daca utilizatorul are un token JWT valid
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Deschid conexiunea
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Aloc memorie pentru mesajul HTTP si linia curenta
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    //Formulez linia de cerere GET
    snprintf(line, LINELEN, "GET /api/v1/tema/library/movies HTTP/1.1");
    compute_message(message, line);

    //Adaug header-ul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Adaug header-ul de autorizare cu token-ul JWT
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    //Adaug linia goala (terminator pentru headeruri)
    compute_message(message, "");

    //Eliberez memoria alocata pentru linia curenta
    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    char *json_start = strstr(response, "[");
    if (json_start) {
        //Parsez JSON-ul
        JSON_Value *json_value = json_parse_string(json_start);
        if (json_value) {
            // Extrage lista de filme si o afisez
            JSON_Array *movies = json_value_get_array(json_value);
            printf("SUCCESS: Lista filmelor\n");
            for (size_t i = 0; i < json_array_get_count(movies); i++) {
                JSON_Object *movie = json_array_get_object(movies, i);
                int id = (int)json_object_get_number(movie, "id");
                const char *title = json_object_get_string(movie, "title");
                printf("#%d %s\n", id, title ? title : "Fara titlu");
            }
            //Eliberez memoria alocata pentru obiectul JSON
            json_value_free(json_value);
        }
    }

    close_connection(sockfd);
    free(message);
    free(response);
}

void command_get_movie(char *jwt_token) {
    //Verific daca utilizatorul are un token JWT valid
    if (!jwt_token) {
        printf("ERROR: Este necesara logarea\n");
        return;
    }

    char *id = malloc(16 * sizeof(char));  //Alocare dinamica pentru id
    if (id == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }
    printf("id=\n");
    if (!fgets(id, 16, stdin)) {
        free(id);
        return;
    }
    char *p = strchr(id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Deschid conexiunea la server
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/movies/%s", id);

    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    snprintf(line, LINELEN, "GET %s HTTP/1.1", url);
    compute_message(message, line);
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);
    compute_message(message, "");
    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Caut inceputul obiectului JSON in raspuns
    char *json_start = strstr(response, "{");
    if (json_start) {
        //Parzez string-ul JSON primit
        JSON_Value *json_value = json_parse_string(json_start);
        if (!json_value) {
            //Daca nu pot parsa JSON, consider ca id-ul e invalid
            printf("ERROR: Filmul cu id=%s nu exista!\n", id);
        } else {
            JSON_Object *obj = json_value_get_object(json_value);
            // Dacă există "error" în răspuns
            if (json_object_get_string(obj, "error")) {
                //Daca exista un camp "error" in JSON consider id invalid
                printf("ERROR: Filmul cu id=%s nu exista!\n", id);
            } else {
                //Daca totul e ok, afisez detaliile filmului
                const char *title = json_object_get_string(obj, "title");
                int year = (int)json_object_get_number(obj, "year");
                const char *description = json_object_get_string(obj, "description");
                float rating = 0.0;
                const char *rating_str = json_object_get_string(obj, "rating");
                if (rating_str) {
                    rating = atof(rating_str);
                } else {
                    rating = (float)json_object_get_number(obj, "rating");
                }

                printf("SUCCESS: Detalii film\n");
                printf("title: %s\n", title);
                printf("year: %d\n", year);
                printf("description: %s\n", description);
                printf("rating: %.1f\n", rating);

            }
            json_value_free(json_value);
        }
    } else {
        //Daca nu primesc deloc JSON inseamna ca nu avm acces la library
        printf("ERROR: Fara acces la library\n");
    }

    //Inchid conexiunea cu serverul si eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(id);
    free(url);

}

void command_add_movie(char *jwt_token) {
    //Verific daca utilizatorul are acces la library
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Alocare dinamica pentru titlu, descriere, an, și rating
    char *title = malloc(100 * sizeof(char));
    char *description = malloc(256 * sizeof(char));
    char *year = malloc(20 * sizeof(char));
    char *rating = malloc(20 * sizeof(char));

    if (!title || !description || !year || !rating) {
        printf("ERROR: Alocare esuata\n");
        free(title);
        free(description);
        free(year); 
        free(rating);
        return;
    }


    printf("title=\n");
    if (!fgets(title, 100, stdin)) {
        free(title);
        free(description); 
        free(year); 
        free(rating);
        return;
    }
    char *p = strchr(title, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    printf("year=\n");
    if (!fgets(year, 20, stdin)) {
        free(title);
        free(description);
        free(year); 
        free(rating);
        return;
    }
    char *p1 = strchr(year, '\n');
    if (p1) {
        *p1 = '\0'; //elimin newline-ul
    }

    printf("description=\n");
    if (!fgets(description, 256, stdin)) {
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p2 = strchr(description, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    printf("rating=\n");
    if (!fgets(rating, 20, stdin)) {
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p3 = strchr(rating, '\n');
    if (p3) {
        *p3 = '\0'; //elimin newline-ul
    }

    //Verific daca vreun camp este gol(incomplet)
    if (strlen(title) == 0 || strlen(description) == 0 || strlen(year) == 0 || strlen(rating) == 0) {
        printf("ERROR: Date incomplete\n");
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }

    //Validare year (int)
    int an;
    if (sscanf(year, "%d", &an) != 1) {
        printf("ERROR: Date invalide\n");
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }

    //Validare rating (float)
    float f_rating;
    if (sscanf(rating, "%f", &f_rating) != 1) {
        printf("ERROR: Date invalide\n");
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Formez payload-ul JSON 
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256,
        "{\"title\":\"%s\",\"year\":%d,\"description\":\"%s\",\"rating\":%.1f}",
        title, an, description, f_rating
    );

    //Construiesc cererea HTTP POST
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    //Linia de start pentru POST
    snprintf(line, LINELEN, "POST /api/v1/tema/library/movies HTTP/1.1");
    compute_message(message, line);

    //Header Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Header Content-Type
    snprintf(line, LINELEN, "Content-Type: application/json");
    compute_message(message, line);

    //Header Content-Length
    snprintf(line, LINELEN, "Content-Length: %zu", strlen(payload));
    compute_message(message, line);

    //Header Authorization cu JWT token
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");
    compute_message(message, payload);

    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu s-a putut adauga filmul\n");
    } else {
        printf("SUCCESS: Film adaugat\n");
    }

    close_connection(sockfd);
    free(message);
    free(response);
    free(title);
    free(description);
    free(year);
    free(rating);
    free(payload);

}

void command_delete_movie(char *jwt_token) {
    //Verific daca utilizatorul are acces la library
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    char *id = malloc(32 * sizeof(char));  //Alocare dinamica pentru id
    if (id == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }
    printf("id=\n");
    if (!fgets(id, 32, stdin)) {
        free(id);
        return;
    }
    char *p = strchr(id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Verific daca id-ul este gol(date incomplete)
    if (strlen(id) == 0) {
        printf("ERROR: Date incomplete\n");
        return;
    }

    //Deschid conexiunea cu serverul
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Formez url-ul pentru request DELETE
    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/movies/%s", id);

    //Creez cererea HTTP DELETE
    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));

    snprintf(line, LINELEN, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");

    free(line);

    //Trimit cererea catre server si primeste raspunsul
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Daca serverul raspunde cu "error", afisez eroare de ID invalid
    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: ID invalid\n");
    } else {
        printf("SUCCESS: Film sters\n");
    }

    //Inchid conexiunea si elibereaz memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(id);
    free(url);

}

void command_update_movie(char *jwt_token) {
    if (!jwt_token) {
        printf("ERROR: Nu ai acces la library\n");
        return;
    }

    char *id = malloc(32 * sizeof(char));  //Alocare dinamica pentru id
    char *title = malloc(100 * sizeof(char));  //Alocare dinamica pentru titlu
    char *description = malloc(256 * sizeof(char));  //Alocare dinamica pentru descriere
    char *year = malloc(20 * sizeof(char));  //Alocare dinamica pentru an
    char *rating = malloc(20 * sizeof(char));  //Alocare dinamica pentru rating
    if (!id || !title || !description || !year || !rating) {
        printf("ERROR: Alocare esuata\n");
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }

    printf("id=\n");
    if (!fgets(id, 32, stdin)) {
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p = strchr(id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    printf("title=\n");
    if (!fgets(title, 100, stdin)) {
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p2 = strchr(title, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    printf("year=\n");
    if (!fgets(year, 20, stdin)) {
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p4 = strchr(year, '\n');
    if (p4) {
        *p4 = '\0'; //elimin newline-ul
    }

    printf("description=\n");
    if (!fgets(description, 256, stdin)) {
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p3 = strchr(description, '\n');
    if (p3) {
        *p3 = '\0'; //elimin newline-ul
    }

    printf("rating=\n");
    if (!fgets(rating, 20, stdin)) {
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }
    char *p5 = strchr(rating, '\n');
    if (p5) {
        *p5 = '\0'; //elimin newline-ul
    }

    // Verifica daca vreun camp este gol(date incomplete)
    if (strlen(id) == 0 || strlen(title) == 0 || strlen(year) == 0 ||
        strlen(description) == 0 || strlen(rating) == 0) {
        printf("ERROR: Date incomplete\n");
        free(id);
        free(title);
        free(description);
        free(year);
        free(rating);
        return;
    }

    //Deschis conexiunea cu serverul
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Convertesc year si rating in int/float pentru payload
    int an;
    float f_rating;
    sscanf(year, "%d", &an);
    sscanf(rating, "%f", &f_rating);

    //Formez payload-ul JSON 
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256,
        "{\"title\":\"%s\",\"year\":%d,\"description\":\"%s\",\"rating\":%.1f}",
        title, an, description, f_rating
    );
    //Construiesc cererea HTTP PUT
    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/movies/%s", id);

    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    //PUT Request
    snprintf(line, LINELEN, "PUT %s HTTP/1.1", url);
    compute_message(message, line);

    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    snprintf(line, LINELEN, "Content-Type: application/json");
    compute_message(message, line);

    snprintf(line, LINELEN, "Content-Length: %zu", strlen(payload));
    compute_message(message, line);

    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");
    compute_message(message, payload);

    free(line);

    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu s-a putut actualiza filmul\n");
    } else {
        printf("SUCCESS: Film actualizat\n");
    }

    //Inchid conexiunea si eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(id);
    free(title);
    free(description);
    free(year);
    free(rating);
    free(payload);
    free(url);

}

void command_get_collections(char *jwt_token) {
    //Verific daca utilizatorul are acces la library
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Deschid conexiunea la server
    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    // Creeaza mesajul HTTP GET pentru colectii
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));
    snprintf(line, LINELEN, "GET /api/v1/tema/library/collections HTTP/1.1");
    compute_message(message, line);

    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");

    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Caut inceputul array-ului JSON
    char *json_start = strstr(response, "[");
    if (json_start) {
        //Parseaza array-ul JSON
        JSON_Value *json_value = json_parse_string(json_start);
        if (json_value) {
            JSON_Array *collections = json_value_get_array(json_value);
            printf("SUCCESS: Lista colectiilor\n");
            for (size_t i = 0; i < json_array_get_count(collections); i++) {
                JSON_Object *colectie = json_array_get_object(collections, i);
                int id = (int)json_object_get_number(colectie, "id");
                const char *title = json_object_get_string(colectie, "title");
                printf("#%d: %s\n", id, title ? title : "");
            }
            json_value_free(json_value);
        }
    }

    //Inchid conexiunea si eliberez memoria folosita
    close_connection(sockfd);
    free(message);
    free(response);
}

void command_get_collection(char *jwt_token) {
    //Verific daca utilizatorul are acces la library
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Citesc id-ul colectiei de la tastatura
    char *id = malloc(16 * sizeof(char));  //Alocare dinamica pentru id
    if (id == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    printf("id=\n");
    if (!fgets(id, 16, stdin)) {
        free(id);
        return;
    }
    char *p = strchr(id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Formez url-ul
    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/collections/%s", id);

    //Creez mesajul HTTP GET
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));
    
    snprintf(line, LINELEN, "GET %s HTTP/1.1", url);
    compute_message(message, line);

    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);

    compute_message(message, line);
    compute_message(message, "");

    free(line);

    //Cerere si raspuns
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Caut inceputul obiectului JSON
    char *json_start = strstr(response, "{");
    if (json_start) {
        JSON_Value *json_value = json_parse_string(json_start);
        if (json_value) {
            JSON_Object *obj = json_value_get_object(json_value);
            //Daca exista campul "error", consider id invalid
            if (json_object_get_string(obj, "error")) {
                printf("ERROR: ID invalid\n");
            } else {
                //Afisez detaliile colectie
                const char *title = json_object_get_string(obj, "title");
                const char *owner = json_object_get_string(obj, "owner");
                printf("SUCCESS: Detalii colectie\n");
                printf("title: %s\n", title ? title : "");
                printf("owner: %s\n", owner ? owner : "");
                //Afisez filmele din colectie
                JSON_Array *movies = json_object_get_array(obj, "movies");
                for (size_t i = 0; i < json_array_get_count(movies); i++) {
                    JSON_Object *movie = json_array_get_object(movies, i);
                    int movie_id = (int)json_object_get_number(movie, "id");
                    const char *movie_title = json_object_get_string(movie, "title");
                    printf("#%d: %s\n", movie_id, movie_title ? movie_title : "");
                }
            }
            json_value_free(json_value);
        }
    }

    //Inchid conexiunea si eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(id);
    free(url);
}

void command_add_collection(char *jwt_token) {
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Citesc titlul colectiei de la tastatura
    char *title = malloc(100 * sizeof(char));  //Alocare dinamica pentru titlu
    printf("title=\n");
    if (!fgets(title, 100, stdin)) {
        free(title);
        return;
    }
    char *p = strchr(title, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Citesc numarul de filme pe care vreau sa le pun in colectie
    int num_movies;
    printf("num_movies=\n");
    scanf("%d", &num_movies);
    if (num_movies <= 0) {
        printf("ERROR: Trebuie să adaugi cel puțin un film\n");
        return;
    }

    //Daca vreau sa pun cel putin un film, imi aloc memorie pentru id-uri
    int *movie_ids = malloc(num_movies * sizeof(int));  
    if (movie_ids == NULL) {
        printf("ERROR: Alocare esuata\n");
        return;
    }

    //Citesc ID-urile filmelor
    for (int i = 0; i < num_movies; i++) {
        printf("movie_id[%d]=\n", i);
        if (scanf("%d", &movie_ids[i]) != 1) {
            free(movie_ids);
            return;
        }
    }

    //Construiesc payload-ul JSON pentru crearea colectiei
    char *payload = malloc(256 * sizeof(char));
    snprintf(payload, 256, "{\"title\":\"%s\"}", title);

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    //Creez mesajul HTTP pentru request-ul de creare colectie
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    snprintf(line, LINELEN, "POST /api/v1/tema/library/collections HTTP/1.1");
    compute_message(message, line);

    //Adaug header Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Specific Content-Type JSON
    snprintf(line, LINELEN, "Content-Type: application/json");
    compute_message(message, line);

    //Adaug header pentru lungimea payload-ului
    snprintf(line, LINELEN, "Content-Length: %zu", strlen(payload));
    compute_message(message, line);

    //Adaug header Authorization cu JWT token
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    //Termin header-urile
    compute_message(message, "");

    //Adaug payload-ul JSON efectiv
    compute_message(message, payload);
    free(line);

    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Incerc sa extrag id-ul colectiei nou create din raspuns
    int collection_id = -1;
    char *json_start = strstr(response, "{");
    if (json_start) {
        JSON_Value *json_value = json_parse_string(json_start);
        if (json_value) {
            JSON_Object *obj = json_value_get_object(json_value);
            collection_id = (int)json_object_get_number(obj, "id");
            json_value_free(json_value);
        }
    }

    //Inchid conexiunea cu serverul si eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(title);
    free(payload);


    //Daca nu am obtinut id, inseamna ca nu s-a creat colectia
    if (collection_id < 0) {
        printf("ERROR: Nu s-a putut adauga colectia\n");
        if (movie_ids) {
            free(movie_ids);
        }
        return;
    }

    //Parcurg fiecare film si il adaug in colectia creata
    int all_ok = 1;
    for (int i = 0; i < num_movies; i++) {
        //Pentru fiecare film deschid o noua conexiune
        int sockfd2 = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

        //Construiesc url-ul pentru adaugare film
        char *url = malloc(256 * sizeof(char));
        snprintf(url, 256, "/api/v1/tema/library/collections/%d/movies", collection_id);

        //Creez payload-ul pentru id-ul filmului curent
        char *payload2 = malloc(64 * sizeof(char));
        snprintf(payload2, 64, "{\"id\":%d}", movie_ids[i]);

        //Creez mesajul HTTP pentru adaugare film in colectie
        char *message2 = calloc(BUFLEN, sizeof(char));
        char *line2 = calloc(LINELEN, sizeof(char));

        snprintf(line2, LINELEN, "POST %s HTTP/1.1", url);
        compute_message(message2, line2);

        snprintf(line2, LINELEN, "Host: %s", HOST_IP);
        compute_message(message2, line2);

        snprintf(line2, LINELEN, "Content-Type: application/json");
        compute_message(message2, line2);

        snprintf(line2, LINELEN, "Content-Length: %zu", strlen(payload2));
        compute_message(message2, line2);

        snprintf(line2, LINELEN, "Authorization: Bearer %s", jwt_token);
        compute_message(message2, line2);

        compute_message(message2, "");
        compute_message(message2, payload2);
        free(line2);

        send_to_server(sockfd2, message2);
        char *response2 = receive_from_server(sockfd2);

        //Verific daca serverul mi-a dat eroare la vreun film
        if (strstr(response2, "error") || strstr(response2, "ERROR")) {
            all_ok = 0;
        }

        //Inchid conexiunea si eliberez memoria pentru fiecare film
        close_connection(sockfd2);
        free(message2);
        free(response2);
        free(url);
        free(payload2);
    }

    //La final, daca totul a mers bine, afisez succes
    if (all_ok) {
        printf("SUCCESS: Colectie adaugata\n");
    } else {
        printf("ERROR: Nu s-a putut adauga colectia!\n");
    }

    //Eliberez memoria folosita pentru vectorul de id-uri de filme
    if (movie_ids) {
        free(movie_ids);
    }
}

void command_delete_collection(char *jwt_token) {
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Citesc id-ul colectiei de la tastatura
    char *id = malloc(32 * sizeof(char));  //Alocare dinamica pentru id
    printf("id=\n");
    if (!fgets(id, 32, stdin)) {
        free(id);
        return;
    }
    char *p = strchr(id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/collections/%s", id);

    // reez mesajul HTTP pentru stergere colectie
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    //Formez cererea DELETE
    snprintf(line, LINELEN, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    //Adaug header-ul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Adaug header-ul Authorization cu JWT token
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    //Adaug linia goala (terminator pentru headeruri)
    compute_message(message, ""); //linie goala, final header
    free(line);

    //Trimit cererea la server si primesc raspunsul
    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Daca serverul raspunde cu error (nu sunt owner sau id invalid), afisez eroare
    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu s-a putut sterge colectia!\n");
    } else {
        printf("SUCCESS: Colectie stearsa\n");
    }

    //Inchid conexiunea si eliberez memoria alocata
    close_connection(sockfd);
    free(message);
    free(response);
    free(id);
    free(url);

}

void command_add_movie_to_collection(char *jwt_token) {
    if (!jwt_token) {
        printf("ERROR: Fara acces library\n");
        return;
    }

    //Citesc id-ul colectiei de la tastatura
    char collection_id[32];
    printf("collection_id=\n");
    if (!fgets(collection_id, sizeof(collection_id), stdin)) {
        return;
    }
    char *p = strchr(collection_id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    //Citesc id-ul filmului pe care vreau sa il adaug in colectie
    char movie_id[32];
    printf("movie_id=\n");
    if (!fgets(movie_id, sizeof(movie_id), stdin)) {
        return;
    }
    char *p2 = strchr(movie_id, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);

    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/collections/%s/movies", collection_id);

    //Creez payload-ul JSON cu id-ul filmului
    char *payload = malloc(64 * sizeof(char));
    snprintf(payload, 64, "{\"id\":%s}", movie_id);

    //Creez mesajul HTTP POST
    char *message = calloc(BUFLEN, sizeof(char));
    char *line = calloc(LINELEN, sizeof(char));

    snprintf(line, LINELEN, "POST %s HTTP/1.1", url);
    compute_message(message, line);

    //Adaug headerul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Specific ca trimit JSON
    snprintf(line, LINELEN, "Content-Type: application/json");
    compute_message(message, line);

    //Adaug headerul cu lungimea payload-ului
    snprintf(line, LINELEN, "Content-Length: %zu", strlen(payload));
    compute_message(message, line);

    //Adaug headerul cu JWT token
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");
    compute_message(message, payload);

    free(line);

    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Daca serverul raspunde cu error (nu sunt owner, id invalid sau alt motiv) afisez eroare
    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu s-a putut adauga filmul in colectie!\n");
    } else {
        printf("SUCCESS: Film adaugat in colectie\n");
    }

    //Inchid conexiunea si eliberez memoria
    close_connection(sockfd);
    free(message);
    free(response);
    free(url);
    free(payload);

}

void command_delete_movie_from_collection(char *jwt_token) {
    if (!jwt_token) {
        printf("ERROR: Nu ai acces la library! (JWT token lipsă)\n");
        return;
    }

    char *collection_id = malloc(32 * sizeof(char)); 
    char *movie_id = malloc(32 * sizeof(char));
    if (collection_id == NULL || movie_id == NULL) {
        printf("ERROR: Alocare esuata\n");
        free(collection_id);
        free(movie_id);
        return;
    }
    printf("collection_id=\n");
    if (!fgets(collection_id, sizeof(collection_id), stdin)) {
        free(collection_id);
        free(movie_id);
        return;
    }
    char *p = strchr(collection_id, '\n');
    if (p) {
        *p = '\0'; //elimin newline-ul
    }

    printf("movie_id=\n");
    if (!fgets(movie_id, sizeof(movie_id), stdin)) {
        free(collection_id);
        free(movie_id);
        return;
    }
    char *p2 = strchr(movie_id, '\n');
    if (p2) {
        *p2 = '\0'; //elimin newline-ul
    }

    int sockfd = open_connection(HOST_IP, PORT, AF_INET, SOCK_STREAM, 0);
    
    char *url = malloc(256 * sizeof(char));
    snprintf(url, 256, "/api/v1/tema/library/collections/%s/movies/%s", collection_id, movie_id);

    char *message = calloc(BUFLEN, sizeof(char));
    char *line    = calloc(LINELEN, sizeof(char));
    
    //Creez mesajul HTTP DELETE
    snprintf(line, LINELEN, "DELETE %s HTTP/1.1", url);
    compute_message(message, line);

    //Adaug header-ul Host
    snprintf(line, LINELEN, "Host: %s", HOST_IP);
    compute_message(message, line);

    //Adaug header-ul Authorization cu JWT token
    snprintf(line, LINELEN, "Authorization: Bearer %s", jwt_token);
    compute_message(message, line);

    compute_message(message, "");

    free(line);

    send_to_server(sockfd, message);
    char *response = receive_from_server(sockfd);

    //Daca serverul raspunde cu error afisez eroare
    if (strstr(response, "error") || strstr(response, "ERROR")) {
        printf("ERROR: Nu s-a putut sterge filmul din colectie!\n");
    } else {
        printf("SUCCESS: Film sters din colectie\n");
    }

    close_connection(sockfd);
    free(message);
    free(response);
}

void command_logout(char **session_cookie_ptr, char **jwt_token_ptr) {
    if (*session_cookie_ptr == NULL && *jwt_token_ptr == NULL) {
        printf("ERROR: Neautentificat\n");
        return; //Utilizatorul nu este autentificat, deci nu se face logout
    }

    //Daca sesiunea exista, o eliberez
    if (*session_cookie_ptr) {
        free(*session_cookie_ptr);
        *session_cookie_ptr = NULL;
    }

    //Daca token-ul JWT exista, il eliberez
    if (*jwt_token_ptr) {
        free(*jwt_token_ptr);
        *jwt_token_ptr = NULL;
    }
    printf("SUCCESS: Utilizator delogat\n");
}
