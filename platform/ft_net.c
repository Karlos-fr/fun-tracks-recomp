/**
 * @file ft_net.c
 * @brief Réseau du jeu sur UDP par ENet (voir ft_net.h).
 *
 * Origine : FUN_WIN.EXE 0x00459E70-0x0045AE7C (directplay.c du decomp). DirectPlay est remplacé par
 * ENet (docs/NETWORK_PLAN.md) ; chaque fonction note ce que faisait la couche de 1997. Les routines
 * du jeu qui gardent les listes de joueurs et traduisent les résultats en codes du jeu (3000 à
 * 3250) restent dans platform/engine/directplay.c et appellent celles-ci.
 *
 * Topologie en étoile, comme le jeu de 1997 l'utilisait : l'hôte est relié à chaque invité ; un
 * invité ne voit que l'hôte (il ne parle qu'à lui). Les joueurs ont des identifiants : 1 pour
 * l'hôte, 2 et suivants pour les invités, donnés par l'hôte. Chaque paquet ENet commence par un
 * octet de genre : bonjour (nom du joueur), bienvenue (identifiant donné et nom de l'hôte), ou
 * message du jeu. Les paquets sont compressés (codeur d'intervalle d'ENet).
 *
 * L'état des voitures (message 5 du jeu, une voiture par message, à chaque image) part sur le
 * canal 1, sans garantie ; tout le reste, fiable et dans l'ordre, sur le canal 0. Pour Internet
 * (docs/NETWORK_PLAN.md, étape 4) :
 * - un message 5 qui porte un événement de partie (élimination, relance, départ) part avec
 *   garantie, toujours sur le canal 1 : il garde sa place parmi les autres états ;
 * - sur une liaison lente (aller-retour long ou pertes), l'état de chaque voiture part 30 fois par
 *   seconde au lieu de 60 : seul le plus récent de chaque voiture attend son tour ;
 * - un simulateur de liaison (retard et pertes, ft_net_set_link_simulation) sert aux essais.
 */
#include "platform/ft_net.h"

#include <enet/enet.h>
#include <SDL3/SDL.h>
#include <string.h>

/** Joueurs de la session au plus (l'hôte et ses invités). */
#define MAX_PEERS 8
/** Messages reçus gardés en attente au plus (une course à 8 voitures en reçoit 8 par image). */
#define QUEUE_SIZE 1024
/** Plus grand message du jeu, en octets. */
#define MAX_MESSAGE_BYTES 1024
/** Identifiant de l'hôte. */
#define HOST_PLAYER_ID 1u
/** Message du jeu envoyé sans garantie (état des voitures, FT_NET_MESSAGE_CAR_SYNC). */
#define UNRELIABLE_MESSAGE_TYPE 5
/** Canaux ENet : messages ordonnés et garantis, états des voitures. */
#define CHANNEL_ORDERED 0
#define CHANNEL_CARS 1
/** Voitures d'une course au plus (index d'un message 5). */
#define MAX_CARS 8
/** Liaison lente : aller-retour (ms) ou pertes (sur ENET_PEER_PACKET_LOSS_SCALE) au-delà. */
#define SLOW_LINK_ROUND_TRIP_MS 80u
#define SLOW_LINK_PACKET_LOSS (ENET_PEER_PACKET_LOSS_SCALE / 50u)
/** Intervalle d'envoi de l'état d'une voiture sur une liaison lente (30 par seconde), en ms. */
#define SLOW_LINK_INTERVAL_MS 33
/** Paquets retenus au plus par le simulateur de liaison. */
#define MAX_DELAYED_PACKETS 4096
/** Délai d'une connexion à l'hôte, en millisecondes. */
#define CONNECT_TIMEOUT_MS 4000
/** Message système de DirectPlay que le jeu classe (platform/engine/directplay.h) : session perdue. */
#define DPSYS_SESSIONLOST 49u
/** Parties trouvées gardées au plus par la découverte. */
#define MAX_FOUND_GAMES 8
/** Question de la découverte : ces quatre octets, puis FT_NET_PROTOCOL_VERSION. */
#define DISCOVERY_PROBE "FTNQ"
/** Réponse : ces quatre octets, version, joueurs, port (2 octets), session (4), nom de l'hôte. */
#define DISCOVERY_ANSWER "FTNR"
#define DISCOVERY_ANSWER_SIZE (12 + FT_NET_NAME_CAPACITY)
/** Intervalle des questions, et silence après lequel une partie est oubliée, en millisecondes. */
#define DISCOVERY_PROBE_INTERVAL_MS 1000
#define DISCOVERY_FORGET_MS 3500
/** Pause du fil du réseau entre deux passages, en millisecondes. */
#define SERVICE_INTERVAL_MS 2

/** Silence après lequel une liaison est perdue, en millisecondes (au moins, au plus) : un poste
 *  disparu (jeu fermé, réseau coupé) est remarqué en quelques secondes. */
#define LINK_TIMEOUT_MIN_MS 3000u
#define LINK_TIMEOUT_MAX_MS 8000u

/** Version de la recomp ; un invité d'une autre version est refusé. */
#ifndef FT_VERSION_STRING
#define FT_VERSION_STRING "?"
#endif
/** Raisons d'un refus de l'hôte, données à la déconnexion. */
#define REFUSAL_CLOSED 1u
#define REFUSAL_VERSION 2u

/** Genres de paquets ENet. */
enum NetPacketKind {
    PACKET_HELLO = 1,   /**< Invité vers hôte : son nom, puis la version de la recomp (HelloPacket). */
    PACKET_WELCOME = 2, /**< Hôte vers invité : identifiant donné, puis nom de l'hôte. */
    PACKET_GAME = 3     /**< Message du jeu. */
};

/** Un joueur distant. */
typedef struct NetPeer {
    ENetPeer *peer;                       /**< Liaison ENet ; NULL pour une place libre. */
    FtNetPlayerId id;                     /**< Identifiant du joueur. */
    char name[FT_NET_NAME_CAPACITY];      /**< Nom du joueur. */
    bool is_ready;                        /**< Bonjour reçu (hôte) ou bienvenue reçue (invité). */
} NetPeer;

/** Un message reçu en attente. */
typedef struct NetMessage {
    FtNetPlayerId source;                  /**< Émetteur ; 0 pour un message système. */
    size_t size;                           /**< Taille. */
    unsigned char data[MAX_MESSAGE_BYTES]; /**< Octets. */
} NetMessage;

