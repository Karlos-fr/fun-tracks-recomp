/**
 * @file ft_update.c
 * @brief Mise à jour du jeu depuis les versions publiées sur GitHub (voir ft_update.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "platform/ft_update.h"

#include <SDL3/SDL.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winhttp.h>
#endif

#ifndef FT_VERSION_STRING
#define FT_VERSION_STRING "0.0.0"
#endif

/** Hôte de l'API de GitHub et dernière version publiée du dépôt des versions (pré-versions comprises :
 *  /releases/latest les ignore). */
#define API_HOST L"api.github.com"
#define API_PATH L"/repos/Karlos-fr/fun-tracks-recomp-releases/releases?per_page=1"
/** Fin du nom du zip joint à chaque version pour Windows (docs/RELEASE.md), et nom de son exe. */
#define ZIP_ASSET_SUFFIX "-windows-x64.zip"
#define ZIP_EXE_NAME L"FunTracks.exe"
/** Dossier de la version téléchargée, à côté de l'exe, et fin des fichiers remplacés. */
#define STAGING_DIRECTORY L"ft_update"
#define REPLACED_SUFFIX L".ft_old"
/** Plus grande réponse de l'API lue, et plus grand zip accepté. */
#define MAX_API_BYTES (512 * 1024)
#define MAX_ZIP_BYTES (256 * 1024 * 1024)
/** Place des notes de la version. */
#define NOTES_CAPACITY (32 * 1024)

static SDL_AtomicInt s_state;
/** Version proposée et ses notes, écrites par le fil de vérification avant FT_UPDATE_AVAILABLE. */
static char s_version[64];
static char s_notes[NOTES_CAPACITY];

/** @brief Dit si la plateforme sait se mettre à jour (voir ft_update.h). */
int ft_update_is_supported(void)
{
#ifdef _WIN32
    return 1;
#else
    return 0;
#endif
}

/** @brief Étape de la mise à jour (voir ft_update.h). */
FtUpdateState ft_update_state(void)
{
    return (FtUpdateState)SDL_GetAtomicInt(&s_state);
}

/** @brief Version proposée (voir ft_update.h). */
const char *ft_update_version(void)
{
    return ft_update_state() >= FT_UPDATE_AVAILABLE ? s_version : "";
}

/** @brief Notes de la version proposée (voir ft_update.h). */
const char *ft_update_notes(void)
{
    return ft_update_state() >= FT_UPDATE_AVAILABLE ? s_notes : "";
}

#ifdef _WIN32

/** Adresse du zip de la version proposée, écrite avec elle par le fil de vérification. */
static char s_zip_url[1024];

/**
 * @brief Compare deux numéros de version `X.Y.Z` (un `v` devant et une suite comme `-alpha` ignorés).
 * @param left Premier numéro.
 * @param right Second numéro.
 * @return Négatif, nul ou positif selon que left est plus ancien, égal ou plus récent.
 */
static int compare_versions(const char *left, const char *right)
{
    int part;

    if (*left == 'v' || *left == 'V') ++left;
    if (*right == 'v' || *right == 'V') ++right;
    for (part = 0; part < 3; ++part) {
        long a = SDL_strtol(left, (char **)&left, 10);
        long b = SDL_strtol(right, (char **)&right, 10);

        if (a != b) {
            return a < b ? -1 : 1;
        }
        if (*left == '.') ++left;
        if (*right == '.') ++right;
    }
    return 0;
}

/**
 * @brief Ajoute un caractère Unicode, codé en UTF-8, à un texte.
 * @param out Texte.
 * @param used Octets déjà écrits ; avancé.
 * @param size Taille de out (zéro final compris).
 * @param code Caractère.
 */
static void append_utf8(char *out, size_t *used, size_t size, unsigned long code)
{
    char bytes[4];
    size_t count;
    size_t index;

    if (code < 0x80) {
        bytes[0] = (char)code;
        count = 1;
    } else if (code < 0x800) {
        bytes[0] = (char)(0xC0 | (code >> 6));
        bytes[1] = (char)(0x80 | (code & 0x3F));
        count = 2;
    } else {
        bytes[0] = (char)(0xE0 | (code >> 12));
        bytes[1] = (char)(0x80 | ((code >> 6) & 0x3F));
        bytes[2] = (char)(0x80 | (code & 0x3F));
        count = 3;
    }
    for (index = 0; index < count && *used + 1 < size; ++index) {
        out[(*used)++] = bytes[index];
    }
}

