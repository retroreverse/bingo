#ifdef GCWINNT
/* INFBG.H: records, variables and functions of Bingo for Worldgroup NT (INFBG.DLL).
 *
 * Structures have their natural alignment (-a8); the number in front of a member is its offset.  The names are ours: they
 * come from the texts of the module (INFBGMSG.MSG), its dynapak names and what the code does with a field.
 * Something called `unused...` is given a value by no function of the DLL.
 */
#ifndef INFBG_H
#define INFBG_H

#define BALLS          75           /* numbered 1 to 75 */
#define PRIZES         5
#define PATH_SIZE      250
#define TEXT_SIZE      4096
#define MAX_DEMO_DAYS  11

/* Game.state */
#define GAME_IDLE      0            /* nobody has joined */
#define GAME_CALLING   1            /* balls are being called */
#define GAME_WAITING   2            /* pause before the next game */

/* Player.flags */
#define PLAYING        1

/* GameParameters.flags; the client reads them too */
#define DEMO_MODE      1
#define CREDIT_PRIZES  2
#define SHOW_ADS       4

typedef struct {                    /* INFBG.DAT, 40 bytes */
/* 00 */ char userid[UIDSIZ];
/* 20 */ long wins;
/* 24 */ int unused;
} PlayerRecord;

typedef struct {                    /* one per channel */
/* 00 */ int flags;
/* 04 */ PlayerRecord saved;
} Player;

typedef struct {                    /* the one game all players share */
/* 00 */ int state;                 /*   GAME_... */
/* 04 */ int wait_ticks;            /*   ticks of two seconds until the next game */
/* 08 */ int unused_status;         /*   the client gets it with "stat" */
/* 0c */ short ball_called[BALLS + 1];
/* a4 */ char winner[UIDSIZ];
} Game;

typedef struct {                    /* what the client gets for "gameparms" */
/* 00 */ long flags;
/* 04 */ short prize;               /*   credits to win in this game */
/* 06 */ short prize_players;       /*   players needed for a prize */
/* 08 */ short ad_seconds;          /*   between two advertisements */
} GameParameters;

typedef struct {                    /* one line of ADS.TXT */
/* 00 */ int id;
/* 04 */ char *image;
/* 08 */ char *url;
} Advertisement;

typedef struct {                    /* demo counter in the BBS's generic database */
/* 00 */ char userid[UIDSIZ];
/* 1e */ char module[MNMSIZ];
/* 38 */ int days_used;
/* 3c */ char unused[50];
} DemoRecord;

typedef struct {
/* 00 */ char *name;
/* 04 */ char *description;
/* 08 */ char matrix[10][10];
} ActivationRecord;

/* ---- INFBG.C ---- */
void EXPORT init__infbg(void);
GBOOL module_logon(void);
void connect_user(void);
void load_player(void);
void module_hangup(void);
void module_delete_user(char *userid);
void module_midnight(void);
void send_expiration_notice(void);
void module_shutdown(void);
void game_tick(void);
void test_message_tick(void);
void agent_read(INT direction, struct saunam *packet_name);
void agent_write(struct saunam *packet_name, USHORT length, VOID *value);
void agent_transfer_done(void);
void agent_abort(void);
void list_top_players(void);
void list_players(void);
void pick_advertisement(void);
int send_file(struct saunam *packet_name, char *path);
void start_game(void);
void end_game(void);
void send_to_all(void);
void send_to_others(void);
void send_to_bystanders(int target);
void send_except(int first, int second);
void send_to_user(int channel);
void send_packet(int channel);
int count_players(void);
int draw_ball(void);
char ball_letter(int ball);
void load_advertisements(void);
int is_blank(char *text);
void list_advertisements(void);
void strip_backslash(char *path);
void log_advertisement(char *format, ...);

/* ---- ACTVCODE.C ---- */
int check_activation(char *name, char *password);
char *decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count);
#endif
#else
/* INFBG.H: records, variables and functions of Bingo for Worldgroup 3 DOS (INFBG.DLL).
 *
 * Every structure is byte-packed; the number in front of a member is its offset.  The names are ours: they
 * come from the texts of the module (INFBGMSG.MSG), its dynapak names and what the code does with a field.
 * Something called `unused...` is given a value by no function of the DLL.
 */
#ifndef INFBG_H
#define INFBG_H

#define BALLS          75           /* numbered 1 to 75 */
#define PRIZES         5
#define PATH_SIZE      250
#define TEXT_SIZE      4096
#define MAX_DEMO_DAYS  11

/* game_state */
#define GAME_IDLE      0            /* nobody has joined */
#define GAME_CALLING   1            /* balls are being called */
#define GAME_WAITING   2            /* pause before the next game */

/* Player.flags */
#define PLAYING        1

/* GameParameters.flags; the client reads them too */
#define DEMO_MODE      1
#define CREDIT_PRIZES  2
#define SHOW_ADS       4

typedef struct {                    /* INFBG.DAT, 36 bytes */
/* 00 */ char userid[UIDSIZ];
/* 1e */ long wins;
/* 22 */ int unused;
} PlayerRecord;

typedef struct {                    /* one per channel */
/* 00 */ int flags;
/* 02 */ PlayerRecord saved;
} Player;

typedef struct {                    /* what the client gets for "gameparms", 10 bytes */
/* 00 */ long flags;
/* 04 */ short prize;               /*   credits to win in this game */
/* 06 */ short prize_players;       /*   players needed for a prize */
/* 08 */ short ad_seconds;          /*   between two advertisements */
} GameParameters;

typedef struct {                    /* one line of ADS.TXT */
/* 00 */ int id;
/* 02 */ char *image;
/* 06 */ char *url;
} Advertisement;

typedef struct {                    /* demo counter in the BBS's generic database */
/* 00 */ char userid[UIDSIZ];
/* 1e */ char module[MNMSIZ];
/* 37 */ int days_used;
/* 39 */ char unused[50];
} DemoRecord;

typedef struct {
/* 00 */ char *name;
/* 04 */ char *description;
/* 08 */ char matrix[10][10];
} ActivationRecord;

/* ---- INFBG.C ---- */
void EXPORT init__infbg(void);
GBOOL module_logon(void);
void connect_user(void);
void load_player(void);
void module_hangup(void);
void module_delete_user(char *userid);
void module_midnight(void);
void send_expiration_notice(void);
void module_shutdown(void);
void game_tick(void);
void test_message_tick(void);
void agent_read(INT direction, struct saunam *packet_name);
void agent_write(struct saunam *packet_name, USHORT length, VOID *value);
void agent_transfer_done(void);
void agent_abort(void);
void list_top_players(void);
void list_players(void);
void pick_advertisement(void);
int send_file(struct saunam *packet_name, char *path);
void start_game(void);
void end_game(void);
void send_to_all(void);
void send_to_others(void);
void send_to_bystanders(int target);
void send_except(int first, int second);
void send_to_user(int channel);
void send_packet(int channel);
int count_players(void);
int draw_ball(void);
char ball_letter(int ball);
void load_advertisements(void);
int is_blank(char *text);
void list_advertisements(void);
void strip_backslash(char *path);
void log_advertisement(char *format, ...);

/* ---- ACTVCODE.C ---- */
int check_activation(char *name, char *password);
char *decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count);
#endif
#endif
