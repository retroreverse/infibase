#ifdef GCWINNT
/* INFIBCS.C: the client/server side of InfiBase 9.00 (infib.DLL).
 * The comment above each function is its address in the DLL. */
#else
/* INFIBCS.C: the client/server side of InfiBase 9.00 (INFIB.DLL).
 * The comment above each function is its segment:offset in the DLL. */
#endif
#include "gcomm.h"
#include "majorbbs.h"
#include "galfda.h"
#include "vbdatim.h"
#include "infibmsg.h"
#include "infib.h"

struct agent infib_agent = {"INFIB", agent_read, agent_write, agent_transfer_done, agent_abort};
struct flddef file_info_fields[] = {
    {CVTFLD_LONG,   1, offsetof(FileInfo, size)},
    {CVTFLD_SHORT,  1, offsetof(FileInfo, minutes)},
    {CVTFLD_DOUBLE, 1, offsetof(FileInfo, date)},
    {CVTFLD_END}};
struct flddef client_ad_fields[] = {
    {CVTFLD_LONG,   1,                offsetof(ClientAd, id)},
    {CVTFLD_SHORT,  TOPIC_DEPTH,      offsetof(ClientAd, topic)},
    {CVTFLD_CHAR,   SUBJECT_SIZE - 1, offsetof(ClientAd, subject)},
    {CVTFLD_CHAR,   UIDSIZ - 1,       offsetof(ClientAd, author)},
    {CVTFLD_DOUBLE, 1,                offsetof(ClientAd, date)},
    {CVTFLD_SHORT,  1,                offsetof(ClientAd, flags)},
    {CVTFLD_LONG,   1,                offsetof(ClientAd, position)},
    {CVTFLD_CHAR,   GCMAXFNM - 1,     offsetof(ClientAd, attachment)},
    {CVTFLD_DOUBLE, 1,                offsetof(ClientAd, client_date)},
    {CVTFLD_SHORT,  1,                offsetof(ClientAd, bid)},
    {CVTFLD_CHAR,   UIDSIZ - 1,       offsetof(ClientAd, bidder)},
    {CVTFLD_CHAR,   0,                offsetof(ClientAd, text)},
    {CVTFLD_END}};
struct flddef parameter_fields[] = {
    {CVTFLD_LONG,   1, offsetof(ClientParameters, flags)},
    {CVTFLD_END}};
char *client_key;
FileInfo file_info;
ClientParameters client_parameters;
char text_buffer[150];
char number_buffer[20];
ClientState *clients;
ClientState *client;

#ifdef GCWINNT
/* 407214 */
#else
/* 4:0000 */
#endif
void init_agent(void)
{
    FILE *file;
#ifdef GCWINNT
    USHORT i;
#else
    unsigned i;
#endif
    register_agent(&infib_agent);
    client_key = stgopt(CSKEY);
    client_parameters.flags = 0;
    if (auction)
        client_parameters.flags |= PARM_AUCTION;
    if ((file = fopen("INFIB.TMP", "wt")) == NULL)
        catastro("ERROR OPENING \"%s\"", "INFIB.TMP");
    for (i = 0; i < topic_count; i++)
        fprintf(file, "%d,%d,%d,%d,%d,%d,%d,\"%s\"\n", topics[i].key[0], topics[i].key[1], topics[i].key[2],
                topics[i].key[3], topics[i].key[4], topics[i].key[5], topics[i].key[6], topics[i].name);
    fclose(file);
    dclmrq(sizeof(RequestState));
    clients = (ClientState *)alcmem(i = nterms * sizeof(ClientState));
    memset(clients, 0, i);
    register_dpkfda("INFIB", "sau:writerec", client_ad_fields);
    register_dpkfda("INFIB", "sau:modrec", client_ad_fields);
}

