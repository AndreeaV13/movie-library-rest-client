#ifndef HELPER_CLIENT_H
#define HELPER_CLIENT_H

#define HOST_IP "63.32.125.183"
#define PORT 8081

void command_login_admin(char **session_cookie_ptr);
void command_add_user(char *session_cookie);
void command_get_users(char *session_cookie);
void command_delete_user(char *session_cookie);
void command_logout_admin(char **session_cookie_ptr);
void command_login_user(char **session_cookie_ptr);
void command_get_access(char *session_cookie, char **jwt_token_ptr);
void command_get_movies(char *jwt_token);
void command_get_movie(char *jwt_token);
void command_add_movie(char *jwt_token);
void command_delete_movie(char *jwt_token);
void command_update_movie(char *jwt_token);
void command_get_collections(char *jwt_token);
void command_get_collection(char *jwt_token);
void command_add_collection(char *jwt_token);
void command_delete_collection(char *jwt_token);
void command_delete_movie_from_collection(char *jwt_token);
void command_add_movie_to_collection(char *jwt_token);
void command_logout(char **session_cookie_ptr, char **jwt_token_ptr);

#endif