/**
 * @brief Lit une chaîne JSON qui suit une clé (`"key": "valeur"`), échappements compris (`\n`, `\"`,
 *        `\uXXXX`…) ; une valeur trop longue est coupée.
 * @param from Début de la recherche.
 * @param key Clé, guillemets compris (par exemple `"tag_name"`).
 * @param out Reçoit la valeur, en UTF-8.
 * @param size Taille de out.
 * @return Fin de la valeur lue, ou NULL si la clé manque ou n'a pas de texte pour valeur.
 */
static const char *json_string(const char *from, const char *key, char *out, size_t size)
{
    const char *at = SDL_strstr(from, key);
    size_t used = 0;

    if (at == NULL) {
        return NULL;
    }
    at += SDL_strlen(key);
    while (*at == ' ' || *at == ':' || *at == '\t' || *at == '\r' || *at == '\n') {
        ++at;
    }
    if (*at != '"') {
        return NULL;
    }
    for (++at; *at != '\0' && *at != '"'; ++at) {
        if (*at != '\\') {
            if (used + 1 < size) {
                out[used++] = *at;
            }
            continue;
        }
        ++at;
        switch (*at) {
        case 'n': append_utf8(out, &used, size, '\n'); break;
        case 't': append_utf8(out, &used, size, ' '); break;
        case 'r': case 'b': case 'f': break;
        case 'u': {
            char digits[5] = { 0 };

            SDL_memcpy(digits, at + 1, 4);
            if (SDL_strlen(digits) == 4) {
                append_utf8(out, &used, size, SDL_strtoul(digits, NULL, 16));
                at += 4;
            }
            break;
        }
        case '\0': --at; break;
        default: append_utf8(out, &used, size, (unsigned char)*at); break;
        }
    }
    out[used] = '\0';
    return *at == '"' ? at + 1 : at;
}

/**
 * @brief Lit une adresse HTTPS en entier (redirections suivies : les fichiers joints de GitHub sont
 *        servis par un autre hôte).
 * @param url Adresse complète, en caractères larges.
 * @param max_bytes Plus grande réponse acceptée.
 * @param size Reçoit la taille lue.
 * @return La réponse (SDL_free), terminée par un zéro, ou NULL en cas d'échec.
 */