static int s_is_initialized;
static ENetHost *s_enet_host;
static bool s_is_server;
static FtNetPlayerId s_local_id;
static char s_local_name[FT_NET_NAME_CAPACITY];
static NetPeer s_peers[MAX_PEERS];
static FtNetPlayerId s_next_guest_id;
static NetMessage s_queue[QUEUE_SIZE];
static int s_queue_head;
static int s_queue_count;
/** Session demandée avant que le jeu ouvre le réseau (salon, harnais). */
static FtNetSessionRequest s_request;
/** Raison de l'échec du dernier choix de session. */
static FtNetFailure s_last_failure;

/** Bonjour d'un invité. */
typedef struct HelloPacket {
    char name[FT_NET_NAME_CAPACITY]; /**< Nom du joueur. */
    char version[16];                /**< Version de la recomp (FT_VERSION_STRING). */
    unsigned char protocol;          /**< FT_NET_PROTOCOL_VERSION. */
} HelloPacket;

/**
 * Début d'un message 5 du jeu (FtNetCarSyncPacket de game/application/multiplayer_sync.h) : ce que
 * le transport en lit pour choisir son envoi.
 */
typedef struct CarSyncHead {
    int32_t message_type;       /**< UNRELIABLE_MESSAGE_TYPE. */
    int16_t entry_index;        /**< Voiture. */
    int16_t network_event;      /**< Événement de la voiture ; 0 : rien. */
    int16_t pending_event_code; /**< Événement de la partie ; 0 : rien. */
} CarSyncHead;

/** Un paquet retenu par le simulateur de liaison. */
typedef struct DelayedPacket {
    ENetPeer *peer;     /**< Destinataire. */
    ENetPacket *packet; /**< Paquet. */
    enet_uint8 channel; /**< Canal. */
    uint64_t due_ms;    /**< Instant de l'envoi. */
} DelayedPacket;

/** Simulateur de liaison : retard ajouté à chaque paquet envoyé (ms), pertes (pour cent). */
static int s_link_delay_ms;
static int s_link_loss_percent;
static DelayedPacket s_delayed[MAX_DELAYED_PACKETS];
static int s_delayed_head;
static int s_delayed_count;
/** Liaison lente : dernier état de chaque voiture en attente, par joueur, et dernier envoi. */
static ENetPacket *s_waiting_cars[MAX_PEERS][MAX_CARS];
static uint64_t s_last_cars_send_ms;

/** Une partie trouvée par la découverte. */
typedef struct FoundGame {
    uint32_t session;   /**< Numéro tiré par l'hôte : la même partie, vue par deux chemins. */
    uint64_t seen_ms;   /**< Dernière réponse. */
    FtNetFoundGame game; /**< Ce qu'en voit le salon. */
} FoundGame;

/** Hôte : partie ouverte aux nouveaux joueurs, port et numéro de la session, socket des réponses à
 *  la découverte. */
static bool s_is_session_open;
static uint16_t s_session_port;
static uint32_t s_session_number;
static ENetSocket s_responder = ENET_SOCKET_NULL;
/** Salon : socket des questions, port cherché, dernière question, parties trouvées. */
static ENetSocket s_finder = ENET_SOCKET_NULL;
static uint16_t s_finder_port;
static uint64_t s_last_probe_ms;
static FoundGame s_found[MAX_FOUND_GAMES];
static int s_found_count;
/**
 * Fil du réseau : DirectPlay faisait vivre ses liaisons sur ses propres fils ; ici, un fil fait
 * tourner ENet pendant que le jeu charge un circuit ou des menus (plusieurs secondes sans image),
 * sans quoi l'autre bout croirait la liaison perdue. Le verrou protège ENet et la file des messages
 * reçus : chaque fonction publique le prend, le fil aussi.
 */
static SDL_Thread *s_thread;
static SDL_Mutex *s_lock;
static SDL_AtomicInt s_is_thread_running;

/**
 * @brief Met des capacités à zéro : une liaison sans débit ni délai connus.
 * @param caps Capacités, ou NULL.
 */
static void clear_caps(FtNetCaps *caps)
{
    if (caps != NULL) {
        memset(caps, 0, sizeof(*caps));
    }
}

/**
 * @brief Prépare ENet au premier usage.
 * @return 1 si ENet est prêt, 0 sinon.
 */
static int ensure_initialized(void)
{
    if (!s_is_initialized) {
        if (enet_initialize() != 0) {
            return 0;
        }
        s_lock = SDL_CreateMutex();
        if (s_lock == NULL) {
            enet_deinitialize();
            return 0;
        }
        s_is_initialized = 1;
    }
    return 1;
}

/** @brief Prend le verrou du réseau (rien avant le premier usage d'ENet). */
static void lock(void)
{
    if (s_lock != NULL) {
        SDL_LockMutex(s_lock);
    }
}

/** @brief Rend le verrou du réseau. */
static void unlock(void)
{
    if (s_lock != NULL) {
        SDL_UnlockMutex(s_lock);
    }
}

/**
 * @brief Ajoute un message à la file d'attente (le plus ancien est perdu si elle est pleine).
 * @param source Émetteur, 0 pour un message système.
 * @param data Octets.
 * @param size Taille.
 */
static void push_message(FtNetPlayerId source, const void *data, size_t size)
{
    NetMessage *message;

    if (size > MAX_MESSAGE_BYTES) {
        return;
    }
    if (s_queue_count == QUEUE_SIZE) {
        s_queue_head = (s_queue_head + 1) % QUEUE_SIZE;
        --s_queue_count;
    }
    message = &s_queue[(s_queue_head + s_queue_count) % QUEUE_SIZE];
    message->source = source;
    message->size = size;
    memcpy(message->data, data, size);
    ++s_queue_count;
}

/**
 * @brief Joueur distant d'une liaison ENet.
 * @param peer Liaison.
 * @return Le joueur, ou NULL.
 */
static NetPeer *find_peer(const ENetPeer *peer)
{
    int index;

    for (index = 0; index < MAX_PEERS; ++index) {
        if (s_peers[index].peer == peer) {
            return &s_peers[index];
        }
    }
    return NULL;
}

/**
 * @brief Joueur distant prêt, d'après son identifiant.
 * @param id Identifiant.
 * @return Le joueur, ou NULL.
 */
