#ifdef GCWINNT
/* INFBG.C: Bingo, a client/server game for Worldgroup NT (INFBG.DLL).
 * The comment above each function is its address in the DLL, without the image base. */
#else
/* INFBG.C: Bingo, a client/server game for Worldgroup 3 (INFBG.DLL).
 * The comment above each function is its segment:offset in the DLL. */
#endif
#include "gcomm.h"
#include "majorbbs.h"
#include "gcspsrv.h"
#include "gme.h"
#include "infbgmsg.h"
#include "infbg.h"

struct module infbg_module = {"", module_logon, NULL, dfsthn, NULL, NULL, module_hangup, module_midnight,
        module_delete_user, module_shutdown};
struct agent infbg_agent = {"INFBG", agent_read, agent_write, agent_transfer_done, agent_abort};
struct flddef game_parameters_fda[] = {
    {CVTFLD_LONG,  1, 0, NULL},
    {CVTFLD_SHORT, 3, 4, NULL},
    {CVTFLD_END,   0, 0, NULL}};
int registered = 0;
int demo_expired = 0;
HMCVFILE infbg_messages;
DFAFILE *player_db;
int module_number;
char *play_key;
#ifdef GCWINNT
Game game;
#else
int game_state;
int wait_ticks;                         /* ticks of two seconds until the next game */
int unused_status;                      /* the client gets it with "stat" */
int ball_called[BALLS + 1];
char winner[UIDSIZ];
#endif
Player *players;
Player *current_player;
char packet_text[TEXT_SIZE];            /* the value of the packet being sent */
GameParameters game_parameters;
int wait_length;
int call_seconds;
int top_count;
int prizes[PRIZES];
char *ad_path;
char *ad_log_name;
char *ad_list_name;
int ad_count;
Advertisement *advertisements;
char *activation_code;
DemoRecord demo_record;

#ifdef GCWINNT
/* 1120 */
#else
/* 1:0629 */
#endif
void EXPORT init__infbg(void)
{
    unsigned size;
    stzcpy(infbg_module.descrp, gmdnam("infbg.MDF"), MNMSIZ);
    module_number = register_module(&infbg_module);
    register_agent(&infbg_agent);
    infbg_messages = opnmsg("infbgmsg.mcv");
    player_db = dfaOpen("infbg.dat", sizeof(PlayerRecord), NULL);
    play_key = stgopt(PLAYKEY);
    wait_length = numopt(WAITLEN, 10, 32767);
    call_seconds = numopt(CALLLEN, 1, 32767);
    top_count = numopt(CALLLEN, 1, 20);          /* sic: not EGOCNT */
    players = (Player *)alcmem(size = nterms * sizeof(Player));
    memset(players, 0, size);
    game_parameters.flags = 0;
    if (ynopt(AWARDC)) {
        game_parameters.flags |= CREDIT_PRIZES;
        prizes[0] = numopt(PRIZEC1, 1, 32767);
        prizes[1] = numopt(PRIZEC2, 1, 32767);
        prizes[2] = numopt(PRIZEC3, 1, 32767);
        prizes[3] = numopt(PRIZEC4, 1, 32767);
        prizes[4] = numopt(PRIZEC5, 1, 32767);
        game_parameters.prize_players = numopt(PLS2WIN, 1, 32767);
    }
    if (ynopt(DOADS)) {
        game_parameters.flags |= SHOW_ADS;
        game_parameters.ad_seconds = numopt(ADWAIT, 5, 60);
        strip_backslash(ad_path = stgopt(ADPATH));
        ad_list_name = strdup(spr("%s\\ADS.TXT", ad_path));
        ad_log_name = strdup(spr("%s\\ADS.LOG", ad_path));
        load_advertisements();
    }
    dfaSetBlk(genbb);
    stzcpy(demo_record.userid, "*INFBG PARAMETER RECORD*", UIDSIZ);
    stzcpy(demo_record.module, "INFBG", MNMSIZ);
    if (!dfaAcqEQ(&demo_record, &demo_record, 0)) {
        stzcpy(demo_record.userid, "*INFBG PARAMETER RECORD*", UIDSIZ);
        stzcpy(demo_record.module, "INFBG", MNMSIZ);
        demo_record.days_used = 0;
        dfaInsertV(&demo_record, sizeof(DemoRecord));
    }
    activation_code = stgopt(ACTVCODE);
    registered = check_activation("INFBG", activation_code);
    if (!registered) {
        shocst("Bingo - DEMO", "");
        game_parameters.flags |= DEMO_MODE;
        if (demo_record.days_used > MAX_DEMO_DAYS)
            demo_expired = 1;
    }
    if (registered || !demo_expired) {
        hook_connect(connect_user);
        hook_disconnect(module_hangup);
#ifdef GCWINNT
        game.state = GAME_IDLE;
#else
        game_state = GAME_IDLE;
#endif
    }
}