#ifdef GCWINNT
/* 407378 */
#else
/* 4:019E */
#endif
void agent_read(INT direction, struct saunam *packet_name)
{
    char *name = cnvs2d(packet_name);
    client = &clients[usrnum];
    if (stdchk(client_key) && sameas(packet_name->usrid, usaptr->userid)) {
        if (sameto("sau:parms", name)) {
            rsp2read(packet_name, sizeof(ClientParameters), &client_parameters, parameter_fields);
            return;
        }
        if (sameto("sau:flist", name) && send_attachment_list(packet_name))
            return;
        if (sameto("sau:fi", name)) {
            memset(text_buffer, 0, sizeof(text_buffer));
            strcpy(text_buffer, attachment_path);
            strcat(text_buffer, "\\");
            strcat(text_buffer, skpwht(packet_name->suffix + 2));
            if (send_file_info(packet_name, text_buffer))
                return;
        }
        if (samepato("sauf:fg", name)) {
            memset(text_buffer, 0, sizeof(text_buffer));
            strcpy(text_buffer, attachment_path);
            strcat(text_buffer, "\\");
            strcat(text_buffer, skpwht(packet_name->suffix + 2));
            if (send_file(packet_name, text_buffer))
                return;
        }
        if (samepato("sau:readad", name)) {
            dfaSetBlk(ad_db);
            if (send_ad(packet_name, atol(packet_name->suffix + 7)))
                return;
        }
        if (samepato("sau:readnext", name) && send_next_ad(packet_name, packet_name->suffix + 9))
            return;
        if (sameto("sau:ls ", name)) {
            if (newest_first) {
                if (list_by_date(direction, packet_name))
                    return;
            }
            else {
                if (list_by_number(direction, packet_name))
                    return;
            }
        }
        if (sameto("sau:mdf", name)) {
            rsp2read(packet_name, -1, infib_module.descrp, NULL);
            return;
        }
        if (sameto("sau:usecc", name) && send_card_types())
            return;
        if (sameto("sau:getmsg", name)) {
            setmbk(infib_messages);
            clrprf();
            prfmsg(CCBEGIN, card_charge);
            r2rprf(NULL);
            return;
        }
        if (sameto("sau:keys", name) && send_rights())
            return;
        if (samepato("sauf:getmnu", name) && send_topics(packet_name))
            return;
        if (sameto("sau:exeappid", name) && send_reply_app())
            return;
    }
    rejectreq();
}