static NetPeer *find_player(FtNetPlayerId id)
{
    int index;

    for (index = 0; index < MAX_PEERS; ++index) {
        if (s_peers[index].peer != NULL && s_peers[index].is_ready && s_peers[index].id == id) {
            return &s_peers[index];
        }
    }
    return NULL;
}

/**
 * @brief Fabrique un paquet : l'octet de genre, puis les octets donnés.
 * @param kind Genre (NetPacketKind).
 * @param data Octets qui suivent le genre.
 * @param size Leur taille.
 * @param is_reliable Vrai pour un envoi garanti.
 * @return Le paquet, ou NULL.
 */
static ENetPacket *make_packet(unsigned char kind, const void *data, size_t size, bool is_reliable)
{
    ENetPacket *packet = enet_packet_create(NULL, size + 1, is_reliable ? ENET_PACKET_FLAG_RELIABLE : 0);

    if (packet != NULL) {
        packet->data[0] = kind;
        if (size > 0) {
            memcpy(packet->data + 1, data, size);
        }
    }
    return packet;
}

/**
 * @brief Remet un paquet à ENet, ou au simulateur de liaison s'il est réglé (un paquet sans garantie
 *        peut s'y perdre ; tous attendent le retard donné).
 * @param peer Destinataire.
 * @param channel Canal.
 * @param packet Paquet, confié.
 * @return 1 si le paquet est parti (ou retenu), 0 sinon.
 */
static int deliver(ENetPeer *peer, enet_uint8 channel, ENetPacket *packet)
{
    if ((packet->flags & ENET_PACKET_FLAG_RELIABLE) == 0 && s_link_loss_percent > 0 &&
        (int)SDL_rand(100) < s_link_loss_percent) {
        enet_packet_destroy(packet);
        return 1;
    }
    if (s_link_delay_ms > 0) {
        DelayedPacket *delayed;

        if (s_delayed_count == MAX_DELAYED_PACKETS) {
            enet_packet_destroy(packet);
            return 0;
        }
        delayed = &s_delayed[(s_delayed_head + s_delayed_count) % MAX_DELAYED_PACKETS];
        delayed->peer = peer;
        delayed->packet = packet;
        delayed->channel = channel;
        delayed->due_ms = SDL_GetTicks() + (uint64_t)s_link_delay_ms;
        ++s_delayed_count;
        return 1;
    }
    if (enet_peer_send(peer, channel, packet) != 0) {
        enet_packet_destroy(packet);
        return 0;
    }
    return 1;
}

/**
 * @brief Envoie un paquet d'un genre donné à une liaison, sur le canal des messages ordonnés ou
 *        sur celui des voitures.
 * @param peer Liaison.
 * @param kind Genre (NetPacketKind).
 * @param data Octets qui suivent le genre.
 * @param size Leur taille.
 * @param is_reliable Vrai pour un envoi garanti et ordonné (canal 0), faux sinon (canal 1).
 * @return 1 si le paquet est parti, 0 sinon.
 */
static int send_packet(ENetPeer *peer, unsigned char kind, const void *data, size_t size, bool is_reliable)
{
    ENetPacket *packet = make_packet(kind, data, size, is_reliable);

    return packet != NULL && deliver(peer, is_reliable ? CHANNEL_ORDERED : CHANNEL_CARS, packet);
}

/**
 * @brief Recopie un nom reçu, borné à sa place et terminé.
 * @param destination Nom de destination (FT_NET_NAME_CAPACITY octets).
 * @param source Octets reçus.
 * @param size Nombre d'octets reçus.
 */
static void copy_received_name(char *destination, const unsigned char *source, size_t size)
{
    size_t length = SDL_min(size, (size_t)FT_NET_NAME_CAPACITY - 1);

    SDL_memcpy(destination, source, length);
    destination[length] = '\0';
}

/**
 * @brief Traite un paquet reçu d'une liaison.
 * @param peer Liaison.
 * @param packet Paquet.
 */
static void handle_packet(ENetPeer *peer, const ENetPacket *packet)
{
    NetPeer *entry = find_peer(peer);
    unsigned char welcome[4 + FT_NET_NAME_CAPACITY];

    if (entry == NULL || packet->dataLength < 1) {
        return;
    }
    switch (packet->data[0]) {
    case PACKET_HELLO:
        /* Hôte : l'invité se présente ; il reçoit son identifiant et le nom de l'hôte, ou un refus
         * s'il n'a pas la même version. */
        if (s_is_server && !entry->is_ready) {
            HelloPacket hello;

            SDL_zero(hello);
            SDL_memcpy(&hello, packet->data + 1, SDL_min(packet->dataLength - 1, sizeof(hello)));
            hello.version[sizeof(hello.version) - 1] = '\0';
            if (hello.protocol != FT_NET_PROTOCOL_VERSION || SDL_strcmp(hello.version, FT_VERSION_STRING) != 0) {
                enet_peer_disconnect(peer, REFUSAL_VERSION);
                break;
            }
            copy_received_name(entry->name, (const unsigned char *)hello.name, sizeof(hello.name));
            entry->is_ready = true;
            SDL_memcpy(welcome, &entry->id, 4);
            SDL_memset(welcome + 4, 0, FT_NET_NAME_CAPACITY);
            SDL_strlcpy((char *)welcome + 4, s_local_name, FT_NET_NAME_CAPACITY);
            send_packet(peer, PACKET_WELCOME, welcome, sizeof(welcome), true);
        }
        break;
    case PACKET_WELCOME:
        /* Invité : l'hôte donne l'identifiant local et son nom. */
        if (!s_is_server && packet->dataLength >= 5) {
            SDL_memcpy(&s_local_id, packet->data + 1, 4);
            entry->id = HOST_PLAYER_ID;
            copy_received_name(entry->name, packet->data + 5, packet->dataLength - 5);
            entry->is_ready = true;
        }
        break;
    case PACKET_GAME:
        if (entry->is_ready) {
            push_message(entry->id, packet->data + 1, packet->dataLength - 1);
        }
        break;
    default:
        break;
    }
}

static void answer_probes(void);
static NetPeer *find_peer(const ENetPeer *peer);

/**
 * @brief Aller-retour d'une liaison : celui mesuré par ENet, plus le retard du simulateur à l'aller
 *        et au retour (ENet le mesure avec ses propres accusés, qui ne passent pas par le
 *        simulateur ; l'autre poste est supposé réglé de même).
 * @param peer Liaison.
 * @return Aller-retour en millisecondes.
 */
