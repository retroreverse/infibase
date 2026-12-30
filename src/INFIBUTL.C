#ifdef GCWINNT
/* INFIBUTL.C: topics, access, messages, ad numbers and log files of InfiBase 9.00 (infib.DLL).
 * The comment above each function is its address in the DLL. */
#else
/* INFIBUTL.C: topics, access, messages, ad numbers and log files of InfiBase 9.00 (INFIB.DLL).
 * The comment above each function is its segment:offset in the DLL. */
#endif
#include "gcomm.h"
#include "majorbbs.h"
#include "infibmsg.h"
#include "infib.h"

#ifdef GCWINNT
/* 4059ec: without INFIBASE.MNU the topics are the options MNU0 to MNU999 of INFIBASE.MSG */
#else
/* 3:0000: without INFIBASE.MNU the topics are the options MNU0 to MNU999 of INFIBASE.MSG */
#endif
void load_topic_options(void)
{
    int first;
    int second;
    int third;
    int option;
    int topic;
    unsigned size;
    int i;
    char *name;
    topic_count = 825;
    topics = (TopicInfo *)alcmem(size = topic_count * sizeof(TopicInfo));
    memset(topics, 0, size);
    topic_fields = (TopicFields *)alcmem(size = topic_count * sizeof(TopicFields));
    memset(topic_fields, 0, size);
    topic_forms = (TopicForms *)alcmem(size = topic_count * sizeof(TopicForms));
    memset(topic_forms, 0, size);
    option = MNU0;
    topic_count = 1;
    topic = 0;
    topics[0].key[0] = 0;
    topics[0].key[1] = 0;
    topics[0].key[2] = 0;
    topics[0].key[3] = 0;
    topics[0].key[4] = 0;
    topics[0].key[5] = 0;
    topics[0].key[6] = 0;
    topics[0].name = stgopt(MNU0);
    topics[0].access = ACCESS_ALL;
    for (first = 1; first < 10; first++) {
        for (second = 0; second < 10; second++) {
            for (third = 0; third < 10; third++) {
                option++;
                name = stgopt(option);
                if (strlen(name) > 0) {
                    topic++;
                    topic_count++;
                    topics[topic].key[0] = first;
                    topics[topic].key[1] = second;
                    topics[topic].key[2] = third;
                    topics[topic].key[3] = 0;
                    topics[topic].key[4] = 0;
                    topics[topic].key[5] = 0;
                    topics[topic].key[6] = 0;
                    topics[topic].name = name;
                    topics[topic].depth = 0;
                    for (i = 0; i < TOPIC_DEPTH; i++) {
                        if (topics[topic].key[i] > 0)
                            topics[topic].depth++;
                    }
                    topic_forms[topic].entry = NULL;
                    topic_forms[topic].reply = NULL;
                    topics[topic].access = ACCESS_ALL;
                }
                if (second == 0)
                    third = 9;
            }
        }
    }
}

#ifdef GCWINNT
/* 405bf1: each topic of INFIBASE.MNU has the lines KEYS:, TEXT:, IMG1: (form for an ad and the fields that
   make up its subject), IMG2: (form for a reply) and SECR: (access letters, @ and the owner) */
#else
/* 3:0342: each topic of INFIBASE.MNU has the lines KEYS:, TEXT:, IMG1: (form for an ad and the fields that
   make up its subject), IMG2: (form for a reply) and SECR: (access letters, @ and the owner) */