static char *http_get(const wchar_t *url, size_t max_bytes, size_t *size)
{
    URL_COMPONENTS parts;
    wchar_t host[256];
    wchar_t path[2048];
    HINTERNET session = NULL;
    HINTERNET connection = NULL;
    HINTERNET request = NULL;
    char *body = NULL;
    size_t used = 0;
    size_t capacity = 0;
    DWORD status = 0;
    DWORD status_size = sizeof(status);
    int is_done = 0;

    SDL_zero(parts);
    parts.dwStructSize = sizeof(parts);
    parts.lpszHostName = host;
    parts.dwHostNameLength = SDL_arraysize(host);
    parts.lpszUrlPath = path;
    parts.dwUrlPathLength = SDL_arraysize(path);
    if (!WinHttpCrackUrl(url, 0, 0, &parts) || parts.nScheme != INTERNET_SCHEME_HTTPS) {
        return NULL;
    }
    /* GitHub refuse les demandes sans agent. */
    session = WinHttpOpen(L"FunTracks-recomp", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                          WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (session != NULL) {
        WinHttpSetTimeouts(session, 10000, 10000, 15000, 30000);
        connection = WinHttpConnect(session, host, parts.nPort, 0);
    }
    if (connection != NULL) {
        request = WinHttpOpenRequest(connection, L"GET", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                     WINHTTP_FLAG_SECURE);
    }
    if (request != NULL &&
        WinHttpSendRequest(request, L"Accept: application/vnd.github+json\r\n", (DWORD)-1L, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(request, NULL) &&
        WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                            &status, &status_size, WINHTTP_NO_HEADER_INDEX) &&
        status == 200) {
        for (;;) {
            DWORD available = 0;
            DWORD read = 0;

            if (!WinHttpQueryDataAvailable(request, &available)) {
                break;
            }
            if (available == 0) {
                is_done = 1;
                break;
            }
            if (used + available + 1 > max_bytes) {
                break;
            }
            if (used + available + 1 > capacity) {
                size_t grown = SDL_max(capacity * 2, used + available + 1);
                char *larger = (char *)SDL_realloc(body, grown);

                if (larger == NULL) {
                    break;
                }
                body = larger;
                capacity = grown;
            }
            if (!WinHttpReadData(request, body + used, available, &read)) {
                break;
            }
            used += read;
        }
    }
    if (request != NULL) WinHttpCloseHandle(request);
    if (connection != NULL) WinHttpCloseHandle(connection);
    if (session != NULL) WinHttpCloseHandle(session);
    if (!is_done) {
        SDL_free(body);
        return NULL;
    }
    if (body == NULL) {
        body = (char *)SDL_malloc(1);
        if (body == NULL) {
            return NULL;
        }
    }
    body[used] = '\0';
    *size = used;
    return body;
}

/**
 * @brief Chemin d'un fichier à côté de l'exe en service.
 * @param name Nom du fichier (NULL : l'exe lui-même).
 * @param suffix Fin ajoutée (L"" : aucune).
 * @param out Reçoit le chemin.
 * @param count Places de out.
 * @return 1 si le chemin tient, 0 sinon.
 */
static int beside_exe(const wchar_t *name, const wchar_t *suffix, wchar_t *out, size_t count)
{
    DWORD length = GetModuleFileNameW(NULL, out, (DWORD)count);
    wchar_t *slash;

    if (length == 0 || length >= count) {
        return 0;
    }
    if (name != NULL) {
        slash = wcsrchr(out, L'\\');
        if (slash == NULL) {
            return 0;
        }
        slash[1] = L'\0';
        if (wcscat_s(out, count, name) != 0) {
            return 0;
        }
    }
    return wcscat_s(out, count, suffix) == 0;
}

/**
 * @brief Vide et efface un dossier sans sous-dossiers.
 * @param directory Chemin du dossier.
 */
static void remove_directory(const wchar_t *directory)
{
    wchar_t pattern[MAX_PATH * 2];
    wchar_t path[MAX_PATH * 2];
    WIN32_FIND_DATAW found;
    HANDLE search;

    if (swprintf(pattern, SDL_arraysize(pattern), L"%ls\\*", directory) < 0) {
        return;
    }
    search = FindFirstFileW(pattern, &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 &&
                swprintf(path, SDL_arraysize(path), L"%ls\\%ls", directory, found.cFileName) >= 0) {
                DeleteFileW(path);
            }
        } while (FindNextFileW(search, &found));
        FindClose(search);
    }
    RemoveDirectoryW(directory);
}

/**
 * @brief Efface les restes de la mise à jour précédente : fichiers remplacés (REPLACED_SUFFIX) et
 *        dossier de la version téléchargée.
 */
static void remove_leftovers(void)
{
    wchar_t pattern[MAX_PATH * 2];
    wchar_t path[MAX_PATH * 2];
    WIN32_FIND_DATAW found;
    HANDLE search;

    if (beside_exe(L"*", REPLACED_SUFFIX, pattern, SDL_arraysize(pattern))) {
        search = FindFirstFileW(pattern, &found);
        if (search != INVALID_HANDLE_VALUE) {
            do {
                if (beside_exe(found.cFileName, L"", path, SDL_arraysize(path))) {
                    DeleteFileW(path);
                }
            } while (FindNextFileW(search, &found));
            FindClose(search);
        }
    }
    if (beside_exe(STAGING_DIRECTORY, L"", path, SDL_arraysize(path))) {
        remove_directory(path);
    }
}

/**
 * @brief Fil de vérification : dernière version publiée ; proposée si elle est plus récente et a son
 *        zip pour Windows, avec ses notes.
 * @param data Inutilisé.
 * @return 0.
 */
static int SDLCALL check_thread(void *data)
{
    size_t size = 0;
    char *body = http_get(L"https://" API_HOST API_PATH, MAX_API_BYTES, &size);
    FtUpdateState state = FT_UPDATE_UP_TO_DATE;

    (void)data;
    if (body != NULL && json_string(body, "\"tag_name\"", s_version, sizeof(s_version)) != NULL &&
        compare_versions(s_version, FT_VERSION_STRING) > 0) {
        const char *at = body;

        /* Fichiers joints : le zip pour Windows. */
        while ((at = json_string(at, "\"browser_download_url\"", s_zip_url, sizeof(s_zip_url))) != NULL) {
            size_t length = SDL_strlen(s_zip_url);
            size_t suffix = SDL_strlen(ZIP_ASSET_SUFFIX);

            if (length > suffix && SDL_strcmp(s_zip_url + length - suffix, ZIP_ASSET_SUFFIX) == 0 &&
                SDL_strncmp(s_zip_url, "https://", 8) == 0) {
                if (s_version[0] == 'v' || s_version[0] == 'V') {
                    SDL_memmove(s_version, s_version + 1, SDL_strlen(s_version));
                }
                if (json_string(body, "\"body\"", s_notes, sizeof(s_notes)) == NULL) {
                    s_notes[0] = '\0';
                }
                state = FT_UPDATE_AVAILABLE;
                break;
            }
        }
    }
    SDL_free(body);
    SDL_SetAtomicInt(&s_state, state);
    return 0;
}