static enet_uint32 round_trip_of(const ENetPeer *peer)
{
    return peer->roundTripTime + 2u * (enet_uint32)s_link_delay_ms;
}

/** @brief Simulateur de liaison : remet à ENet les paquets dont le retard est écoulé. */
static void send_due_packets(void)
{
    uint64_t now = SDL_GetTicks();

    while (s_delayed_count > 0 && s_delayed[s_delayed_head].due_ms <= now) {
        DelayedPacket *delayed = &s_delayed[s_delayed_head];

        /* Un joueur parti entre-temps ne reçoit plus rien. */
        if (find_peer(delayed->peer) == NULL || enet_peer_send(delayed->peer, delayed->channel, delayed->packet) != 0) {
            enet_packet_destroy(delayed->packet);
        }
        s_delayed_head = (s_delayed_head + 1) % MAX_DELAYED_PACKETS;
        --s_delayed_count;
    }
}

/**
 * @brief Liaison lente : envoie l'état en attente d'une voiture, s'il y en a un.
 * @param slot Place du joueur dans s_peers.
 * @param car Voiture.
 */
static void send_waiting_car(int slot, int car)
{
    ENetPacket *packet = s_waiting_cars[slot][car];

    if (packet != NULL) {
        s_waiting_cars[slot][car] = NULL;
        if (s_peers[slot].peer != NULL) {
            deliver(s_peers[slot].peer, CHANNEL_CARS, packet);
        } else {
            enet_packet_destroy(packet);
        }
    }
}

/** @brief Liaison lente : envoie 30 fois par seconde le dernier état de chaque voiture. */
static void send_waiting_cars(void)
{
    uint64_t now = SDL_GetTicks();
    int slot;
    int car;

    if (now - s_last_cars_send_ms < SLOW_LINK_INTERVAL_MS) {
        return;
    }
    s_last_cars_send_ms = now;
    for (slot = 0; slot < MAX_PEERS; ++slot) {
        for (car = 0; car < MAX_CARS; ++car) {
            send_waiting_car(slot, car);
        }
    }
}

/** @brief Oublie les paquets retenus et en attente (session fermée). */
static void discard_waiting_packets(void)
{
    int slot;
    int car;

    while (s_delayed_count > 0) {
        enet_packet_destroy(s_delayed[s_delayed_head].packet);
        s_delayed_head = (s_delayed_head + 1) % MAX_DELAYED_PACKETS;
        --s_delayed_count;
    }
    for (slot = 0; slot < MAX_PEERS; ++slot) {
        for (car = 0; car < MAX_CARS; ++car) {
            if (s_waiting_cars[slot][car] != NULL) {
                enet_packet_destroy(s_waiting_cars[slot][car]);
                s_waiting_cars[slot][car] = NULL;
            }
        }
    }
}

/**
 * @brief Traite les événements ENet en attente.
 * @param timeout_ms Attente du premier événement, en millisecondes (0 : aucune).
 */
static void pump(uint32_t timeout_ms)
{
    ENetEvent event;

    if (s_enet_host == NULL) {
        return;
    }
    if (s_responder != ENET_SOCKET_NULL) {
        answer_probes();
    }
    send_waiting_cars();
    send_due_packets();
    while (enet_host_service(s_enet_host, &event, timeout_ms) > 0) {
        timeout_ms = 0;
        switch (event.type) {
        case ENET_EVENT_TYPE_CONNECT:
            if (s_is_server) {
                int index;

                for (index = 0; index < MAX_PEERS && s_peers[index].peer != NULL; ++index) {
                }
                if (index < MAX_PEERS && s_is_session_open) {
                    SDL_zero(s_peers[index]);
                    enet_peer_timeout(event.peer, 0, LINK_TIMEOUT_MIN_MS, LINK_TIMEOUT_MAX_MS);
                    s_peers[index].peer = event.peer;
                    s_peers[index].id = s_next_guest_id++;
                } else {
                    enet_peer_disconnect(event.peer, REFUSAL_CLOSED);
                }
            }
            break;
        case ENET_EVENT_TYPE_RECEIVE:
            handle_packet(event.peer, event.packet);
            enet_packet_destroy(event.packet);
            break;
        case ENET_EVENT_TYPE_DISCONNECT: {
            NetPeer *entry = find_peer(event.peer);

            if (entry != NULL) {
                entry->peer = NULL;
                entry->is_ready = false;
            }
            /* Invité : l'hôte parti, la session est perdue (DPSYS_SESSIONLOST). */
            if (!s_is_server) {
                uint32_t lost = DPSYS_SESSIONLOST;

                push_message(0, &lost, sizeof(lost));
            }
            break;
        }
        default:
            break;
        }
    }
}

/**
 * @brief Fil du réseau : fait tourner ENet jusqu'à son arrêt.
 * @param data Inutilisé.
 * @return 0.
 */
static int SDLCALL service_thread(void *data)
{
    (void)data;
    while (SDL_GetAtomicInt(&s_is_thread_running)) {
        lock();
        pump(0);
        unlock();
        SDL_Delay(SERVICE_INTERVAL_MS);
    }
    return 0;
}

/** @brief Lance le fil du réseau (session ouverte). */
static void start_service_thread(void)
{
    SDL_SetAtomicInt(&s_is_thread_running, 1);
    s_thread = SDL_CreateThread(service_thread, "ft_net", NULL);
}

/** @brief Arrête le fil du réseau ; à appeler sans tenir le verrou, que le fil attend peut-être. */
static void stop_service_thread(void)
{
    if (s_thread != NULL) {
        SDL_SetAtomicInt(&s_is_thread_running, 0);
        SDL_WaitThread(s_thread, NULL);
        s_thread = NULL;
    }
}

/**
 * @brief Ferme une socket de la découverte, si elle est ouverte.
 * @param socket Socket, remise à ENET_SOCKET_NULL.
 */
static void close_socket(ENetSocket *socket)
{
    if (*socket != ENET_SOCKET_NULL) {
        enet_socket_destroy(*socket);
        *socket = ENET_SOCKET_NULL;
    }
}

/**
 * @brief Ouvre une socket UDP sans attente pour la découverte.
 * @param port Port d'écoute, 0 pour un port libre quelconque.
 * @param is_broadcast Non nul : elle peut envoyer à tout le réseau local.
 * @return La socket, ou ENET_SOCKET_NULL.
 */