#endif
void load_topics(void)
{
    char *p;
    FILE *file;
    int count;
    unsigned size;
    int topic;
    char *file_name = "INFIBASE.MNU";
    char line[MENU_LINE];
    int i;
    usrnum = -1;
    if ((file = fopen(file_name, "rt")) == NULL) {
        load_topic_options();
        return;
    }
    while (fgets(line, MENU_LINE, file) != NULL) {
        if (line[0] == 'K' && line[1] == 'E' && line[2] == 'Y' && line[3] == 'S' && line[4] == ':')
            topic_count++;
    }
    if (topic_count == 0) {
        fclose(file);
        catastro("%s. No keys defined in \"%s\"", "INFIBASE", file_name);
    }
    rewind(file);
    topics = (TopicInfo *)alcmem(size = topic_count * sizeof(TopicInfo));
    memset(topics, 0, size);
    topic_fields = (TopicFields *)alcmem(size = topic_count * sizeof(TopicFields));
    memset(topic_fields, 0, size);
    topic_forms = (TopicForms *)alcmem(size = topic_count * sizeof(TopicForms));
    memset(topic_forms, 0, size);
    topic = -1;
    while (fgets(line, 80, file) != NULL) {
        topic++;
        count = sscanf(line, "KEYS: %d,%d,%d,%d,%d,%d,%d\n", &topics[topic].key[0], &topics[topic].key[1],
                &topics[topic].key[2], &topics[topic].key[3], &topics[topic].key[4], &topics[topic].key[5],
                &topics[topic].key[6]);
        if (count != TOPIC_DEPTH) {
            fclose(file);
            catastro("%s. FORMAT ERROR IN KEY: %s", "INFIBASE", line);
        }
        for (i = 0; i < TOPIC_DEPTH; i++) {
            if (topics[topic].key[i] > 0)
                topics[topic].depth++;
        }
        p = fgets(line, MENU_LINE, file);
        if (p[0] == 'T' && p[1] == 'E' && p[2] == 'X' && p[3] == 'T' && p[4] == ':')
            p += 5;
        else {
            fclose(file);
            catastro("%s. FORMAT ERROR IN TEXT: %s", "INFIBASE", line);
        }
        expand_line_breaks(p);
        size = strlen(p) - 1;
        p[size] = '\0';
        topics[topic].name = alcmem(size + 1);
        strcpy(topics[topic].name, p);
        p = fgets(line, 80, file);
        if (p[0] == 'I' && p[1] == 'M' && p[2] == 'G' && p[3] == '1' && p[4] == ':')
            p += 6;
        else {
            fclose(file);
            catastro("%s. FORMAT ERROR IN IMG1: %s", "INFIBASE", line);
        }
        if (*p != '\0') {
            size = strlen(p) - 1;
            p[size] = '\0';
            topic_forms[topic].entry = alcmem(size + 1);
            sscanf(p, "%s %h %h %h %h %h", topic_forms[topic].entry, &topic_fields[topic].subject_field[0],
                    &topic_fields[topic].subject_field[1], &topic_fields[topic].subject_field[2],
                    &topic_fields[topic].subject_field[3], &topic_fields[topic].subject_field[4]);
            if (topic_fields[topic].subject_field[0] == 0)
                topic_fields[topic].subject_field[0] = 1;
        }
        else {
            topic_forms[topic].entry = NULL;
            topic_fields[topic].subject_field[0] = 1;
        }
        p = fgets(line, 80, file);
        if (p[0] == 'I' && p[1] == 'M' && p[2] == 'G' && p[3] == '2' && p[4] == ':')
            p += 6;
        else {
            fclose(file);
            catastro("%s. FORMAT ERROR IN IMG2: %s", "INFIBASE", line);
        }
        if (*p != '\0') {
            size = strlen(p) - 1;
            p[size] = '\0';
            topic_forms[topic].reply = alcmem(size + 1);
            strcpy(topic_forms[topic].reply, p);
        }
        else
            topic_forms[topic].reply = NULL;
        p = fgets(line, 80, file);
        if (p[0] == 'S' && p[1] == 'E' && p[2] == 'C' && p[3] == 'R' && p[4] == ':')
            p += 6;
        else {
            fclose(file);
            catastro("%s. FORMAT ERROR IN SECR: %s", "INFIBASE", line);
        }
        if (*p != '\0') {
            topics[topic].access = 0;
            if (strchr(p, 'L') != NULL)
                topics[topic].access |= ACCESS_LIST;
            if (strchr(p, 'R') != NULL)
                topics[topic].access |= ACCESS_READ;
            if (strchr(p, 'Y') != NULL)
                topics[topic].access |= ACCESS_REPLY;
            if (strchr(p, 'A') != NULL)
                topics[topic].access |= ACCESS_ALERT;
            if (strchr(p, 'W') != NULL)
                topics[topic].access |= ACCESS_WRITE;
            if (strchr(p, '@') != NULL) {
                size = strlen(p) - 1;
                p[size] = '\0';
                strcpy(topic_fields[topic].owner, strchr(p, '@') + 1);
            }
        }
        else
            topics[topic].access = 0;
    }
    fclose(file);
}