/**
 * @brief Décompresse un zip dans un dossier avec le `tar.exe` de Windows (Windows 10 1803 et après).
 * @param zip Chemin du zip.
 * @param directory Dossier d'arrivée.
 * @return 1 si tar a réussi, 0 sinon.
 */
static int extract_zip(const wchar_t *zip, const wchar_t *directory)
{
    wchar_t tar[MAX_PATH * 2];
    wchar_t command[MAX_PATH * 6];
    UINT length = GetSystemDirectoryW(tar, MAX_PATH);
    STARTUPINFOW startup;
    PROCESS_INFORMATION process;
    DWORD code = 1;

    if (length == 0 || length >= MAX_PATH || wcscat_s(tar, SDL_arraysize(tar), L"\\tar.exe") != 0 ||
        swprintf(command, SDL_arraysize(command), L"\"%ls\" -xf \"%ls\" -C \"%ls\"", tar, zip, directory) < 0) {
        return 0;
    }
    SDL_zero(startup);
    startup.cb = sizeof(startup);
    SDL_zero(process);
    if (!CreateProcessW(tar, command, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &startup, &process)) {
        return 0;
    }
    if (WaitForSingleObject(process.hProcess, 120000) != WAIT_OBJECT_0 || !GetExitCodeProcess(process.hProcess, &code)) {
        TerminateProcess(process.hProcess, 1);
        code = 1;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return code == 0;
}

/**
 * @brief Dit si un fichier commence comme un exe Windows (`MZ`).
 * @param path Chemin du fichier.
 * @return 1 si oui, 0 sinon.
 */
static int is_exe(const wchar_t *path)
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    char header[2] = { 0 };
    DWORD read = 0;
    int result;

    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    result = ReadFile(file, header, 2, &read, NULL) && read == 2 && header[0] == 'M' && header[1] == 'Z';
    CloseHandle(file);
    return result;
}

/**
 * @brief Fil de téléchargement : le zip de la version proposée, écrit dans le dossier `ft_update`,
 *        décompressé là, puis effacé ; la version est prête si son exe y est.
 * @param data Inutilisé.
 * @return 0.
 */