#ifdef GCWINNT
/* 1412 */
#else
/* 1:0932 */
#endif
GBOOL module_logon(void)
{
    load_player();
    return 0;
}

#ifdef GCWINNT
/* 141a */
#else
/* 1:0945 */
#endif
void connect_user(void)
{
    load_player();
}

#ifdef GCWINNT
/* 1420 */
#else
/* 1:0956 */
#endif
void load_player(void)
{
    dfaSetBlk(player_db);
    current_player = &players[usrnum];
    memset(current_player, 0, sizeof(Player));
    if (!dfaAcqEQ(&current_player->saved, usaptr->userid, 0)) {
        stzcpy(current_player->saved.userid, usaptr->userid, UIDSIZ);
        dfaInsert(&current_player->saved);
    }
}

#ifdef GCWINNT
/* 14a2 */
#else
/* 1:0A07 */
#endif
void module_hangup(void)
{
    dfaSetBlk(player_db);
    current_player = &players[usrnum];
    current_player->flags &= ~PLAYING;
    movmem(usaptr->userid, current_player->saved.userid, UIDSIZ);
    if (dfaQueryEQ(usaptr->userid, 0)) {
        dfaAbsRec(NULL, 0);
        strcpy(current_player->saved.userid, usaptr->userid);
        dfaUpdate(&current_player->saved);
    }
}

#ifdef GCWINNT
/* 153d */
#else
/* 1:0AD8 */
#endif
void module_delete_user(char *userid)
{
    dfaSetBlk(player_db);
    if (dfaAcqEQ(NULL, userid, 0))
        dfaDelete();
}

#ifdef GCWINNT
/* 156b */
#else
/* 1:0B19 */
#endif
void module_midnight(void)
{
    DemoRecord record;
    usrnum = -1;
    if (!registered) {
        stzcpy(record.userid, "*INFBG PARAMETER RECORD*", UIDSIZ);
        stzcpy(record.module, "INFBG", MNMSIZ);
        dfaSetBlk(genbb);
        if (dfaAcqEQ(&record, &record, 0)) {
            ++record.days_used;
            dfaUpdateV(&record, sizeof(DemoRecord));
        }
        if (record.days_used > MAX_DEMO_DAYS)
            send_expiration_notice();
    }
}

#ifdef GCWINNT
/* 15f3 */
#else
/* 1:0BB3 */
#endif
void send_expiration_notice(void)
{
    static struct message notice;
    setmbk(infbg_messages);
    clrprf();
    prfmsg(NOTREGM);
    memset(&notice, 0, sizeof(struct message));
    notice.forum = EMLID;
    stlcpy(notice.to, "Sysop", MAXADR);
    stlcpy(notice.from, "IN:infinet@gcomm.com", MAXADR);
    strcpy(notice.history, "* Expiration Notice *");
    stlcpy(notice.topic, "Bingo", TPCSIZ);
    simpsnd(&notice, prfbuf, NULL);
    clrprf();
}

#ifdef GCWINNT
/* 169b */
#else
/* 1:0C5F */
#endif
void module_shutdown(void)
{
    clsmsg(infbg_messages);
}