#ifdef GCWINNT
/* 4061f6: "~" starts a new line */
#else
/* 3:0BA9: "~" starts a new line */
#endif
void expand_line_breaks(char *text)
{
    char *in;
    char *out;
    char expanded[MENU_LINE];
    int i;
    if (strchr(text, '~') == NULL)
        return;
    memset(expanded, 0, MENU_LINE);
    in = text;
    out = expanded;
    while (*in != '\0') {
        if (*in == '~') {
            *out++ = '\r';
            for (i = 0; i < indent_width; i++)
                *out++ = ' ';
        }
        else
            *out++ = *in;
        in++;
    }
    *out = '\0';
    strcpy(text, expanded);
}

#ifdef GCWINNT
/* 406274 */
#else
/* 3:0C62 */
#endif
void load_form(char *file, char *text)
{
    FILE *form;
    char *out;
    int c;
    if ((form = fopen(file, "rt")) == NULL)
        catastro("%s ERROR OPENING \"%s\"", "INFIBASE", file);
    out = text;
    *out++ = '\r';
    while ((c = fgetc(form)) != EOF) {
        if (c == '\n')
            c = '\r';
        *out++ = c;
    }
    *out = '\0';
    fclose(form);
}

#ifdef GCWINNT
/* 4062d5 */
int same_topic(SHORT *a, SHORT *b, SHORT count)
#else
/* 3:0CF5 */
int same_topic(int *a, int *b, int count)
#endif
{
    static int i;
    static int same;
    for (i = 0, same = 0; i < count; i++) {
#ifdef GCWINNT
        if (a[i] == b[i])
            same++;
        else
#else
        if (a[i] != b[i])
#endif
            return 0;
#ifndef GCWINNT
        same++;
#endif
    }
    if (i == same)
        return 1;
    return 0;
}

#ifdef GCWINNT
/* 406332 */
#else
/* 3:0D50 */
#endif
int has_keywords(char *keywords, char *text)
{
    int i;
    strcpy(input, keywords);
    parsin();
    cncall();
    for (i = 0; i < margc; i++) {
        if (!findstg(margv[i], text))
            return 0;
    }
    return 1;
}

#ifdef GCWINNT
/* 406386 */
#else
/* 3:0DC5 */
#endif
void show_subject(void)
{
    dfaSetBlk(ad_db);
    if (AD.flags & AD_EXEMPT) {
        if (anonymous && !(usrptr->flags & MASTER))
            prfmsg(EADDIS2X, l2as(AD.id));
        else
            prfmsg(EADDISPX, l2as(AD.id), AD.author);
    }
    else {
        if (anonymous && !(usrptr->flags & MASTER))
            prfmsg(EADDIS2, l2as(AD.id));
        else
            prfmsg(EADDISP, l2as(AD.id), AD.author);
    }
    prfmsg(SHOWTPC, AD.subject);
    SESSION->position = dfaAbs();
}

#ifdef GCWINNT
/* 40647e */
#else
/* 3:0F2D */
#endif
void show_ad(int with_subject)
{
    log_action("READ");
    if (with_subject) {
        prfptr = prfbuf;
        *prfptr = '\0';
        if (AD.flags & AD_EXEMPT) {
            if (anonymous && !(usrptr->flags & MASTER))
                prfmsg(EADDIS2X, l2as(AD.id));
            else
                prfmsg(EADDISPX, l2as(AD.id), AD.author);
        }
        else {
            if (anonymous && !(usrptr->flags & MASTER))
                prfmsg(EADDIS2, l2as(AD.id));
            else
                prfmsg(EADDISP, l2as(AD.id), AD.author);
        }
        prfmsg(SHOWTPC, AD.subject);
        btuxmt(usrnum, prfbuf);
        prfptr = prfbuf;
        *prfptr = '\0';
    }
    btuxmt(usrnum, AD.text);
    prf("\r");
    SESSION->position = dfaAbs();
    if ((SESSION->flags & ALERT_SET) &&
            same_topic(SESSION->alert.topic, AD.topic, SESSION->alert.level) && SESSION->alert.last_ad < AD.id) {
        SESSION->alert.last_ad = AD.id;
        SESSION->flags |= ALERT_CHANGED;
    }
}

