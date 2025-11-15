
## Cum functioneaza

### 1. **Autentificare si sesiune**
- Utilizatorii si adminii se autentifica prin intermediul unui sistem de login bazat pe `username` si `parola`
- La succesul autentificarii, un `session_cookie` este generat si salvat pentru admini si utilizatori, permitand acestora sa efectueze operatiuni fara a fi nevoie sa se autentifice repetat

### 2. **Accesare filme si colectii**
- Dupa autentificare, utilizatorii pot vizualiza filmele din biblioteca, le pot adauga la colectii sau pot modifica detaliile acestora
- Adminii pot efectua operatiuni suplimentare, cum ar fi adaugarea de filme si vizualizarea tuturor utilizatorilor

### 3. **Crearea si gestionarea colectiilor**
- Utilizatorii pot crea colectii de filme, pot adauga filme la acestea si le pot vizualiza
- De asemenea, exista posibilitatea de a sterge filme dintr-o colectie sau intreaga colectie

## Comenzi disponibile

### Comenzi de administrare

1. **'login_admin'**: Autentifica un administrator
2. **'add_user'**: Adauga un utilizator nou (doar admini)
3. **'get_users'**: Afiseaza lista tuturor utilizatorilor (doar admini)
4. **'delete_user'**: Sterge un utilizator existent (doar admini)
5. **'logout_admin'**: Delogheaza administratorul curent

### Comenzi de utilizator

1. **'login'**: Autentifica un utilizator
2. **'get_access'**: Obtine acces la biblioteca de filme
3. **'get_movies'**: Afiseaza toate filmele din biblioteca
4. **'get_movie'**: Vizualizeaza detaliile unui film specific
5. **'add_movie'**: Adauga un film in biblioteca (doar admini)
6. **'delete_movie'**: Sterge un film din biblioteca (doar admini)
7. **'update_movie'**: Actualizeaza detaliile unui film
8. **'get_collections'**: Afiseaza toate colectiile de filme
9. **'get_collection'**: Vizualizeaza o colectie de filme
10. **'add_collection'**: Creeaza o noua colectie de filme
11. **'delete_collection'**: Sterge o colectie existenta
12. **'delete_movie_from_collection'**: Sterge un film dintr-o colectie
13. **'add_movie_to_collection'**: Adauga un film intr-o colectie existenta

### Comenzi comune

1. **'logout'**: Delogheaza utilizatorul curent si reseteaza sesiunea

## Detalii Implementare

### Functii principale din helper_client.c

#### 1. **'command_login_admin'**
   - **Scop**: Permite autentificarea unui administrator pe baza unui `username` si `password`
   - **Explicatie**: 
     - Se verifica daca utilizatorul este deja autentificat. Daca da, returneaza o eroare
     - Se citesc datele de autentificare de la tastatura
     - Se trimite o cerere `POST` catre server pentru autentificare si se preia `session_cookie` daca autentificarea este reusita

#### 2. **'command_add_user'**
   - **Scop**: Permite administratorului sa adauge un nou utilizator
   - **Explicatie**: 
     - Verifica daca utilizatorul este autentificat ca admin (trebuie sa aiba un `session_cookie` valid)
     - Citesc `username` si `password` de la tastatura si se trimite un request `POST` catre server pentru a adauga utilizatorul

#### 3. **'command_get_users'**
   - **Scop**: Permite adminului sa vizualizeze lista tuturor utilizatorilor
   - **Explicatie**: 
     - Se verifica autentificarea adminului.
     - Se trimite o cerere `GET` catre server pentru a obtine lista de utilizatori
     - Raspunsul serverului este procesat si utilizatorii sunt afisati

#### 4. **'command_delete_user'**
   - **Scop**: Permite administratorului sa stearga un utilizator existent
   - **Explicatie**: 
     - Se citeste `username` de la tastatura si se trimite o cerere `DELETE` catre server pentru a sterge utilizatorul specificat

#### 5. **'command_logout_admin'**
   - **Scop**: Permite administratorului sa se deconecteze.
   - **Explicatie**: 
     - Se trimite o cerere `GET` catre server pentru a termina sesiunea si se elibereaza memoria alocata pentru `session_cookie`

#### 6. **'command_login_user'**
   - **Scop**: Permite unui utilizator sa se autentifice.
   - **Explicatie**: 
     - Se citesc datele de autentificare de la tastatura si se trimite o cerere `POST` catre server
     - Daca autentificarea este reusita, se obtine un `session_cookie`

#### 7. **'command_get_access'**
   - **Scop**: Permite utilizatorului sa obtina un token JWT pentru a accesa biblioteca de filme
   - **Explicatie**: 
     - Se trimite o cerere `GET` catre server pentru a obtine tokenul JWT
     - Daca este primit, tokenul este salvat si utilizatorul poate accesa filmele

#### 8. **'command_get_movies'**
   - **Scop**: Permite utilizatorului sa vizualizeze lista completa de filme
   - **Explicatie**: 
     - Se trimite o cerere `GET` catre server cu un header de autorizare bazat pe JWT token
     - Raspunsul este procesat si filmele sunt afisate