#ifdef GCWINNT
/* 16a8: calls the next ball, or counts down to the next game */
#else
/* 1:0C7B: calls the next ball, or counts down to the next game */
#endif
void game_tick(void)
{
    static int player_count;
    static int seconds;
    static int ball;
    player_count = count_players();
#ifdef GCWINNT
    switch (game.state) {
#else
    switch (game_state) {
#endif
    case GAME_IDLE:
        break;
    case GAME_CALLING:
        ball = draw_ball();
        if (ball == 0) {
#ifdef GCWINNT
            strcpy(game.winner, "(no winner)");
#else
            strcpy(winner, "(no winner)");
#endif
            end_game();
        }
        else {
            stzcpy(namtmp->sysid, msysid, SIDSIZ);
            stzcpy(namtmp->appid, "INFBG", AIDSIZ);
            stzcpy(namtmp->suffix, "ball", SFXSIZ);
            player_count = count_players();
            sprintf(packet_text, "%d\t%d", ball, player_count);
            send_to_all();
        }
        seconds = call_seconds;
        break;
    case GAME_WAITING:
#ifdef GCWINNT
        if (--game.wait_ticks < 0) {
#else
        if (--wait_ticks < 0) {
#endif
            if (player_count == 0) {
#ifdef GCWINNT
                game.state = GAME_IDLE;
#else
                game_state = GAME_IDLE;
#endif
                return;
            }
            else {
                start_game();
                seconds = call_seconds;
            }
        }
        else {
            stzcpy(namtmp->sysid, msysid, SIDSIZ);
            stzcpy(namtmp->appid, "INFBG", AIDSIZ);
            stzcpy(namtmp->suffix, "tick", SFXSIZ);
            player_count = count_players();
#ifdef GCWINNT
            sprintf(packet_text, "%d\t%d", game.wait_ticks, player_count);
#else
            sprintf(packet_text, "%d\t%d", wait_ticks, player_count);
#endif
            send_to_all();
            seconds = 2;
        }
        break;
    }
    rtkick(seconds, game_tick);
}

#ifdef GCWINNT
/* 184b: a leftover test; nothing starts it */
#else
/* 1:0E1D: a leftover test; nothing starts it */
#endif
void test_message_tick(void)
{
    stzcpy(namtmp->sysid, msysid, SIDSIZ);
    stzcpy(namtmp->appid, "INFBG", AIDSIZ);
    stzcpy(namtmp->suffix, "message", SFXSIZ);
    sprintf(packet_text, "From fred: hiya bud");
    send_to_all();
    rtkick(2, test_message_tick);
}

#ifdef GCWINNT
/* 18be: the client asks for a packet */
#else
/* 1:0EAD: the client asks for a packet */
#endif
void agent_read(INT direction, struct saunam *packet_name)
{
    char *name;
    int i;
    char path[PATH_SIZE];
    current_player = &players[usrnum];
    name = cnvs2d(packet_name);
    if (stdchk(play_key) && sameas(packet_name->usrid, usaptr->userid)) {
        if (sameto("sau:gameparms", name)) {
            rsp2read(packet_name, sizeof(GameParameters), &game_parameters, game_parameters_fda);
            return;
        }
        if (sameto("sau:stat", name)) {
#ifdef GCWINNT
            int player_count = count_players();
            sprintf(rsptmp, "%d\t%d\t%d\t%d\t%s", game.state, player_count, game.wait_ticks, game.unused_status, game.winner);
#else
            i = count_players();
            sprintf(rsptmp, "%d\t%d\t%d\t%d\t%s", game_state, i, wait_ticks, unused_status, winner);
#endif
            rsp2read(packet_name, STGLEN, rsptmp, NULL);
            return;
        }
        if (sameto("sau:getballs", name)) {
            rsptmp[0] = '\0';
            for (i = 1; i <= BALLS; ++i) {
#ifdef GCWINNT
                if (game.ball_called[i])
#else
                if (ball_called[i])
#endif
                    strcat(rsptmp, spr("%d\t", i));
            }
            rsp2read(packet_name, STGLEN, rsptmp, NULL);
            return;
        }
        if (sameto("sau:score", name)) {
            rsp2read(packet_name, sizeof(long), &current_player->saved.wins, longFDA);
            return;
        }
        if (sameto("sau:top", name)) {
            list_top_players();
            rsp2read(packet_name, STGLEN, rsptmp, NULL);
            return;
        }
        if (sameto("sau:players", name)) {
            list_players();
            rsp2read(packet_name, STGLEN, rsptmp, NULL);
            return;
        }
        if (sameto("sau:getad", name)) {
            pick_advertisement();
            rsp2read(packet_name, STGLEN, rsptmp, NULL);
            return;
        }
        if (samepato("sauf:getadf", name)) {
            memset(path, 0, PATH_SIZE);
            strcpy(path, ad_path);
            strcat(path, "\\");
            strcat(path, skpwht(packet_name->suffix + 7));
            if (send_file(packet_name, path))
                return;
        }
    }
    rejectreq();
}

#ifdef GCWINNT
/* 1b75: the client sends a packet */
#else
/* 1:1146: the client sends a packet */
#endif
void agent_write(struct saunam *packet_name, USHORT length, VOID *value)
{
    char *name;
    current_player = &players[usrnum];
    name = cnvs2d(packet_name);
    if (stdchk(play_key) && sameas(packet_name->usrid, usaptr->userid)) {
        if (sameto("sau:join", name)) {
            int already_playing = count_players();
#ifdef GCWINNT
            if (already_playing == 0 && game.state == GAME_IDLE) {
#else
            if (already_playing == 0 && game_state == GAME_IDLE) {
#endif
                start_game();
                rtkick(call_seconds, game_tick);
            }
            current_player->flags |= PLAYING;
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if (sameto("sau:quit", name)) {
            current_player->flags &= ~PLAYING;
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if (sameto("sau:bingo", name)) {
#ifdef GCWINNT
            if (game.state == GAME_CALLING) {
#else
            if (game_state == GAME_CALLING) {
#endif
                ++current_player->saved.wins;
#ifdef GCWINNT
                strcpy(game.winner, usaptr->userid);
#else
                strcpy(winner, usaptr->userid);
#endif
                end_game();
            }
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if (sameto("sau:message", name)) {
            rsp2write(1, 0, NULL, NULL);
            stzcpy(namtmp->sysid, msysid, SIDSIZ);
            stzcpy(namtmp->appid, "INFBG", AIDSIZ);
            stzcpy(namtmp->suffix, "message", SFXSIZ);
            strcpy(packet_text, value);
            send_to_all();
            return;
        }
        if (sameto("sau:addcrd", name)) {
            addcrd(usaptr->userid, packet_name->suffix + 7, 0);
            shocst("Bingo!", "%s won %s credits", usaptr->userid, packet_name->suffix + 7);
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if (sameto("sau:adclick", name)) {
            int ad = atol(packet_name->suffix + 8);
            log_advertisement("%d,Y,%c,%d,%s", ad, usaptr->sex, usaptr->age, usaptr->usrad3);
            rsp2write(1, 0, NULL, NULL);
            return;
        }
    }
    rejectreq();
}

#ifdef GCWINNT
/* 1e01 */
#else
/* 1:141C */
#endif
void agent_transfer_done(void)
{
}

#ifdef GCWINNT
/* 1e02 */
#else
/* 1:1421 */
#endif
void agent_abort(void)
{
}

#ifdef GCWINNT
/* 1e03: name and wins of the best players, for the client */
#else
/* 1:1426: name and wins of the best players, for the client */
#endif
void list_top_players(void)
{
    int listed = 0;
    PlayerRecord record;
    dfaSetBlk(player_db);
    rsptmp[0] = '\0';
    if (dfaQueryHI(1)) {
        do {
            dfaAbsRec(&record, 1);
            if (record.wins == 0)
                break;
            strcat(rsptmp, spr("%s\t%ld\t", record.userid, record.wins));
            ++listed;
            if (listed >= top_count)
                break;
        } while (dfaQueryPR());
    }
}

#ifdef GCWINNT
/* 1e91 */
#else
/* 1:14D6 */
#endif
void list_players(void)
{
    int i;
    rsptmp[0] = '\0';
    for (i = 0; i < nterms; ++i) {
        if (players[i].flags & PLAYING)
            strcat(rsptmp, spr("%s\t", players[i].saved.userid));
    }
}

#ifdef GCWINNT
/* 1ee5: a random advertisement, for the client */
#else
/* 1:1558: a random advertisement, for the client */
#endif
void pick_advertisement(void)
{
    int i;
    rsptmp[0] = '\0';
    if (ad_count) {
        i = rand() % ad_count;
        sprintf(rsptmp, "%d\t%s\t%s", advertisements[i].id, advertisements[i].image, advertisements[i].url);
        log_advertisement("%d,N,%c,%d,%s", advertisements[i].id, usaptr->sex, usaptr->age, usaptr->usrad3);
    }
}

#ifdef GCWINNT
/* 1f8e */
#else
/* 1:1631 */
#endif
int send_file(struct saunam *packet_name, char *path)
{
    struct ffblk found;
    if (fnd1st(&found, path, 0)) {
        rsp2read(packet_name, STGLEN, path, NULL);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 1fd3 */
#else
/* 1:167C */
#endif
void start_game(void)
{
#ifdef GCWINNT
    game.state = GAME_CALLING;
    memset(game.ball_called, 0, BALLS * sizeof(short) + 1);
#else
    game_state = GAME_CALLING;
    memset(ball_called, 0, BALLS * sizeof(int) + 1);
#endif
    if (game_parameters.flags & CREDIT_PRIZES)
        game_parameters.prize = prizes[rand() % (sizeof(prizes) / sizeof(prizes[0]))];
    stzcpy(namtmp->sysid, msysid, SIDSIZ);
    stzcpy(namtmp->appid, "INFBG", AIDSIZ);
    stzcpy(namtmp->suffix, "gamestart", SFXSIZ);
    packet_text[0] = '\0';
    send_to_all();
}

#ifdef GCWINNT
/* 206f */
#else
/* 1:1726 */
#endif
void end_game(void)
{
#ifdef GCWINNT
    game.state = GAME_WAITING;
    game.wait_ticks = wait_length;
    memset(game.ball_called, 0, BALLS * sizeof(short) + 1);
#else
    game_state = GAME_WAITING;
    wait_ticks = wait_length;
    memset(ball_called, 0, BALLS * sizeof(int) + 1);
#endif
    stzcpy(namtmp->sysid, msysid, SIDSIZ);
    stzcpy(namtmp->appid, "INFBG", AIDSIZ);
    stzcpy(namtmp->suffix, "gameover", SFXSIZ);
#ifdef GCWINNT
    strcpy(packet_text, game.winner);
#else
    strcpy(packet_text, winner);
#endif
    send_to_all();
}

#ifdef GCWINNT
/* 20fd */
#else
/* 1:17C3 */
#endif
void send_to_all(void)
{
    send_except(-1, -1);
}

#ifdef GCWINNT
/* 210a */
#else
/* 1:17DB */
#endif
void send_to_others(void)
{
    send_except(usrnum, -1);
}

#ifdef GCWINNT
/* 211c */
#else
/* 1:17FB */
#endif
void send_to_bystanders(int target)
{
    send_except(usrnum, target);
}

#ifdef GCWINNT
/* 2133 */
#else
/* 1:1820 */
#endif
void send_except(int first, int second)
{
    int i;
    for (i = 0; i < nterms; ++i) {
        if ((players[i].flags & PLAYING) && i != first && i != second)
            send_to_user(i);
    }
}

#ifdef GCWINNT
/* 2171 */
#else
/* 1:1874 */
#endif
void send_to_user(int channel)
{
    if (usroff(channel)->flags & ISGCSU)
        send_packet(channel);
}

#ifdef GCWINNT
/* 218f */
#else
/* 1:18AC */
#endif
void send_packet(int channel)
{
    stzcpy(namtmp->usrid, uacoff(channel)->userid, UIDSIZ);
    namtmp->flags = 0;
    if (qroom(channel, 3))
        senddpk(channel, "INFBG", 3, namtmp, STGLEN, packet_text, NULL);
}

#ifdef GCWINNT
/* 21f6 */
#else
/* 1:192D */
#endif
int count_players(void)
{
    int i;
    int count = 0;
    for (i = 0; i < nterms; ++i) {
        if (players[i].flags & PLAYING)
            ++count;
    }
    return count;
}

#ifdef GCWINNT
/* 221c: 0 when all balls have been called */
#else
/* 1:1960: 0 when all balls have been called */
#endif
int draw_ball(void)
{
    int i;
    int ball;
#ifdef GCWINNT
    for (i = BALLS; i > 0 && game.ball_called[i] > 0; --i)
#else
    for (i = BALLS; i > 0 && ball_called[i] > 0; --i)
#endif
        ;
    if (i == 0)
        return 0;
#ifdef GCWINNT
    while (game.ball_called[ball = rand() % i + 1] > 0)
#else
    while (ball_called[ball = rand() % i + 1] > 0)
#endif
        ;
#ifdef GCWINNT
    ++game.ball_called[ball];
#else
    ++ball_called[ball];
#endif
    return ball;
}

#ifdef GCWINNT
/* 225e: called by nobody */
#else
/* 1:19B6: called by nobody */
#endif
char ball_letter(int ball)
{
    static char letter;
    if (ball <= 15)
        letter = 'B';
    else if (ball <= 30)
        letter = 'I';
    else if (ball <= 45)
        letter = 'N';
    else if (ball <= 60)
        letter = 'G';
    else
        letter = 'O';
    return letter;
}

#ifdef GCWINNT
/* 22aa */
#else
/* 1:1A01 */
#endif
void load_advertisements(void)
{
    FILE *list;
    int fields;
    int size;
    int ad;
    char image[100];
    char url[100];
    char line[180];
    usrnum = -1;
    if ((list = fopen(ad_list_name, "rt")) == NULL)
        catastro("BINGO ADS.TXT FILE NOT FOUND \"%s\"", ad_list_name);
    while (fgets(line, sizeof(line), list) != NULL) {
        if (!is_blank(line))
            ++ad_count;
    }
#ifdef GCWINNT
    if (ad_count == 0) {
        fclose(list);
        return;
    }
    advertisements = (Advertisement *)alcmem(size = ad_count * sizeof(Advertisement));
    memset(advertisements, 0, size);
    rewind(list);
    ad = -1;
    while (fgets(line, sizeof(line), list) != NULL) {
        if (is_blank(line))
            continue;
        ++ad;
        memset(image, 0, sizeof(image));
        memset(url, 0, sizeof(url));
        fields = sscanf(line, "%d,%[^,],%s\n", &advertisements[ad].id, image, url);
        if (fields == 3) {
            advertisements[ad].image = strdup(image);
            advertisements[ad].url = strdup(url);
#else
    if (ad_count) {
        advertisements = (Advertisement *)alcmem(size = ad_count * sizeof(Advertisement));
        memset(advertisements, 0, size);
        rewind(list);
        ad = -1;
        while (fgets(line, sizeof(line), list) != NULL) {
            if (is_blank(line))
                continue;
            ++ad;
            memset(image, 0, sizeof(image));
            memset(url, 0, sizeof(url));
            fields = sscanf(line, "%d,%[^,],%s\n", &advertisements[ad].id, image, url);
            if (fields == 3) {
                advertisements[ad].image = strdup(image);
                advertisements[ad].url = strdup(url);
            }
            else
                log_advertisement("ERROR LOADING AD ON LINE %d: %s", ad + 1, line);
#endif
        }
#ifdef GCWINNT
        else
            log_advertisement("ERROR LOADING AD ON LINE %d: %s", ad + 1, line);
#endif
    }
    fclose(list);
}

#ifdef GCWINNT
/* 2430 */
#else
/* 1:1BC9 */
#endif
int is_blank(char *text)
{
    char *next;
    for (next = text; *next == ' '; ++next)
        ;
    if (*next == '\0' || *next == '\n' || *next == '\r')
        return 1;
    return 0;
}

#ifdef GCWINNT
/* 2458: shows the advertisements on the console; called by nobody */
#else
/* 1:1C0F: shows the advertisements on the console; called by nobody */
#endif
void list_advertisements(void)
{
    int i;
    for (i = 0; i < ad_count; ++i) {
        shocst("ads", "%d)id=%d", i, advertisements[i].id);
        shocst("ads", "image=.%s.", advertisements[i].image);
        shocst("ads", "url=.%s.", advertisements[i].url);
    }
}

#ifdef GCWINNT
/* 24d3 */
#else
/* 1:1C9D */
#endif
void strip_backslash(char *path)
{
    int last;
    if (path[last = strlen(path) - 1] == '\\')
        path[last] = '\0';
}

#ifdef GCWINNT
/* 24f3: date, time, user and the given text, as one line of ADS.LOG */
#else
/* 1:1CD8: date, time, user and the given text, as one line of ADS.LOG */
#endif
void log_advertisement(char *format, ...)
{
    static char text[125];
    va_list arguments;
    FILE *log;
    if ((log = fopen(ad_log_name, "at")) == NULL)
        catastro("Cannot open advertising logfile for Bingo!");
    va_start(arguments, format);
    vsprintf(text, format, arguments);
    fprintf(log, "%s,%-5.5s", ncdate(today()), nctime(now()));
    fprintf(log, ",\"%s\",", usaptr->userid);
    fprintf(log, "%s", text);
    fprintf(log, "\n");
    fclose(log);
}