#ifdef GCWINNT
/* 4076c0 */
#else
/* 4:0583 */
#endif
void agent_write(struct saunam *packet_name, USHORT length, VOID *value)
{
    char *name;
    client = &clients[usrnum];
    if (stdchk(client_key) && sameas(packet_name->usrid, usaptr->userid)) {
        name = cnvs2d(packet_name);
        if (sameto("sau:writerec", name)) {
            dfaSetBlk(ad_db);
            if (add_ad(packet_name, (ClientAd *)value))
                return;
        }
        if (sameto("sau:modrec", name)) {
            dfaSetBlk(ad_db);
            if (modify_ad(packet_name, atol(packet_name->suffix + 7), (ClientAd *)value))
                return;
        }
        if (samepato("sau:delad", name)) {
            dfaSetBlk(ad_db);
            if (delete_ad(packet_name, atol(packet_name->suffix + 6)))
                return;
        }
        if (sameto("sau:exe", name)) {
            cnvd2s(spr("sa=%s;u:runapp", mmappid), namtmp);
            senddpk(usrnum, mmappid, 3, namtmp, -1, packet_name->suffix + 4, NULL);
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if ((packet_name->flags & 1) && receive_file(packet_name, length, value))
            return;
        if (sameto("sau:uplattdes", name) && describe_attachment(packet_name, length, value))
            return;
        if (sameto("sau:delatt", name) && remove_attachment(packet_name, length, value))
            return;
        if (sameto("sau:setkw", name) && set_keywords((char *)value))
            return;
        if (sameto("sau:log", name)) {
            log_client_action((char *)value);
            rsp2write(1, 0, NULL, NULL);
            return;
        }
        if (sameto("sau:ccorder", name) && card_order((char *)value))
            return;
        if (samepato("sau:bid", name)) {
            dfaSetBlk(ad_db);
            if (place_bid(packet_name))
                return;
        }
    }
    rejectreq();
}

#ifdef GCWINNT
/* 407951 */
#else
/* 4:08F7 */
#endif
void agent_transfer_done(void)
{
    long ad_id;
    char name[GCMAXFNM];
    client = &clients[usrnum];
    if (iswrite()) {
        setFileTm(REQUEST->path, REQUEST->time, REQUEST->date);
        strcpy(name, file_name_part(REQUEST->path, PART_FILE));
        ad_id = atol(name);
        sprintf(text_buffer, "%s %s", l2as(ad_id), name);
        rsp2write(1, -1, text_buffer, NULL);
    }
}

#ifdef GCWINNT
/* 407a1a */
#else
/* 4:09DF */
#endif
void agent_abort(void)
{
    client = &clients[usrnum];
    if (iswrite())
        unlink(REQUEST->path);
}

#ifdef GCWINNT
/* 407a4f */
#else
/* 4:0A2C */
#endif
int send_topics(struct saunam *packet_name)
{
    struct ffblk found;
    if (fnd1st(&found, "INFIB.TMP", 0)) {
        rsp2read(packet_name, -1, "INFIB.TMP", NULL);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 407a97 */
#else
/* 4:0A73 */
#endif
int send_attachment_list(struct saunam *packet_name)
{
    long ad_id;
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    ad_id = atol(skpwrd(packet_name->suffix) + 1);
    attachment.ad_id = ad_id;
    *rsptmp = '\0';
    if (dfaQueryEQ(&attachment, 0)) {
        do {
            dfaAbsRec(&attachment, 0);
            if (attachment.ad_id != ad_id)
                break;
            strupr(attachment.stored);
            strcat(rsptmp, spr("%s\n%s\n %s\t", attachment.name, attachment.description, attachment.stored));
        } while (dfaQueryNX());
#ifdef GCWINNT
        if (*rsptmp == '\0')
            return 0;
        rsp2read(packet_name, -1, rsptmp, NULL);
        return 1;
#else
        if (*rsptmp != '\0') {
            rsp2read(packet_name, -1, rsptmp, NULL);
            return 1;
        }
#endif
    }
    return 0;
}

#ifdef GCWINNT
/* 407b7b */
#else
/* 4:0B9F */
#endif
int send_file_info(struct saunam *packet_name, char *path)
{
    struct ffblk found;
    if (fnd1st(&found, path, 0)) {
        file_info.size = found.ff_fsize;
        file_info.minutes = download_minutes(found.ff_fsize);
        file_info.date = d2vdat(found.ff_fdate, found.ff_ftime);
        rsp2read(packet_name, sizeof(FileInfo), &file_info, file_info_fields);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 407bfd */
#else
/* 4:0C1B */
#endif
int send_file(struct saunam *packet_name, char *path)
{
    struct ffblk found;
    if (fnd1st(&found, path, 0)) {
        rsp2read(packet_name, -1, path, NULL);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 407c42: "sau:ls topic number": subject, position and number of the next ad (direction 1) or the one before */
#else
/* 4:0C66: "sau:ls topic number": subject, position and number of the next ad (direction 1) or the one before */
#endif
int list_by_number(int direction, struct saunam *packet_name)
{
    int found;
    char *parameters;
    AdRecord *ad;
    long position;
    TopicKey key;
    dfaSetBlk(ad_db);
#ifdef GCWINNT
    if (!direction)
        return 0;
    parameters = skpwrd(packet_name->suffix) + 1;
    key.id = 0;
    sscanf(parameters, "%3d%3d%3d%3d%3d%3d%3d %ld", &key.topic[0], &key.topic[1], &key.topic[2],
            &key.topic[3], &key.topic[4], &key.topic[5], &key.topic[6], &key.id);
    ad = (AdRecord *)vdatmp;
    found = direction == 1 ? dfaAcqGT(ad, &key, 8) : dfaAcqLT(ad, &key, 8);
    if (found && same_topic(ad->topic, key.topic, TOPIC_DEPTH)) {
        position = dfaAbs();
        sprintf(text_buffer, "%s\t%ld %ld", ad->subject, position, ad->id);
        strcpy(rsptmp, "");
        strcat(rsptmp, text_buffer);
        *namtmp = *packet_name;
        memset(text_buffer, 0, sizeof(text_buffer));
        strncpy(text_buffer, packet_name->suffix, 24);
        sprintf(number_buffer, "%07ld", ad->id);
        strcat(text_buffer, spr(" %s", number_buffer));
        stzcpy(namtmp->suffix, spr("%s", text_buffer), SFXSIZ);
        if (client->searching & 1) {
            if (has_keywords(client->keywords, ad->text) || has_keywords(client->keywords, ad->subject))
                rsp2read(namtmp, -1, rsptmp, NULL);
            else {
#else
    if (direction) {
        parameters = skpwrd(packet_name->suffix) + 1;
        key.id = 0;
        sscanf(parameters, "%3d%3d%3d%3d%3d%3d%3d %ld", &key.topic[0], &key.topic[1], &key.topic[2],
                &key.topic[3], &key.topic[4], &key.topic[5], &key.topic[6], &key.id);
        ad = (AdRecord *)vdatmp;
        found = direction == 1 ? dfaAcqGT(ad, &key, 8) : dfaAcqLT(ad, &key, 8);
        if (found && same_topic(ad->topic, key.topic, TOPIC_DEPTH)) {
            position = dfaAbs();
            sprintf(text_buffer, "%s\t%ld %ld", ad->subject, position, ad->id);
            strcpy(rsptmp, "");
            strcat(rsptmp, text_buffer);
            *namtmp = *packet_name;
            memset(text_buffer, 0, sizeof(text_buffer));
            strncpy(text_buffer, packet_name->suffix, 24);
            sprintf(number_buffer, "%07ld", ad->id);
            strcat(text_buffer, spr(" %s", number_buffer));
            stzcpy(namtmp->suffix, spr("%s", text_buffer), SFXSIZ);
            if ((client->searching & 1) && !has_keywords(client->keywords, ad->text) &&
                    !has_keywords(client->keywords, ad->subject)) {
#endif
                REQUEST->direction = direction;
#ifdef GCWINNT
                movmem(namtmp, &REQUEST->name, sizeof(struct saunam));
#else
                galmovmem(namtmp, &REQUEST->name, sizeof(struct saunam));
#endif
                cycleme(list_by_number_cycle);
            }
#ifndef GCWINNT
            else
                rsp2read(namtmp, -1, rsptmp, NULL);
            return 1;
#endif
        }
#ifdef GCWINNT
        else
            rsp2read(namtmp, -1, rsptmp, NULL);
        return 1;
    }
    if (direction == 1) {
        cnvd2s("sau:kwdone", namtmp);
        if (qroom(usrnum, 3))
            senddpk(usrnum, infib_agent.appid, 3, namtmp, 0, NULL, NULL);
#else
        if (direction == 1) {
            cnvd2s("sau:kwdone", namtmp);
            if (qroom(usrnum, 3))
                senddpk(usrnum, infib_agent.appid, 3, namtmp, 0, NULL, NULL);
        }
#endif
    }
    return 0;
}

#ifdef GCWINNT
/* 407f02 */
#else
/* 4:0FA9 */
#endif
void list_by_number_cycle(void)
{
    if (!list_by_number(REQUEST->direction, &REQUEST->name))
        rejectreq();
}

#ifdef GCWINNT
/* 407f30: "sau:ls topic date number" */
#else
/* 4:0FE5: "sau:ls topic date number" */
#endif
int list_by_date(int direction, struct saunam *packet_name)
{
    int found;
    char *parameters;
    AdRecord *ad;
    long position;
    TopicDateKey key;
    dfaSetBlk(ad_db);
#ifdef GCWINNT
    if (!direction)
        return 0;
    parameters = skpwrd(packet_name->suffix) + 1;
    key.id = 0;
    key.date = 0;
    sscanf(parameters, "%3d%3d%3d%3d%3d%3d%3d %d %ld", &key.topic[0], &key.topic[1], &key.topic[2],
            &key.topic[3], &key.topic[4], &key.topic[5], &key.topic[6], &key.date, &key.id);
    ad = (AdRecord *)vdatmp;
    found = direction == 1 ? dfaAcqGT(ad, &key, 9) : dfaAcqLT(ad, &key, 9);
    if (found && same_topic(ad->topic, key.topic, TOPIC_DEPTH)) {
        position = dfaAbs();
        sprintf(text_buffer, "%s\t%ld %ld", ad->subject, position, ad->id);
        strcpy(rsptmp, "");
        strcat(rsptmp, text_buffer);
        *namtmp = *packet_name;
        memset(text_buffer, 0, sizeof(text_buffer));
        strncpy(text_buffer, packet_name->suffix, 24);
        sprintf(number_buffer, "%06d %07ld", ad->date, ad->id);
        strcat(text_buffer, spr(" %s", number_buffer));
        stzcpy(namtmp->suffix, spr("%s", text_buffer), SFXSIZ);
        if (client->searching & 1) {
            if (has_keywords(client->keywords, ad->text) || has_keywords(client->keywords, ad->subject))
                rsp2read(namtmp, -1, rsptmp, NULL);
            else {
#else
    if (direction) {
        parameters = skpwrd(packet_name->suffix) + 1;
        key.id = 0;
        key.date = 0;
        sscanf(parameters, "%3d%3d%3d%3d%3d%3d%3d %d %ld", &key.topic[0], &key.topic[1], &key.topic[2],
                &key.topic[3], &key.topic[4], &key.topic[5], &key.topic[6], &key.date, &key.id);
        ad = (AdRecord *)vdatmp;
        found = direction == 1 ? dfaAcqGT(ad, &key, 9) : dfaAcqLT(ad, &key, 9);
        if (found && same_topic(ad->topic, key.topic, TOPIC_DEPTH)) {
            position = dfaAbs();
            sprintf(text_buffer, "%s\t%ld %ld", ad->subject, position, ad->id);
            strcpy(rsptmp, "");
            strcat(rsptmp, text_buffer);
            *namtmp = *packet_name;
            memset(text_buffer, 0, sizeof(text_buffer));
            strncpy(text_buffer, packet_name->suffix, 24);
            sprintf(number_buffer, "%06d %07ld", ad->date, ad->id);
            strcat(text_buffer, spr(" %s", number_buffer));
            stzcpy(namtmp->suffix, spr("%s", text_buffer), SFXSIZ);
            if ((client->searching & 1) && !has_keywords(client->keywords, ad->text) &&
                    !has_keywords(client->keywords, ad->subject)) {
#endif
                REQUEST->direction = direction;
#ifdef GCWINNT
                movmem(namtmp, &REQUEST->name, sizeof(struct saunam));
#else
                galmovmem(namtmp, &REQUEST->name, sizeof(struct saunam));
#endif
                cycleme(list_by_date_cycle);
            }
#ifndef GCWINNT
            else
                rsp2read(namtmp, -1, rsptmp, NULL);
            return 1;
#endif
        }
#ifdef GCWINNT
        else
            rsp2read(namtmp, -1, rsptmp, NULL);
        return 1;
    }
    if (direction == 1) {
        cnvd2s("sau:kwdone", namtmp);
        if (qroom(usrnum, 3))
            senddpk(usrnum, infib_agent.appid, 3, namtmp, 0, NULL, NULL);
#else
        if (direction == 1) {
            cnvd2s("sau:kwdone", namtmp);
            if (qroom(usrnum, 3))
                senddpk(usrnum, infib_agent.appid, 3, namtmp, 0, NULL, NULL);
        }
#endif
    }
    return 0;
}

#ifdef GCWINNT
/* 4081ff */
#else
/* 4:1339 */
#endif
void list_by_date_cycle(void)
{
    if (!list_by_date(REQUEST->direction, &REQUEST->name))
        rejectreq();
}

#ifdef GCWINNT
/* 40822d */
#else
/* 4:1375 */
#endif
int send_ad(struct saunam *packet_name, long id)
{
    AdRecord *ad = (AdRecord *)vdatmp;
    ClientAd *sent = (ClientAd *)rsptmp;
    ad->id = id;
    if (dfaAcqEQ(ad, ad, 0)) {
        to_client(ad, sent);
        rsp2read(packet_name, sizeof(ClientAd) + strlen(((ClientAd *)rsptmp)->text), sent, client_ad_fields);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 40829c: "sau:readnext position,topic older" */
#else
/* 4:142D: "sau:readnext position,topic older" */
#endif
int send_next_ad(struct saunam *packet_name, char *parameters)
{
    AdRecord *ad;
    ClientAd *sent;
    long position;
    int level = 0;
    int upwards;
#ifdef GCWINNT
    SHORT topic[TOPIC_DEPTH];
#else
    int topic[TOPIC_DEPTH];
#endif
    int i;
    dfaSetBlk(ad_db);
    ad = (AdRecord *)vdatmp;
    sent = (ClientAd *)rsptmp;
    sscanf(parameters, "%ld,%d,%d,%d,%d,%d,%d,%d %d", &position, &topic[0], &topic[1], &topic[2], &topic[3],
            &topic[4], &topic[5], &topic[6], &upwards);
    for (i = 0; i < TOPIC_DEPTH; i++) {
        if (topic[i] > 0)
            level++;
    }
    dfaGetAbs(ad, position, level);
    if (upwards ? dfaQueryNX() : dfaQueryPR()) {
        dfaAbsRec(ad, 1);
        if (same_topic(ad->topic, topic, level)) {
#ifdef GCWINNT
            if (client->searching & 1) {
                if (has_keywords(client->keywords, ad->text) || has_keywords(client->keywords, ad->subject)) {
                    to_client(ad, sent);
                    rsp2read(packet_name, sizeof(ClientAd) + strlen(((ClientAd *)rsptmp)->text), sent,
                            client_ad_fields);
                }
                else {
                    *namtmp = *packet_name;
                    memset(text_buffer, 0, sizeof(text_buffer));
                    position = dfaAbs();
                    sprintf(text_buffer, "readnext %ld,%d,%d,%d,%d,%d,%d,%d %d", position, topic[0], topic[1],
                            topic[2], topic[3], topic[4], topic[5], topic[6], upwards);
                    stzcpy(namtmp->suffix, text_buffer, SFXSIZ);
                    movmem(namtmp, &REQUEST->name, sizeof(struct saunam));
                    cycleme(send_next_ad_cycle);
                }
#else
            if ((client->searching & 1) && !has_keywords(client->keywords, ad->text) &&
                    !has_keywords(client->keywords, ad->subject)) {
                *namtmp = *packet_name;
                memset(text_buffer, 0, sizeof(text_buffer));
                position = dfaAbs();
                sprintf(text_buffer, "readnext %ld,%d,%d,%d,%d,%d,%d,%d %d", position, topic[0], topic[1],
                        topic[2], topic[3], topic[4], topic[5], topic[6], upwards);
                stzcpy(namtmp->suffix, text_buffer, SFXSIZ);
                galmovmem(namtmp, &REQUEST->name, sizeof(struct saunam));
                cycleme(send_next_ad_cycle);
#endif
            }
            else {
                to_client(ad, sent);
                rsp2read(packet_name, sizeof(ClientAd) + strlen(((ClientAd *)rsptmp)->text), sent,
                        client_ad_fields);
            }
            return 1;
        }
    }
    return 0;
}

#ifdef GCWINNT
/* 4084da */
#else
/* 4:16B0 */
#endif
void send_next_ad_cycle(void)
{
    if (!send_next_ad(&REQUEST->name, REQUEST->name.suffix + 9))
        rejectreq();
}

#ifdef GCWINNT
/* 408508 */
#else
/* 4:16F0 */
#endif
int receive_file(struct saunam *packet_name, USHORT length, VOID *value)
{
    char *extension;
    long ad_id;
    char number[20];
    char stored[GCMAXFNM];
    if (length) {
        strcpy(number, itemidxd(packet_name->suffix, 1, " "));
        extension = file_name_part(itemidxd(packet_name->suffix, 2, " "), PART_EXTENSION);
#ifdef GCWINNT
        movmem(packet_name, &REQUEST->name, sizeof(struct saunam));
#else
        galmovmem(packet_name, &REQUEST->name, sizeof(struct saunam));
#endif
        strcpy(text_buffer, attachment_path);
        ad_id = atol(number);
        strcpy(stored, new_attachment_name(ad_id, extension));
        strcat(text_buffer, "\\");
        strcat(text_buffer, stored);
#ifdef GCWINNT
        stlcpy(REQUEST->path, text_buffer, MAXPATH);
#else
        stlcpy(REQUEST->path, text_buffer, PATH_SIZE);
#endif
        ok2write(REQUEST->path);
        REQUEST->time = FINFPTR->time;
        REQUEST->date = FINFPTR->date;
    }
    else
        rsp2write(1, 0, NULL, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408646 */
#else
/* 4:186C */
#endif
int describe_attachment(struct saunam *packet_name, USHORT length, VOID *value)
{
    long ad_id;
    char number[20];
    char stored[GCMAXFNM];
    char name[GCMAXFNM];
    strcpy(number, itemidxd(packet_name->suffix, 1, " "));
    ad_id = atol(number);
    strcpy(stored, itemidxd(packet_name->suffix, 2, " "));
    strcpy(name, itemidxd(packet_name->suffix, 3, " "));
    save_attachment(ad_id, name, stored, (char *)value);
    rsp2write(1, 0, NULL, NULL);
    return 1;
}

#ifdef GCWINNT
/* 4086ec */
#else
/* 4:193A */
#endif
int place_bid(struct saunam *packet_name)
{
    AdRecord *ad;
    int bid;
    struct message mail;
    setmbk(infib_messages);
    ad = (AdRecord *)vdatmp;
    ad->id = atol(itemidxd(packet_name->suffix, 1, " "));
    if (!dfaAcqEQ(ad, ad, 0)) {
        prf("N");
        prfmsg(BIDADDEL);
        r2wprf(0);
        return 1;
    }
    bid = atol(itemidxd(packet_name->suffix, 2, " "));
    if (ad->bid >= bid) {
        prf("N");
        prfmsg(BIDCHG, ad->bid);
        r2wprf(0);
        return 1;
    }
    ad->bid = bid;
#ifdef GCWINNT
    movmem(usaptr->userid, ad->bidder, UIDSIZ);
    dfaUpdateV(ad, AD_SIZE(ad));
#else
    galmovmem(usaptr->userid, ad->bidder, UIDSIZ);
    dfaUpdateV(ad, sizeof(AdRecord) + strlen(ad->text));
#endif
    clrprf();
    prfmsg(BIDMAIL, usaptr->userid, bid, ad->subject);
    memset(&mail, 0, sizeof(struct message));
    mail.forum = 0;
    strcpy(mail.to, ad->author);
    strcpy(mail.from, usaptr->userid);
    strcpy(mail.history, "* auction bid *");
    strcpy(mail.topic, "BID");
    simpsnd(&mail, prfbuf, NULL);
    clrprf();
    prf("Y");
    prfmsg(BIDOK);
    r2wprf(1);
    return 1;
}

#ifdef GCWINNT
/* 4088dd */
#else
/* 4:1B6B */
#endif
int delete_ad(struct saunam *packet_name, long id)
{
    AdRecord *ad;
    setmbk(infib_messages);
    ad = (AdRecord *)vdatmp;
    ad->id = id;
    if (!dfaAcqEQ(ad, ad, 0)) {
        prf("N");
        prfmsg(EADNONUM);
        r2wprf(0);
        return 1;
    }
    if (!sameas(ad->author, usaptr->userid) && !(usrptr->flags & MASTER)) {
        prf("N");
        prfmsg(EADNODEL, l2as(ad->id));
        r2wprf(0);
        return 1;
    }
    if (ad->flags & AD_ATTACHMENT) {
        strcpy(text_buffer, attachment_path);
        strcat(text_buffer, ad->attachment);
        unlink(text_buffer);
    }
    dfaDelete();
    prf("Y");
    prfmsg(EADOKDEL);
    r2wprf(1);
    return 1;
}

#ifdef GCWINNT
/* 4089e1 */
#else
/* 4:1CC4 */
#endif
int remove_attachment(struct saunam *packet_name, USHORT length, VOID *value)
{
    long ad_id;
    char number[20];
    char stored[GCMAXFNM];
    char name[GCMAXFNM];
    strcpy(number, itemidxd(packet_name->suffix, 1, " "));
    ad_id = atol(number);
    strcpy(stored, itemidxd(packet_name->suffix, 2, " "));
    strcpy(name, itemidxd(packet_name->suffix, 3, " "));
    delete_attachment(ad_id, name, stored);
    rsp2write(1, 0, NULL, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408a84 */
#else
/* 4:1D8C */
#endif
int set_keywords(char *keywords)
{
    if (*keywords == '\0')
        client->searching = 0;
    else
        client->searching |= 1;
    stzcpy(client->keywords, keywords, KEYWORDS_SIZE - 1);
    rsp2write(1, 0, NULL, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408ad1 */
#else
/* 4:1DEA */
#endif
int send_card_types(void)
{
    *rsptmp = '\0';
    if (accept_visa)
        add_item(rsptmp, "Visa");
    if (accept_mastercard)
        add_item(rsptmp, "Mastercard");
    if (accept_amex)
        add_item(rsptmp, "American Express");
    if (*rsptmp == '\0')
        return 0;
    rsp2read(NULL, -1, rsptmp, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408b63 */
#else
/* 4:1EB4 */
#endif
int send_rights(void)
{
    short rights;
    setmbk(infib_messages);
    rights = 0;
    if (hasmkey(PLACEKEY))
        rights |= MAY_PLACE_ADS;
    if (hasmkey(RSPKEY))
        rights |= MAY_REPLY;
    rsp2read(NULL, sizeof(short), &rights, shortFDA);
    return 1;
}

#ifdef GCWINNT
/* 408bb9 */
#else
/* 4:1F1D */
#endif
int send_reply_app(void)
{
    sprintf(rsptmp, "%s\t%s", reply_appid, reply_command);
    rsp2read(NULL, -1, rsptmp, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408bf8 */
#else
/* 4:1F86 */
#endif
char *add_item(char *list, char *item)
{
    if (*list != '\0')
        strcat(list, "\t");
    return strcat(list, item);
}

#ifdef GCWINNT
/* 408c21 */
#else
/* 4:1FC5 */
#endif
int card_order(char *order)
{
    struct {
        char name[30];
        char type;
        char number[20];
        char expires[5];
#ifndef GCWINNT
        char type_text[6];
        char ad[10];
#endif
    } card;
#ifdef GCWINNT
    char ad[10];
    char type_text[6];
    strcpy(ad, itemidx(order, 0));
    strcpy(type_text, itemidx(order, 1));
    card.type = type_text[0];
#else
    strcpy(card.ad, itemidx(order, 0));
    strcpy(card.type_text, itemidx(order, 1));
    card.type = card.type_text[0];
#endif
    strcpy(card.name, itemidx(order, 2));
    strcpy(card.number, itemidx(order, 3));
    strcpy(card.expires, itemidx(order, 4));
#ifdef GCWINNT
    log_card_order(ad, card.type, card.name, card.number, card.expires, card_charge);
#else
    log_card_order(card.ad, card.type, card.name, card.number, card.expires, card_charge);
#endif
    rsp2write(1, 0, NULL, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408ce5 */
#else
/* 4:20BD */
#endif
int add_ad(struct saunam *packet_name, ClientAd *received)
{
    AdRecord *ad;
    char *extension;
    ad = (AdRecord *)vdatmp;
    ad->id = next_ad_id();
    from_client(ad, received);
    ad->date = today();
    if (ad->flags & AD_ATTACHMENT) {
        extension = file_name_part(ad->attachment, PART_EXTENSION);
#ifdef GCWINNT
        if (*extension == '\0')
            strcpy(ad->attachment, spr("%ld.ATT", ad->id));
        else
            strcpy(ad->attachment, spr("%ld%s", ad->id, extension));
#else
        strcpy(ad->attachment, *extension == '\0' ? spr("%ld.ATT", ad->id) : spr("%ld%s", ad->id, extension));
#endif
    }
#ifdef GCWINNT
    movmem(usaptr->userid, ad->author, UIDSIZ);
    dfaInsertV(ad, AD_SIZE(ad));
#else
    galmovmem(usaptr->userid, ad->author, UIDSIZ);
    dfaInsertV(ad, sizeof(AdRecord) + strlen(ad->text));
#endif
    odedcrd(usrnum, ad_charge, 0, 1);
    strcpy(rsptmp, spr("%ld", ad->id));
    rsp2write(1, -1, rsptmp, NULL);
    return 1;
}

#ifdef GCWINNT
/* 408def */
#else
/* 4:2241 */
#endif
int modify_ad(struct saunam *packet_name, long id, ClientAd *received)
{
    AdRecord *ad;
    char *extension;
    ad = (AdRecord *)vdatmp;
    ad->id = id;
    from_client(ad, received);
    if (dfaAcqEQ(ad, ad, 0)) {
        from_client(ad, received);
        if (ad->flags & AD_ATTACHMENT) {
            extension = file_name_part(ad->attachment, PART_EXTENSION);
#ifdef GCWINNT
            if (*extension == '\0')
                strcpy(ad->attachment, spr("%ld.ATT", ad->id));
            else
                strcpy(ad->attachment, spr("%ld%s", ad->id, extension));
#else
            strcpy(ad->attachment, *extension == '\0' ? spr("%ld.ATT", ad->id) : spr("%ld%s", ad->id, extension));
#endif
        }
#ifdef GCWINNT
        dfaUpdateV(ad, AD_SIZE(ad));
#else
        dfaUpdateV(ad, sizeof(AdRecord) + strlen(ad->text));
#endif
        strcpy(rsptmp, spr("%ld", ad->id));
        rsp2write(1, -1, rsptmp, NULL);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 408ee6 */
#else
/* 4:23AE */
#endif
ClientAd *to_client(AdRecord *ad, ClientAd *sent)
{
    int i;
    sent->position = dfaAbs();
    sent->id = ad->id;
    for (i = 0; i < TOPIC_DEPTH; i++)
        sent->topic[i] = ad->topic[i];
    c2bcpy(sent->subject, ad->subject, SUBJECT_SIZE - 1);
    c2bcpy(sent->author, ad->author, UIDSIZ - 1);
    sent->date = d2vdat(ad->date, 0);
    c2bcpy(sent->attachment, ad->attachment, GCMAXFNM - 1);
    strcpy(sent->text, ad->text);
    sent->client_date = ad->client_date ? d2vdat(ad->client_date, ad->client_time) : 0.0;
    sent->bid = ad->bid;
    c2bcpy(sent->bidder, ad->bidder, UIDSIZ - 1);
    sent->flags = ad->flags;
    stpans(sent->text);
    return sent;
}

#ifdef GCWINNT
/* 408fea */
#else
/* 4:251C */
#endif
AdRecord *from_client(AdRecord *ad, ClientAd *received)
{
    int i;
    for (i = 0; i < TOPIC_DEPTH; i++)
        ad->topic[i] = received->topic[i];
    b2ccpy(ad->subject, received->subject, SUBJECT_SIZE);
    b2ccpy(ad->attachment, received->attachment, GCMAXFNM);
    b2ccpy(ad->bidder, received->bidder, UIDSIZ);
    ad->client_date = received->client_date != 0.0 ? v2ddat(received->client_date) : 0;
    ad->client_time = received->client_date != 0.0 ? v2dtim(received->client_date) : 0;
    ad->bid = received->bid;
    strcpy(ad->text, received->text);
    ad->flags = received->flags;
    return ad;
}

#ifdef GCWINNT
/* 4090e2 */
#else
/* 4:266B */
#endif
int download_minutes(long size)
{
    long seconds = 70;
    seconds *= usrptr->baud;
    if (size < 2000000L)
        seconds = (1000 * size + (seconds >> 1)) / seconds;
    else {
#ifdef GCWINNT
        seconds = seconds / 1000;
#else
        seconds /= 1000;
#endif
        seconds = (size + (seconds >> 1)) / seconds;
    }
#ifdef GCWINNT
    return seconds < 60 ? 0 : (USHORT)seconds / 60L;
#else
    return seconds < 60 ? 0 : (unsigned)seconds / 60L;
#endif
}

#ifdef GCWINNT
/* 409142 */
#else
/* 4:2737 */
#endif
void log_client_action(char *action)
{
    FILE *file;
    if (log_file == NULL)
        return;
    if ((file = fopen(log_file, "aa")) != NULL) {
        fprintf(file, "%-5.5s,%s,\"%s\",", nctime(now()), ncdate(today()), usaptr->userid);
        fprintf(file, "%s\n", action);
        fclose(file);
    }
}