#### 9. **'command_add_movie'**
   - **Scop**: Permite unui administrator sa adauge un film in biblioteca de filme
   - **Explicatie**: 
     - Se citesc detalii ale filmului de la tastatura (titlu, descriere, an, rating)
     - Se trimite o cerere `POST` pentru a adauga filmul in biblioteca

#### 10. **'command_delete_movie'**
   - **Scop**: Permite unui administrator sa stearga un film din biblioteca
   - **Explicatie**: 
     - Se citeste `id`-ul filmului de la tastatura si se trimite o cerere `DELETE` pentru a sterge filmul

#### 11. **'command_add_collection'**
   - **Scop**: Permite utilizatorului sa creeze o noua colectie de filme
   - **Explicatie**: 
     - Se citeste titlul colectiei si numarul de filme pe care utilizatorul doreste sa le adauge
     - Se trimite o cerere `POST` pentru a crea colectia

#### 12. **'command_delete_collection'**
   - **Scop**: Permite unui utilizator sau admin sa stearga o colectie
   - **Explicatie**: 
     - Se citeste `id`-ul colectiei de la tastatura si se trimite o cerere `DELETE` pentru a sterge colectia

#### 13. **'command_add_movie_to_collection'**
   - **Scop**: Permite unui utilizator sau admin sa adauge un film intr-o colectie
   - **Explicatie**: 
     - Se citeste `id`-ul colectiei si `id`-ul filmului, iar apoi se trimite o cerere `POST` pentru a adauga filmul la colectie

#### 14. **'command_delete_movie_from_collection'**
   - **Scop**: Permite unui utilizator sau admin sa stearga un film dintr-o colectie
   - **Explicatie**: 
     - Se trimite o cerere `DELETE` pentru a sterge un film dintr-o colectie, folosind `collection_id` si `movie_id`

### Functii de conexiune si manipulare a datelor

- **`open_connection`**: Deschide o conexiune TCP/IP la server
- **`send_to_server`**: Trimite cereri HTTP la server prin socket
- **`receive_from_server`**: Primeste raspunsurile de la server
- **`compute_post_request`, `compute_get_request`**: Construieste cererile HTTP pentru `POST` si `GET`
- **`compute_message`**: Construieste si trimite pachete de mesaje in cadrul cererilor HTTP

## client.c
Gestioneaza toate comenzile introduse de utilizator. Acesta permite utilizatorului sa efectueze operatiuni printr-o interfata de linie de comanda.

### Functionalitati:
- **Autentificare Admin si Utilizator**
- **Adaugare, stergere si vizualizare utilizatori**
- **Gestionare filme si colectii**

Fiecare comanda este legata de o functie specifica care interactioneaza cu serverul pentru a efectua operatiuni prin protocoale HTTP.

## helper_client.h
Contine declaratiile pentru functiile de gestionare a operatiunilor de autentificare, adaugare, stergere si vizualizare a utilizatorilor, filmelor si colectiilor din aplicatie. Aceste functii sunt apelate din fisierul `client.c` pentru a manipula datele utilizatorilor si a interactiona cu serverul backend

Definiții de constante:

- `HOST_IP`: Adresa IP a serverului backend
- `PORT`: Portul pe care serverul acceptă conexiunile

# Functii din parson
## json_parse_string()

* **Scop:**  
  Parsarea unui string JSON si obtinerea unui obiect JSON din acesta
* **Utilizare:**  
  Folosita la extragerea obiectelor JSON din raspunsul HTTP primit de la server

## json_value_get_object()

* **Scop:**  
  Obtinerea obiectului JSON principal dintr-un JSON parsat
* **Utilizare:**  
  Pentru accesarea campurilor din JSON (de exemplu, token JWT, detalii filme)

## json_object_get_array()

* **Scop:**  
  Extragerea unui array JSON dintr-un obiect JSON principal.
* **Utilizare:**  
  Folosita pentru afisarea listelor (ex.: utilizatori, filme, colectii)

## json_array_get_count()

* **Scop:**  
  Obtinerea numarului de elemente dintr-un array JSON
* **Utilizare:**  
  Pentru iterarea prin array-uri JSON (afisarea tuturor filmelor sau utilizatorilor)

## json_array_get_object()

* **Scop:**  
  Extragerea unui obiect JSON individual dintr-un array JSON.
* **Utilizare:**  
  Pentru prelucrarea fiecarui element individual dintr-o lista JSON

## json_object_get_string()

* **Scop:**  
  Extractia valorilor de tip string dintr-un obiect JSON.
* **Utilizare:**  
  Pentru afisarea titlurilor, descrierilor, numelor de utilizatori etc

## json_object_get_number()

* **Scop:**  
  Extractia valorilor numerice dintr-un obiect JSON
* **Utilizare:**  
  Pentru obtinerea ID-urilor, anilor, rating-ului filmelor etc

## json_value_free()

* **Scop:**  
  Eliberarea memoriei alocate pentru obiectele JSON dupa procesare
* **Utilizare:**  
  Prevenirea memory leak-urilor dupa parsarea JSON

## json_value_get_array()

* **Scop:**
<br> Extragerea array-ului JSON radacina dintr-un JSON_Value
* **Utilizare:** 
<br>Dupa parsarea cu json_parse_string, se obtine array-ul principal de obiecte JSON

# Alte informatii

* Celelalte fișiere sunt extrase din laboratorul 9