static ENetSocket open_discovery_socket(uint16_t port, int is_broadcast)
{
    ENetSocket socket = enet_socket_create(ENET_SOCKET_TYPE_DATAGRAM);
    ENetAddress address;

    if (socket == ENET_SOCKET_NULL) {
        return ENET_SOCKET_NULL;
    }
    address.host = ENET_HOST_ANY;
    address.port = port;
    enet_socket_set_option(socket, ENET_SOCKOPT_NONBLOCK, 1);
    if (is_broadcast) {
        enet_socket_set_option(socket, ENET_SOCKOPT_BROADCAST, 1);
    }
    if (enet_socket_bind(socket, &address) != 0) {
        enet_socket_destroy(socket);
        return ENET_SOCKET_NULL;
    }
    return socket;
}

/**
 * @brief Hôte : écoute les questions de la découverte (un second hôte sur le même poste n'est
 *        simplement pas trouvé : le port est déjà pris).
 * @param port Port de la découverte.
 */
static void open_responder(uint16_t port)
{
    close_socket(&s_responder);
    s_responder = open_discovery_socket(port, 0);
}

/** @brief Hôte : répond à chaque question de la découverte reçue (nom, joueurs, port). */
static void answer_probes(void)
{
    unsigned char probe[16];
    unsigned char answer[DISCOVERY_ANSWER_SIZE];
    ENetAddress sender;
    ENetBuffer buffer;
    int player_count = 1;
    int index;

    for (index = 0; index < MAX_PEERS; ++index) {
        player_count += s_peers[index].peer != NULL && s_peers[index].is_ready;
    }
    for (;;) {
        buffer.data = probe;
        buffer.dataLength = sizeof(probe);
        if (enet_socket_receive(s_responder, &sender, &buffer, 1) <= 0) {
            return;
        }
        /* Une partie fermée (course lancée) ne se montre plus. */
        if (SDL_memcmp(probe, DISCOVERY_PROBE, 4) != 0 || !s_is_session_open) {
            continue;
        }
        SDL_zeroa(answer);
        SDL_memcpy(answer, DISCOVERY_ANSWER, 4);
        answer[4] = FT_NET_PROTOCOL_VERSION;
        answer[5] = (unsigned char)player_count;
        answer[6] = (unsigned char)(s_session_port & 0xFF);
        answer[7] = (unsigned char)(s_session_port >> 8);
        SDL_memcpy(answer + 8, &s_session_number, 4);
        SDL_strlcpy((char *)answer + 12, s_local_name, FT_NET_NAME_CAPACITY);
        buffer.data = answer;
        buffer.dataLength = sizeof(answer);
        enet_socket_send(s_responder, &sender, &buffer, 1);
    }
}

/**
 * @brief Envoie la question de la découverte à une adresse.
 * @param host Adresse (ENET_HOST_BROADCAST : tout le réseau local).
 */
static void send_probe(enet_uint32 host)
{
    unsigned char probe[5];
    ENetAddress address;
    ENetBuffer buffer;

    SDL_memcpy(probe, DISCOVERY_PROBE, 4);
    probe[4] = FT_NET_PROTOCOL_VERSION;
    address.host = host;
    address.port = (uint16_t)(s_finder_port + 1);
    buffer.data = probe;
    buffer.dataLength = sizeof(probe);
    enet_socket_send(s_finder, &address, &buffer, 1);
}

/** @brief Cherche les parties du réseau local (voir ft_net.h). */
void ft_net_discovery_start(unsigned short port)
{
    ft_net_discovery_stop();
    if (!ensure_initialized()) {
        return;
    }
    lock();
    s_finder_port = port != 0 ? port : FT_NET_DEFAULT_PORT;
    s_finder = open_discovery_socket(0, 1);
    s_last_probe_ms = 0;
    unlock();
}

/** @brief Arrête la recherche des parties (voir ft_net.h). */
void ft_net_discovery_stop(void)
{
    lock();
    close_socket(&s_finder);
    s_found_count = 0;
    unlock();
}

/** @brief Parties trouvées sur le réseau local (voir ft_net.h). */
int ft_net_discovery_poll(FtNetFoundGame *games, int capacity)
{
    unsigned char answer[DISCOVERY_ANSWER_SIZE];
    uint64_t now = SDL_GetTicks();
    ENetAddress sender;
    ENetBuffer buffer;
    int index;

    lock();
    if (s_finder == ENET_SOCKET_NULL) {
        unlock();
        return 0;
    }
    if (s_last_probe_ms == 0 || now - s_last_probe_ms >= DISCOVERY_PROBE_INTERVAL_MS) {
        s_last_probe_ms = now;
        send_probe(ENET_HOST_BROADCAST);
        /* Le même poste (deux exemplaires du jeu) : la diffusion n'y revient pas toujours. */
        send_probe(ENET_HOST_TO_NET_32(0x7F000001u));
    }
    for (;;) {
        FoundGame *found = NULL;
        uint32_t session;

        buffer.data = answer;
        buffer.dataLength = sizeof(answer);
        if (enet_socket_receive(s_finder, &sender, &buffer, 1) < (int)sizeof(answer)) {
            break;
        }
        if (SDL_memcmp(answer, DISCOVERY_ANSWER, 4) != 0 || answer[4] != FT_NET_PROTOCOL_VERSION) {
            continue;
        }
        /* Une partie déjà vue est rafraîchie ; une nouvelle prend une place libre. Sur le même
         * poste, la réponse arrive par la diffusion et par 127.0.0.1 : la première adresse reste. */
        SDL_memcpy(&session, answer + 8, 4);
        for (index = 0; index < s_found_count && found == NULL; ++index) {
            if (s_found[index].session == session) {
                found = &s_found[index];
            }
        }
        if (found == NULL && s_found_count < MAX_FOUND_GAMES) {
            found = &s_found[s_found_count++];
            found->session = session;
            enet_address_get_host_ip(&sender, found->game.address, sizeof(found->game.address));
        }
        if (found != NULL) {
            found->seen_ms = now;
            found->game.port = (unsigned short)(answer[6] | answer[7] << 8);
            found->game.player_count = answer[5];
            copy_received_name(found->game.host_name, answer + 12, FT_NET_NAME_CAPACITY);
        }
    }
    /* Une partie qui ne répond plus est oubliée. */
    for (index = 0; index < s_found_count;) {
        if (now - s_found[index].seen_ms > DISCOVERY_FORGET_MS) {
            s_found[index] = s_found[--s_found_count];
        } else {
            ++index;
        }
    }
    for (index = 0; index < s_found_count && index < capacity; ++index) {
        games[index] = s_found[index].game;
    }
    unlock();
    return index;
}