static int SDLCALL download_thread(void *data)
{
    wchar_t url[1024];
    wchar_t directory[MAX_PATH * 2];
    wchar_t zip[MAX_PATH * 2];
    wchar_t exe[MAX_PATH * 2];
    size_t size = 0;
    char *bytes = NULL;
    FtUpdateState state = FT_UPDATE_FAILED;

    (void)data;
    if (!beside_exe(STAGING_DIRECTORY, L"", directory, SDL_arraysize(directory)) ||
        swprintf(zip, SDL_arraysize(zip), L"%ls\\update.zip", directory) < 0 ||
        swprintf(exe, SDL_arraysize(exe), L"%ls\\%ls", directory, ZIP_EXE_NAME) < 0) {
        SDL_SetAtomicInt(&s_state, state);
        return 0;
    }
    remove_directory(directory);
    if (MultiByteToWideChar(CP_UTF8, 0, s_zip_url, -1, url, (int)SDL_arraysize(url)) > 0) {
        bytes = http_get(url, MAX_ZIP_BYTES, &size);
    }
    if (bytes != NULL && size > 4 && bytes[0] == 'P' && bytes[1] == 'K' && CreateDirectoryW(directory, NULL)) {
        HANDLE file = CreateFileW(zip, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        DWORD written = 0;
        int is_written = 0;

        if (file != INVALID_HANDLE_VALUE) {
            is_written = WriteFile(file, bytes, (DWORD)size, &written, NULL) && written == size;
            CloseHandle(file);
        }
        if (is_written && extract_zip(zip, directory) && is_exe(exe)) {
            state = FT_UPDATE_READY;
        }
        DeleteFileW(zip);
        if (state != FT_UPDATE_READY) {
            remove_directory(directory);
        }
    }
    SDL_free(bytes);
    SDL_SetAtomicInt(&s_state, state);
    return 0;
}

#endif /* _WIN32 */

/** @brief Lance la vérification (voir ft_update.h). */
void ft_update_start_check(void)
{
#ifdef _WIN32
    SDL_Thread *thread;

    if (!SDL_CompareAndSwapAtomicInt(&s_state, FT_UPDATE_IDLE, FT_UPDATE_CHECKING)) {
        return;
    }
    remove_leftovers();
    thread = SDL_CreateThread(check_thread, "ft_update_check", NULL);
    if (thread == NULL) {
        SDL_SetAtomicInt(&s_state, FT_UPDATE_UP_TO_DATE);
        return;
    }
    SDL_DetachThread(thread);
#endif
}

/** @brief Télécharge et décompresse le zip de la version proposée (voir ft_update.h). */
void ft_update_start_download(void)
{
#ifdef _WIN32
    SDL_Thread *thread;

    if (!SDL_CompareAndSwapAtomicInt(&s_state, FT_UPDATE_AVAILABLE, FT_UPDATE_DOWNLOADING) &&
        !SDL_CompareAndSwapAtomicInt(&s_state, FT_UPDATE_FAILED, FT_UPDATE_DOWNLOADING)) {
        return;
    }
    thread = SDL_CreateThread(download_thread, "ft_update_download", NULL);
    if (thread == NULL) {
        SDL_SetAtomicInt(&s_state, FT_UPDATE_FAILED);
        return;
    }
    SDL_DetachThread(thread);
#endif
}

/** @brief Installe et lance la version prête (voir ft_update.h). */
int ft_update_install_on_exit(void)
{
#ifdef _WIN32
    wchar_t directory[MAX_PATH * 2];
    wchar_t current[MAX_PATH * 2];
    wchar_t pattern[MAX_PATH * 2];
    WIN32_FIND_DATAW found;
    HANDLE search;
    STARTUPINFOW startup;
    PROCESS_INFORMATION process;
    int is_exe_installed = 0;

    if (ft_update_state() != FT_UPDATE_READY || !beside_exe(STAGING_DIRECTORY, L"", directory, SDL_arraysize(directory)) ||
        !beside_exe(NULL, L"", current, SDL_arraysize(current)) ||
        swprintf(pattern, SDL_arraysize(pattern), L"%ls\\*", directory) < 0) {
        return 0;
    }
    search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        wchar_t staged[MAX_PATH * 2];
        wchar_t target[MAX_PATH * 2];
        wchar_t replaced[MAX_PATH * 2];
        size_t length = wcslen(found.cFileName);
        int is_main_exe = _wcsicmp(found.cFileName, ZIP_EXE_NAME) == 0;

        /* Le fichier de réglages du zip ne remplace pas celui du joueur. */
        if ((found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0 ||
            (length > 4 && _wcsicmp(found.cFileName + length - 4, L".ini") == 0)) {
            continue;
        }
        if (swprintf(staged, SDL_arraysize(staged), L"%ls\\%ls", directory, found.cFileName) < 0 ||
            !(is_main_exe ? wcscpy_s(target, SDL_arraysize(target), current) == 0
                          : beside_exe(found.cFileName, L"", target, SDL_arraysize(target))) ||
            swprintf(replaced, SDL_arraysize(replaced), L"%ls%ls", target, REPLACED_SUFFIX) < 0) {
            continue;
        }
        /* Windows n'écrase pas un exe ou une DLL qui tourne, mais il les laisse renommer. */
        if (GetFileAttributesW(target) != INVALID_FILE_ATTRIBUTES &&
            !MoveFileExW(target, replaced, MOVEFILE_REPLACE_EXISTING)) {
            continue;
        }
        if (!MoveFileExW(staged, target, MOVEFILE_REPLACE_EXISTING)) {
            MoveFileExW(replaced, target, MOVEFILE_REPLACE_EXISTING);
            continue;
        }
        is_exe_installed |= is_main_exe;
    } while (FindNextFileW(search, &found));
    FindClose(search);
    remove_directory(directory);
    if (!is_exe_installed) {
        return 0;
    }
    SDL_zero(startup);
    startup.cb = sizeof(startup);
    SDL_zero(process);
    if (!CreateProcessW(current, GetCommandLineW(), NULL, NULL, FALSE, 0, NULL, NULL, &startup, &process)) {
        return 0;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return 1;
#else
    return 0;
#endif
}
