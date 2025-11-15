#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "requests.h"
#include "helper.h"
#include "parson.h"
#include "helper_client.h"
#include <sys/socket.h>
#include <netinet/in.h>


int main() {
    //Initializare variabile
    char *session_cookie = NULL;
    char *jwt_token = NULL;
    
    // Alocare dinamica pentru comanda de la utilizator
    char *command = malloc(100 * sizeof(char));

    if (command == NULL) {
        printf("ERROR: Alocarea a esuat\n");
        return 1;
    }

    //Bucla principala a programului, care asteapta comenzi de la utilizator
    while (1) {
        //Citesc comanda de la utilizator
        if (!fgets(command, 100, stdin)) {
            break;
        }
        char *p = strchr(command, '\n');
        if (p) {
            *p = '\0'; //elimin newline-ul
        }
        // Verific ce comanda a dat utilizatorul si apelez functia corespunzatoare
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "login_admin") == 0) {
            command_login_admin(&session_cookie);
        } else if (strcmp(command, "add_user") == 0) {
            command_add_user(session_cookie);
        } else if (strcmp(command, "get_users") == 0) {
            command_get_users(session_cookie);
        } else if (strcmp(command, "delete_user") == 0) {
            command_delete_user(session_cookie);
        } else if (strcmp(command, "logout_admin") == 0) {
            command_logout_admin(&session_cookie);
        } else if (strcmp(command, "login") == 0) {
            command_login_user(&session_cookie);
        } else if (strcmp(command, "get_access") == 0) {
            command_get_access(session_cookie, &jwt_token);
        } else if (strcmp(command, "get_movies") == 0) {
            command_get_movies(jwt_token);
        } else if (strcmp(command, "get_movie") == 0) {
            command_get_movie(jwt_token);
        } else if (strcmp(command, "add_movie") == 0) {
            command_add_movie(jwt_token);
        } else if (strcmp(command, "delete_movie") == 0) {
            command_delete_movie(jwt_token);
        } else if (strcmp(command, "update_movie") == 0) {
            command_update_movie(jwt_token);
        } else if (strcmp(command, "get_collections") == 0) {
            command_get_collections(jwt_token);
        } else if (strcmp(command, "get_collection") == 0) {
            command_get_collection(jwt_token);
        } else if (strcmp(command, "add_collection") == 0) {
            command_add_collection(jwt_token);
        } else if (strcmp(command, "delete_collection") == 0) {
            command_delete_collection(jwt_token);
        } else if (strcmp(command, "delete_movie_from_collection") == 0) {
            command_delete_movie_from_collection(jwt_token);
        } else if (strcmp(command, "add_movie_to_collection") == 0) {
            command_add_movie_to_collection(jwt_token);
        } else if (strcmp(command, "logout") == 0) {
            command_logout(&session_cookie, &jwt_token);    
        } else if (strlen(command) == 0) {
            continue;
        } else {
            printf("ERROR: Comanda necunoscuta!\n");
        }
    }

    //Eliberez memoria alocata pentru sesiune si token
    if (session_cookie) {
        free(session_cookie);
    }

    if (jwt_token) {
        free(jwt_token);
    }

    return 0;
}