/** @brief Ferme la liaison et vide l'état du réseau (verrou tenu, fil du réseau arrêté). */
static void close_host(void)
{
    int index;

    discard_waiting_packets();
    if (s_enet_host != NULL) {
        for (index = 0; index < MAX_PEERS; ++index) {
            if (s_peers[index].peer != NULL) {
                enet_peer_disconnect_now(s_peers[index].peer, 0);
            }
        }
        enet_host_flush(s_enet_host);
        enet_host_destroy(s_enet_host);
        s_enet_host = NULL;
    }
    close_socket(&s_responder);
    SDL_zeroa(s_peers);
    s_queue_head = 0;
    s_queue_count = 0;
    s_local_id = 0;
}

/**
 * @brief Crée une session dont ce poste est l'hôte.
 * @param port Port d'écoute.
 * @return 1 si la session est créée, 0 sinon.
 */
static int open_host(uint16_t port)
{
    ENetAddress address;

    address.host = ENET_HOST_ANY;
    address.port = port;
    s_enet_host = enet_host_create(&address, MAX_PEERS - 1, 2, 0, 0);
    if (s_enet_host == NULL) {
        return 0;
    }
    enet_host_compress_with_range_coder(s_enet_host);
    s_is_server = true;
    s_local_id = HOST_PLAYER_ID;
    s_next_guest_id = HOST_PLAYER_ID + 1;
    s_is_session_open = true;
    s_session_port = port;
    s_session_number = SDL_rand_bits();
    open_responder((uint16_t)(port + 1));
    return 1;
}

/**
 * @brief Rejoint la session d'un hôte : connexion, bonjour, attente de la bienvenue.
 * @param host_name Adresse ou nom de l'hôte.
 * @param port Port de l'hôte.
 * @return 1 si la session est rejointe, 0 sinon.
 */
static int open_guest(const char *host_name, uint16_t port)
{
    ENetAddress address;
    ENetPeer *peer;
    uint64_t start;
    HelloPacket hello;

    s_last_failure = FT_NET_FAILURE_NOT_FOUND;
    if (enet_address_set_host(&address, host_name) != 0) {
        return 0;
    }
    address.port = port;
    s_enet_host = enet_host_create(NULL, 1, 2, 0, 0);
    if (s_enet_host == NULL) {
        return 0;
    }
    enet_host_compress_with_range_coder(s_enet_host);
    s_is_server = false;
    peer = enet_host_connect(s_enet_host, &address, 2, 0);
    if (peer == NULL) {
        close_host();
        return 0;
    }
    SDL_zero(s_peers[0]);
    enet_peer_timeout(peer, 0, LINK_TIMEOUT_MIN_MS, LINK_TIMEOUT_MAX_MS);
    s_peers[0].peer = peer;
    start = SDL_GetTicks();
    /* Connexion, puis bonjour et bienvenue. */
    while (SDL_GetTicks() - start < CONNECT_TIMEOUT_MS) {
        ENetEvent event;

        send_due_packets();
        if (enet_host_service(s_enet_host, &event, 10) > 0) {
            if (event.type == ENET_EVENT_TYPE_CONNECT) {
                SDL_zero(hello);
                SDL_strlcpy(hello.name, s_local_name, sizeof(hello.name));
                SDL_strlcpy(hello.version, FT_VERSION_STRING, sizeof(hello.version));
                hello.protocol = FT_NET_PROTOCOL_VERSION;
                send_packet(peer, PACKET_HELLO, &hello, sizeof(hello), true);
            } else if (event.type == ENET_EVENT_TYPE_RECEIVE) {
                handle_packet(event.peer, event.packet);
                enet_packet_destroy(event.packet);
                if (s_peers[0].is_ready) {
                    s_last_failure = FT_NET_FAILURE_NONE;
                    return 1;
                }
            } else if (event.type == ENET_EVENT_TYPE_DISCONNECT) {
                /* Refus de l'hôte, avec sa raison. */
                s_last_failure = event.data == REFUSAL_VERSION ? FT_NET_FAILURE_VERSION : FT_NET_FAILURE_CLOSED;
                break;
            }
        }
    }
    close_host();
    return 0;
}

/** @brief Fait tourner le réseau sans attendre (voir ft_net.h). */
void ft_net_service(void)
{
    lock();
    pump(0);
    unlock();
}

/** @brief Pose la session à ouvrir au prochain choix du jeu (voir ft_net.h). */
void ft_net_set_session_request(const FtNetSessionRequest *request)
{
    if (request != NULL) {
        s_request = *request;
    } else {
        SDL_zero(s_request);
    }
}

/** @brief Ouvre ou ferme la partie aux nouveaux joueurs (voir ft_net.h). */
void ft_net_set_session_open(int is_open)
{
    lock();
    s_is_session_open = is_open != 0;
    unlock();
}

/** @brief Règle le simulateur de liaison (voir ft_net.h). */
void ft_net_set_link_simulation(int delay_ms, int loss_percent)
{
    lock();
    s_link_delay_ms = delay_ms > 0 ? delay_ms : 0;
    s_link_loss_percent = loss_percent > 0 ? SDL_min(loss_percent, 100) : 0;
    unlock();
}

/** @brief Qualité de la liaison la plus faible (voir ft_net.h). */
int ft_net_get_link_quality(int *round_trip_ms, int *loss_percent)
{
    int index;
    int is_linked = 0;

    *round_trip_ms = 0;
    *loss_percent = 0;
    lock();
    for (index = 0; index < MAX_PEERS; ++index) {
        const ENetPeer *peer = s_peers[index].peer;

        if (peer != NULL && s_peers[index].is_ready) {
            is_linked = 1;
            *round_trip_ms = SDL_max(*round_trip_ms, (int)round_trip_of(peer));
            *loss_percent = SDL_max(*loss_percent, (int)(peer->packetLoss * 100u / ENET_PEER_PACKET_LOSS_SCALE));
        }
    }
    unlock();
    return is_linked;
}