#ifdef GCWINNT
/* 406656 */
#else
/* 3:11F3 */
#endif
int find_topic(void)
{
    int i;
    for (i = 0; i < topic_count; i++) {
        if (topics[i].depth == SESSION->level && same_topic(topics[i].key, SESSION->topic, SESSION->level))
            return i;
    }
    return 0;
}

#ifdef GCWINNT
/* 4066b6 */
#else
/* 3:1289 */
#endif
char *topic_name(void)
{
    return topics[find_topic()].name;
}

#ifdef GCWINNT
/* 4066c9 */
#else
/* 3:12B7 */
#endif
int count_subtopics(void)
{
    int i;
    int count;
    count = 0;
    for (i = 0; i < topic_count; i++) {
        if (topics[i].depth == SESSION->level + 1 && same_topic(topics[i].key, SESSION->topic, SESSION->level))
            count++;
    }
    return count;
}

#ifdef GCWINNT
/* 40672e */
#else
/* 3:1354 */
#endif
void show_topics(void)
{
    int i;
    for (i = 0; i < topic_count; i++) {
        if (topics[i].depth == SESSION->level && same_topic(topics[i].key, SESSION->topic, TOPIC_DEPTH)) {
            prfmsg(EADTOPH, topics[i].name);
            break;
        }
    }
    SESSION->choices = 0;
    for (i = 0; i < topic_count; i++) {
        if (topics[i].depth == SESSION->level + 1 && same_topic(topics[i].key, SESSION->topic, SESSION->level)) {
            SESSION->choices++;
            prfmsg(EADTOPD, topics[i].key[SESSION->level], topics[i].name);
        }
    }
    if (SESSION->choices > 0)
        prfmsg(EADTOPF, SESSION->choices);
    else
        prfmsg(EADOPTN);
}

#ifdef GCWINNT
/* 406844 */
#else
/* 3:151F */
#endif
int has_access(int access)
{
    if ((topics[find_topic()].access & access) || (usrptr->flags & MASTER) ||
            strnicmp(usaptr->userid, topic_fields[find_topic()].owner, UIDSIZ) == 0)
        return 1;
    return 0;
}

#ifdef GCWINNT
/* 40689f */
#else
/* 3:159D */
#endif
int ad_in_use(void)
{
    return 0;
}

#ifdef GCWINNT
/* 4068a2 */
#else
/* 3:15A4 */
#endif
void show_error(int message, char *parameter)
{
    prfmsg(message, parameter);
    if (!SESSION->edit_state) {
        if (substate == EADTMENU)
            show_topics();
        else
            prfmsg(substate);
    }
    cncall();
}

#ifdef GCWINNT
/* 4068e3 */
void show_message(SHORT to_menu, SHORT message, char *parameter)
#else
/* 3:15FD */
void show_message(int to_menu, int message, char *parameter)
#endif
{
    if (to_menu == 1) {
        prfmsg(message, parameter);
        back_to_menu();
#ifdef GCWINNT
        cncall();
        return;
#endif
    }
#ifdef GCWINNT
    prfmsg(message, parameter);
    condex();
    substate = EADTMENU;
    show_topics();
#else
    else {
        prfmsg(message, parameter);
        condex();
        substate = EADTMENU;
        show_topics();
    }
#endif
    cncall();
}

#ifdef GCWINNT
/* 406934 */
#else
/* 3:1655 */
#endif
void back_to_menu(void)
{
    condex();
    if (skip_main_menu) {
        substate = EADTMENU;
        show_topics();
    }
    else
        prfmsg(substate = EADRPRMT);
}

#ifdef GCWINNT
/* 406964 */
#else
/* 3:169B */
#endif
void blank_fields(char *text)
{
    char *p;
    for (p = text; *p != '\0'; p++) {
        if (*p == '_')
            *p = ' ';
    }
}

#ifdef GCWINNT
/* 40697c */
#else
/* 3:16CF */
#endif
char *line_feeds_to_returns(char *text)
{
    return strrpl(text, '\n', '\r');
}