/** @brief Raison de l'échec du dernier choix de session (voir ft_net.h). */
FtNetFailure ft_net_last_failure(void)
{
    return s_last_failure;
}

/** @brief Dit si une session est demandée (voir ft_net.h). */
int ft_net_has_session_request(void)
{
    return s_request.kind != FT_NET_REQUEST_NONE;
}

/*
 * En 1997, InitializeDirectPlayStateAndOpenConfigurationDialog (0x00459E70) ouvrait le dialogue
 * 102 des ressources par DialogBoxParamA ; ces routines, retirées, le faisaient vivre :
 * Origine : 0x0045A4F0 DirectPlayConfigurationDialogProcedure (procédure du dialogue).
 * Origine : 0x0045A7B0 EnumerateDirectPlayProviders : à l'ouverture, DirectPlayEnumerateA.
 * Origine : 0x0045A8D0 EnumerateDirectPlayProviderCallback : seuls les fournisseurs dont le GUID
 *   commence par 0x685BC400 entraient dans la liste 1003, avec leur GUID dans un bloc GlobalAlloc.
 * Origine : 0x0045A840 ReleaseDirectPlayDialogComboItemMemory : blocs libérés à la fermeture.
 * Origine : 0x0045A820 SetDialogControlEnabled : EnableWindow d'un bouton du dialogue.
 * Origine : 0x0045A960 CreateDirectPlay2AInterface : DirectPlayCreate du fournisseur choisi, puis
 *   QueryInterface vers IDirectPlay2A.
 * Origine : 0x0045AC80 EnumerateAvailableDirectPlaySessions : « Chercher » (1008), EnumSessions
 *   des sessions de l'application dans la liste 1004.
 * Origine : 0x0045AD70 EnumerateDirectPlaySessionCallback : nom et GUID d'instance de chaque
 *   session ajoutés à la liste 1004.
 * Origine : 0x0045A9D0 JoinSelectedDirectPlaySession : « Rejoindre » (1007), Open de la session
 *   choisie, puis CreatePlayer du joueur local au nom saisi en 1005.
 * Origine : 0x0045AB00 CreateDirectPlaySessionAndLocalPlayer : « Créer » (1009), Open d'une
 *   session de 23 joueurs au nom saisi en 1006 (drapeaux 0x44), puis CreatePlayer.
 * « Sans réseau » (1002) fermait le dialogue sans session.
 * Recomp : le salon des menus (ou le harnais) a posé une demande ; elle est exécutée ici, puis
 * effacée.
 */
/**
 * @brief Exécute la demande de session posée par le salon des menus (ou le harnais), puis l'efface
 *        (voir ft_net.h).
 */
FtNetSessionChoice ft_net_choose_session(const FtNetApplicationId *application_id,
                                         FtNetPlayerId *local_player_id)
{
    FtNetSessionRequest request;
    FtNetSessionChoice choice = FT_NET_CHOICE_NONE;
    uint16_t port;

    (void)application_id;
    request = s_request;
    SDL_zero(s_request);
    s_last_failure = FT_NET_FAILURE_NONE;
    ft_net_close_session(0);
    if (request.kind == FT_NET_REQUEST_NONE || !ensure_initialized()) {
        return FT_NET_CHOICE_NONE;
    }
    port = request.port != 0 ? request.port : FT_NET_DEFAULT_PORT;
    SDL_strlcpy(s_local_name, request.player_name[0] != '\0' ? request.player_name : "PLAYER",
                sizeof(s_local_name));
    lock();
    if (request.kind == FT_NET_REQUEST_HOST) {
        if (open_host(port)) {
            choice = FT_NET_CHOICE_HOST;
        } else {
            s_last_failure = FT_NET_FAILURE_PORT_BUSY;
        }
    } else if (request.kind == FT_NET_REQUEST_JOIN && open_guest(request.address, port)) {
        choice = FT_NET_CHOICE_JOIN;
    }
    if (choice != FT_NET_CHOICE_NONE) {
        *local_player_id = s_local_id;
        start_service_thread();
    }
    unlock();
    return choice;
}

/*
 * Origine : 0x0045A740 ShutdownDirectPlayInterfaceForActiveNetworkMode (retirée ; même travail
 * dans ShutdownDirectPlaySession, 0x00459F40) : DestroyPlayer du joueur local, puis Close et
 * Release de l'interface IDirectPlay2A.
 */
/** @brief Quitte la session (en 1997 : DestroyPlayer, Close et Release de IDirectPlay2A) (voir ft_net.h). */
void ft_net_close_session(FtNetPlayerId local_player_id)
{
    (void)local_player_id;
    stop_service_thread();
    lock();
    close_host();
    unlock();
}

/*
 * En 1997 (0x00459FB0 RefreshDirectPlayPlayerList) : EnumPlayers de la session courante
 * (drapeaux 0x10 : joueurs distants), rappel 0x0045AE00 par joueur avec son DPNAME. Ici : les
 * invités connectés pour l'hôte, l'hôte pour un invité.
 */
/** @brief Joueurs distants : les invités connectés pour l'hôte, l'hôte pour un invité (voir ft_net.h). */
FtNetResult ft_net_enumerate_players(FtNetPlayerFn callback, void *context)
{
    int index;

    lock();
    pump(0);
    for (index = 0; index < MAX_PEERS; ++index) {
        if (s_peers[index].peer != NULL && s_peers[index].is_ready &&
            !callback(s_peers[index].id, s_peers[index].name, context)) {
            break;
        }
    }
    unlock();
    return FT_NET_OK;
}

/* En 1997 (0x00459FB0) : GetCaps sur une DPCAPS de 40 octets. */
/** @brief Capacités de la session (en 1997 : GetCaps sur une DPCAPS de 40 octets) (voir ft_net.h). */
FtNetResult ft_net_get_session_caps(FtNetCaps *caps)
{
    clear_caps(caps);
    if (caps != NULL) {
        lock();
        caps->is_host = s_is_server && s_enet_host != NULL;
        caps->max_buffer_size = MAX_MESSAGE_BYTES;
        unlock();
    }
    return FT_NET_OK;
}

/* En 1997 (0x00459FB0) : GetPlayerCaps du joueur sur une DPCAPS de 40 octets. */
/** @brief Capacités d'un joueur (en 1997 : GetPlayerCaps sur une DPCAPS de 40 octets) (voir ft_net.h). */
FtNetResult ft_net_get_player_caps(FtNetPlayerId player_id, FtNetCaps *caps)
{
    NetPeer *entry;

    clear_caps(caps);
    lock();
    entry = find_player(player_id);
    if (entry != NULL && caps != NULL) {
        caps->is_host = player_id == HOST_PLAYER_ID;
        caps->max_buffer_size = MAX_MESSAGE_BYTES;
        caps->latency_ms = entry->peer->roundTripTime / 2;
        caps->timeout_ms = entry->peer->timeoutMaximum;
    }
    unlock();
    return entry != NULL ? FT_NET_OK : FT_NET_ERROR_INVALID_PLAYER;
}

static FtNetResult send_locked(FtNetPlayerId destination_player_id, const void *message, size_t message_size);

/**
 * @brief Envoie un message du jeu à un joueur, selon son genre : fiable et ordonné ; état d'une
 *        voiture sans garantie (garanti s'il porte un événement de partie), retenu jusqu'au
 *        prochain envoi à 30 par seconde sur une liaison lente, sauf s'il porte un événement.
 * @param slot Place du joueur dans s_peers.
 * @param message_type Type du message (son premier mot).
 * @param message Message.
 * @param message_size Taille.
 * @return 1 si le message est parti (ou attend son tour), 0 sinon.
 */
static int send_game_message(int slot, int32_t message_type, const void *message, size_t message_size)
{
    ENetPeer *peer = s_peers[slot].peer;
    CarSyncHead head;
    ENetPacket *packet;
    bool has_event;

    if (message_type != UNRELIABLE_MESSAGE_TYPE || message_size < sizeof(head)) {
        return send_packet(peer, PACKET_GAME, message, message_size, true);
    }
    SDL_memcpy(&head, message, sizeof(head));
    has_event = head.pending_event_code != 0;
    packet = make_packet(PACKET_GAME, message, message_size, has_event);
    if (packet == NULL) {
        return 0;
    }
    if (head.entry_index >= 0 && head.entry_index < MAX_CARS) {
        bool is_slow = round_trip_of(peer) > SLOW_LINK_ROUND_TRIP_MS || peer->packetLoss > SLOW_LINK_PACKET_LOSS;

        /* Un état qui attend son tour est remplacé par le plus récent, ou part avant un événement
         * ou une voiture qui en porte (son changement d'aspect) : l'ordre est gardé. */
        if (is_slow && !has_event && head.network_event == 0) {
            if (s_waiting_cars[slot][head.entry_index] != NULL) {
                enet_packet_destroy(s_waiting_cars[slot][head.entry_index]);
            }
            s_waiting_cars[slot][head.entry_index] = packet;
            return 1;
        }
        send_waiting_car(slot, head.entry_index);
    }
    return deliver(peer, CHANNEL_CARS, packet);
}

/* En 1997 (0x0045A270 SendDirectPlayMessage) : Send du joueur local, drapeaux 8. */
/** @brief Envoie un message (en 1997 : Send du joueur local, drapeaux 8) (voir ft_net.h). */
FtNetResult ft_net_send(FtNetPlayerId source_player_id, FtNetPlayerId destination_player_id,
                        const void *message, size_t message_size)
{
    FtNetResult result;

    (void)source_player_id;
    lock();
    result = send_locked(destination_player_id, message, message_size);
    unlock();
    return result;
}

/**
 * @brief Envoie un message du jeu (ft_net_send), verrou tenu.
 * @param destination_player_id Destinataire, ou FT_NET_ALL_PLAYERS.
 * @param message Message ; son premier mot est son type.
 * @param message_size Taille.
 * @return FT_NET_OK, ou une erreur.
 */
static FtNetResult send_locked(FtNetPlayerId destination_player_id, const void *message, size_t message_size)
{
    int32_t message_type = 0;
    int index;
    int result = 1;

    if (s_enet_host == NULL) {
        return FT_NET_ERROR_NO_SESSION;
    }
    if (message_size > MAX_MESSAGE_BYTES) {
        return FT_NET_ERROR_SEND_TOO_BIG;
    }
    if (message_size >= sizeof(message_type)) {
        SDL_memcpy(&message_type, message, sizeof(message_type));
    }
    if (destination_player_id == FT_NET_ALL_PLAYERS) {
        for (index = 0; index < MAX_PEERS; ++index) {
            if (s_peers[index].peer != NULL && s_peers[index].is_ready) {
                send_game_message(index, message_type, message, message_size);
            }
        }
    } else {
        NetPeer *entry = find_player(destination_player_id);

        if (entry == NULL) {
            return FT_NET_ERROR_INVALID_PLAYER;
        }
        result = send_game_message((int)(entry - s_peers), message_type, message, message_size);
    }
    enet_host_flush(s_enet_host);
    return result ? FT_NET_OK : FT_NET_ERROR_GENERIC;
}

/*
 * En 1997 (0x0045A320 ReceiveDirectPlayMessage) : Receive avec DPRECEIVE_ALL (1) ou
 * DPRECEIVE_TOPLAYER (2) ; un message de l'émetteur 0 est un message système DPSYS_*. Tous les
 * messages reçus sont adressés au joueur local : les deux modes prennent le premier en attente.
 */
/**
 * @brief Reçoit le premier message en attente (en 1997 : Receive avec DPRECEIVE_ALL ou
 *        DPRECEIVE_TOPLAYER) (voir ft_net.h).
 */
FtNetResult ft_net_receive(FtNetPlayerId *source_player_id, FtNetPlayerId *destination_player_id,
                           bool is_any_message, void *message, size_t *message_size)
{
    NetMessage *first;
    FtNetResult result = FT_NET_OK;

    (void)is_any_message;
    lock();
    pump(0);
    if (s_queue_count == 0) {
        result = FT_NET_ERROR_NO_MESSAGES;
    } else {
        first = &s_queue[s_queue_head];
        if (first->size > *message_size) {
            *message_size = first->size;
            result = FT_NET_ERROR_BUFFER_TOO_SMALL;
        } else {
            SDL_memcpy(message, first->data, first->size);
            *message_size = first->size;
            *source_player_id = first->source;
            *destination_player_id = s_local_id;
            s_queue_head = (s_queue_head + 1) % QUEUE_SIZE;
            --s_queue_count;
        }
    }
    unlock();
    return result;
}