#ifdef GCWINNT
/* 406990 */
#else
/* 3:16F1 */
#endif
long next_ad_id(void)
{
    long id;
    find_highest_id();
    highest_id++;
    id = highest_id;
    save_highest_id();
    return id;
}

#ifdef GCWINNT
/* 4069ab */
#else
/* 3:1737 */
#endif
void find_highest_id(void)
{
    AdRecord *ad;
    HighestRecord record;
    ad = (AdRecord *)vdatmp;
    dfaSetBlk(ad_db);
    highest_id = 0;
    if (dfaAcqHI(ad, 0))
        highest_id = ad->id;
    dfaSetBlk(genbb);
    stzcpy(record.userid, "*INFIBASE PARAMETERS*", UIDSIZ);
    stzcpy(record.module, "INFIB1", MNMSIZ);
    if (dfaAcqEQ(&record, &record, 0)) {
        if (record.highest_id < highest_id) {
            record.highest_id = highest_id;
            dfaUpdateV(&record, sizeof(HighestRecord));
        }
    }
    else {
        record.highest_id = highest_id;
        dfaInsertV(&record, sizeof(HighestRecord));
    }
    dfaRstBlk();
}

#ifdef GCWINNT
/* 406a99 */
#else
/* 3:187F */
#endif
void save_highest_id(void)
{
    HighestRecord record;
    dfaSetBlk(genbb);
    stzcpy(record.userid, "*INFIBASE PARAMETERS*", UIDSIZ);
    stzcpy(record.module, "INFIB1", MNMSIZ);
    if (dfaAcqEQ(&record, &record, 0)) {
        record.highest_id = highest_id;
        dfaUpdateV(&record, sizeof(HighestRecord));
    }
    else
        catastro("%s - unable to updhigh", "INFIBASE");
    dfaRstBlk();
}

#ifdef GCWINNT
/* 406b36: number of the first ad below the current topic, 0 if there is none */
#else
/* 3:1929: number of the first ad below the current topic, 0 if there is none */
#endif
long oldest_ad(void)
{
    int i;
    dfaSetBlk(ad_db);
    for (i = 0; i < TOPIC_DEPTH; i++)
        AD.topic[i] = 0;
    for (i = 0; i < SESSION->level; i++)
        AD.topic[i] = SESSION->topic[i];
    if (dfaAcqGE(&AD, AD.topic, SESSION->level))
        return AD.id;
    return 0;
}

#ifdef GCWINNT
/* 406bc3 */
#else
/* 3:1A05 */
#endif
long newest_ad(void)
{
    int i;
    dfaSetBlk(ad_db);
    for (i = 0; i < TOPIC_DEPTH; i++)
        AD.topic[i] = 0;
    for (i = 0; i < SESSION->level; i++)
        AD.topic[i] = SESSION->topic[i];
    if (SESSION->level == 0) {
        if (dfaAcqHI(&AD, 0))
            return AD.id;
    }
    else {
        if (dfaAcqLE(&AD, AD.topic, SESSION->level))
            return AD.id;
    }
    return 0;
}

#ifdef GCWINNT
/* 406c88 */
#else
/* 3:1B1C */
#endif
void save_attachment(long ad_id, char *name, char *stored, char *description)
{
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    attachment.ad_id = ad_id;
    stzcpy(attachment.name, name, GCMAXFNM);
    if (dfaAcqEQ(&attachment, &attachment, 1)) {
        stzcpy(attachment.stored, stored, GCMAXFNM);
        stzcpy(attachment.description, description, 65);
        dfaUpdate(&attachment);
    }
    else {
        stzcpy(attachment.stored, stored, GCMAXFNM);
        stzcpy(attachment.description, description, 65);
        dfaInsert(&attachment);
    }
    dfaRstBlk();
}

#ifdef GCWINNT
/* 406d31: the ad's number, a letter that makes the name new, and the extension */
#else
/* 3:1BF3: the ad's number, a letter that makes the name new, and the extension */
#endif
char *new_attachment_name(long ad_id, char *extension)
{
    static char name[GCMAXFNM];
    int tries = 0;
    char letter = 'A';
    sprintf(name, "%ld%c%s", ad_id, letter, *extension == '\0' ? "" : extension);
    strcpy(file_path, attachment_path);
    strcat(file_path, spr("\\%s", name));
    while (file_exists(file_path)) {
        letter++;
        sprintf(name, "%ld%c%s", ad_id, letter, *extension == '\0' ? "" : extension);
        strcpy(file_path, attachment_path);
        strcat(file_path, spr("\\%s", name));
        if (++tries > 26)
            break;
    }
    return name;
}

#ifdef GCWINNT
/* 406e19 */
#else
/* 3:1D1A */
#endif
void prompt_download(long ad_id)
{
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    prfmsg(PMTDLHED);
    attachment.ad_id = ad_id;
    if (dfaQueryEQ(&attachment, 0)) {
        do {
            dfaAbsRec(&attachment, 0);
            if (attachment.ad_id != ad_id)
                break;
            prfmsg(PMTDLDET, attachment.name, attachment.description);
        } while (dfaQueryNX());
    }
    prfmsg(substate = PMTDL);
    dfaRstBlk();
}

#ifdef GCWINNT
/* 406ea5 */
#else
/* 3:1DCE */
#endif
void delete_attachment(long ad_id, char *name, char *stored)
{
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    attachment.ad_id = ad_id;
    stzcpy(attachment.name, name, GCMAXFNM);
    if (dfaAcqEQ(&attachment, &attachment, 1))
        dfaDelete();
    strcpy(file_path, attachment_path);
    strcat(file_path, spr("\\%s", attachment.stored));
    unlink(file_path);
    dfaRstBlk();
}

#ifdef GCWINNT
/* 406f34 */
#else
/* 3:1E89 */
#endif
void log_card_order(char *ad, char type, char *name, char *number, char *expires, char *charge)
{
    FILE *file;
    if (card_file == NULL)
        return;
    if ((file = fopen(card_file, "aa")) == NULL)
        return;
    fprintf(file, "\"%s\",\"%s\",\"%s\",\"%s\"", ncdate(today()), nctime(now()), usaptr->userid, ad);
    switch (type) {
    case 'V':
        fprintf(file, ",\"Visa\"");
        break;
    case 'M':
        fprintf(file, ",\"Mastercard\"");
        break;
    case 'A':
        fprintf(file, ",\"Amex\"");
        break;
    }
    fprintf(file, ",\"%s\",\"%s\",\"%s\",\"%s\"\n", name, number, expires, charge);
    fclose(file);
}

#ifdef GCWINNT
/* 406ff9 */
#else
/* 3:1F82 */
#endif
void log_action(char *action)
{
    FILE *file;
    if (log_file == NULL)
        return;
    if ((file = fopen(log_file, "aa")) == NULL)
        return;
    fprintf(file, "%-5.5s,%s,\"%s\"", nctime(now()), ncdate(today()), usaptr->userid);
    fprintf(file, ",%s,%s,%d,%d,%d,%d,%d,%d,%d,\"%s\"\n", action, l2as(AD.id), SESSION->topic[0],
            SESSION->topic[1], SESSION->topic[2], SESSION->topic[3], SESSION->topic[4], SESSION->topic[5],
            SESSION->topic[6], AD.subject);
    fclose(file);
}

#ifdef GCWINNT
/* 4070d3 */
#else
/* 3:20C3 */
#endif
void dump_topics(void)
{
    int i;
    prf("numitems=%d\r", topic_count);
    outprf(usrnum);
    for (i = 0; i < topic_count; i++) {
        prf("%2d) KEYS: %d,%d,%d,%d,%d,%d,%d   (numkeys=%d) TEXT: %s\r", i, topics[i].key[0], topics[i].key[1],
                topics[i].key[2], topics[i].key[3], topics[i].key[4], topics[i].key[5], topics[i].key[6],
                topics[i].depth, topics[i].name);
        if (topic_forms[i].entry != NULL) {
            prf("    IMG1: %s\r", topic_forms[i].entry);
            prf("    topic fields = %d %d %d %d %d\r", topic_fields[i].subject_field[0],
                    topic_fields[i].subject_field[1], topic_fields[i].subject_field[2],
                    topic_fields[i].subject_field[3], topic_fields[i].subject_field[4]);
        }
        if (topic_forms[i].reply != NULL)
            prf("    IMG2: %s\r", topic_forms[i].reply);
    }
}
