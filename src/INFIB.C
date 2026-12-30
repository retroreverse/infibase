#ifdef GCWINNT
/* INFIB.C: InfiBase 9.00, a message and classified-ad database for Worldgroup NT (infib.DLL).
 * This file has the terminal side.  The comment above each function is its address in the DLL. */
#else
/* INFIB.C: InfiBase 9.00, a message and classified-ad database for Worldgroup 3 (INFIB.DLL).
 * This file has the terminal side.  The comment above each function is its segment:offset in the DLL. */
#endif
#include "gcomm.h"
#include "majorbbs.h"
#include "filexfer.h"
#include "infibmsg.h"
#ifndef GCWINNT
#define INFIB_GLOBALS
#endif
#include "infib.h"

int topic_count = 0;
struct module infib_module = {"", module_logon, module_input, module_status, 0, 0, 0, module_midnight,
        module_delete_user, module_shutdown};
int registered = 0;
long highest_id;
TopicInfo *topics;
TopicFields *topic_fields;
TopicForms *topic_forms;
int module_number;
int substate;
DFAFILE *ad_db;
DFAFILE *alert_db;
DFAFILE *attachment_db;
int ad_lifetime;                            /* in days; -1: for ever */
int answer_required;
int newest_first;
int indent_width;
int edit_in_form;                           /* open the editor on the form, do not ask field by field */
int ad_charge;
int reply_charge;
int credit_rate;
int allow_attachments;
int anonymous;
int skip_main_menu;
int go_to_text;
int autosave;
int entry_beep;
int allow_form_exit;
int prompt_for_reply;
int quote_in_reply;
int accept_visa;
int accept_mastercard;
int accept_amex;
int unused_option;
int auction;
char *attachment_path;
char *log_file;
char *card_charge;
char *card_file;
char *reply_appid;
char *reply_command;
HMCVFILE infib_messages;
int text_size;
char file_path[PATH_SIZE];
int transfer_started;
char *activation_code;
char *data_path;
TopicKey search_key;

#ifdef GCWINNT
/* 40115c */
#else
/* 2:0000 */
#endif
void EXPORT init__infib(void)
{
    char path[80];
    stzcpy(infib_module.descrp, gmdnam("INFIB.MDF"), MNMSIZ);
    module_number = register_module(&infib_module);
    infib_messages = opnmsg("INFIBASE.MCV");
    strip_backslash(data_path = stgopt(DATAPATH));
    text_size = outbsz <= 2048 ? outbsz - 128 : outbsz - 384;
    dclvda(sizeof(Session) + text_size);
    memset(path, 0, 80);
    strcpy(path, data_path);
    strcat(path, "\\");
    strcat(path, "INFIB.DAT");
    ad_db = dfaOpen(path, sizeof(AdRecord) + text_size, NULL);
    memset(path, 0, 80);
    strcpy(path, data_path);
    strcat(path, "\\");
    strcat(path, "INFIBUSR.DAT");
    alert_db = dfaOpen(path, sizeof(AlertRecord), NULL);
    memset(path, 0, 80);
    strcpy(path, data_path);
    strcat(path, "\\");
    strcat(path, "INFIBATT.DAT");
    attachment_db = dfaOpen(path, sizeof(AttachmentRecord), NULL);
    activation_code = stgopt(ACTVCODE);
    skip_main_menu = ynopt(SKIPMAIN);
    ad_lifetime = numopt(EADLIF, -1, 32767);
    ad_charge = numopt(CHG4AD, -32767, 32767);
    reply_charge = numopt(CHG4RSP, -32767, 32767);
    credit_rate = numopt(EADCCR, 0, 32767);
    indent_width = numopt(INDENT, 0, 40);
    answer_required = ynopt(EADRANS);
    newest_first = ynopt(LISTDESC);
    edit_in_form = ynopt(DIR2ED);
    anonymous = ynopt(ANONYMS);
    autosave = ynopt(AUTOSAVE);
    allow_form_exit = ynopt(LETYOUX);
    entry_beep = numopt(ENTRBEL, 0, 2000);
    go_to_text = ynopt(GO2BODY);
    log_file = stgopt(LOGFILE);
    allow_attachments = ynopt(ALWATT);
    if (allow_attachments) {
        strip_backslash(attachment_path = stgopt(IBFILES));
        mkdir(attachment_path);
    }
    prompt_for_reply = ynopt(PRMTRPLY);
    quote_in_reply = ynopt(QUOTRPLY);
    accept_visa = ynopt(USEVISA);
    accept_mastercard = ynopt(USEMC);
    accept_amex = ynopt(USEAMEX);
    auction = ynopt(AUCTION);
    card_file = stgopt(CCFILE);
    card_charge = stgopt(CCAMT);
    reply_appid = stgopt(EXEAPPID);
    reply_command = stgopt(EXEAPPCM);
    load_topics();
    registered = check_activation("INFIB", activation_code);
    if (!registered)
        shocst(spr("%s %s UNREGISTERED", "INFIBASE", "9.00"), " ");
    else
        shocst(spr("%s %s", "INFIBASE", "9.00"), " ");
    if (!registered) {
        dfaSetBlk(ad_db);
        if (dfaQueryLO(0)) {
            do {
                dfaAbsRec(NULL, 0);
                dfaDelete();
            } while (dfaQueryNX());
        }
    }
    init_agent();
    rtkick(1, prepare_ad_numbers);
    if (sameas(bturno, "97649345"))
        globalcmd(getem_command);
}

#ifdef GCWINNT
/* 4015c4 */
#else
/* 2:044A */
#endif
void prepare_ad_numbers(void)
{
    find_highest_id();
}

#ifdef GCWINNT
/* 4015ca: on the BBS with that registration number only, "/getem" shows anybody the Sysop's password */
#else
/* 2:045B: on the BBS with that registration number only, "/getem" shows anybody the Sysop's password */
#endif
INT getem_command(void)
{
    struct usracc *account;
    if (margc == 1 && sameas(margv[0], "/getem")) {
        dfaSetBlk(accbb);
        dfaAcqEQ(vdatmp, "Sysop", 0);
        account = (struct usracc *)vdatmp;
        prf("Ok to edit %s\r", account->psword);
        outprf(usrnum);
        return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 401646 */
#else
/* 2:0514 */
#endif
void strip_backslash(char *path)
{
    int last;
    if (path[last = strlen(path) - 1] == '\\')
        path[last] = '\0';
}

#ifdef GCWINNT
/* 401666 */
#else
/* 2:054F */
#endif
GBOOL module_logon(void)
{
    int i;
    long last_ad;
    dfaSetBlk(alert_db);
    if (!dfaQueryEQ(usaptr->userid, 0))
        return 0;
    dfaAbsRec(&SESSION->alert, 0);
    SESSION->level = SESSION->alert.level;
    for (i = 0; i < TOPIC_DEPTH; i++)
        SESSION->topic[i] = SESSION->alert.topic[i];
    last_ad = newest_ad();
    prf("infib_alrt(): lastad = %s\n", l2as(last_ad));
    if (same_topic(AD.topic, SESSION->alert.topic, SESSION->alert.level) && AD.id > SESSION->alert.last_ad) {
        setmbk(infib_messages);
        prfmsg(EADANEW, topic_name());
        outprf(usrnum);
    }
    return 0;
}

#ifdef GCWINNT
/* 40176d */
#else
/* 2:06CA */
#endif
GBOOL module_input(void)
{
    int i;
    setmbk(infib_messages);
    dfaSetBlk(ad_db);
    substate = usrptr->substt;
    usrptr->crdrat = credit_rate;
    transfer_started = 0;
    if (usrptr->flags & INJOIP)
        prfmsg(substate);
    else {
        chkdft(SESSION->default_char);
        if (margc == 0 && substate != EADRDA && substate != TEMPLATE && substate != RTEMPLAT &&
                substate != LISTING && substate != ENDOFTXT && substate != KWSRCH && !SESSION->edit_state) {
            if (substate == EADTMENU)
                show_topics();
            else
                prfmsg(substate);
        }
        else if (margc == 1 && inplen == 1 && (toupper(margv[0][0]) == 'X' || toupper(margv[0][0]) == 'Q')) {
            if ((substate == TEMPLATE || substate == RTEMPLAT) && !allow_form_exit) {
                prfmsg(EADNOX);
                prompt_field();
                outprf(usrnum);
                return 1;
            }
            if (substate == PMTDL) {
                prfmsg(substate = EADRSQ);
                SESSION->default_char = getdft();
                usrptr->substt = substate;
                outprf(usrnum);
                return 1;
            }
            SESSION->flags &= ~SEARCHING;
            SESSION->flags &= ~IN_LISTING;
            if (substate == EADRPRMT || sameas(margv[0], "Q") ||
                    (substate == EADTMENU && skip_main_menu && SESSION->level == 0)) {
                if (SESSION->flags & ALERT_SET) {
                    dfaSetBlk(alert_db);
                    if ((SESSION->flags & ALERT_CHANGED) && dfaQueryEQ(usaptr->userid, 0)) {
                        dfaAbsRec(NULL, 0);
#ifdef GCWINNT
                        movmem(usaptr->userid, SESSION->alert.userid, UIDSIZ);
#else
                        galmovmem(usaptr->userid, SESSION->alert.userid, UIDSIZ);
#endif
                        dfaUpdate(&SESSION->alert);
                        SESSION->flags &= ~ALERT_CHANGED;
                    }
                }
                prfmsg(EADMAINX);
                return 0;
            }
            SESSION->edit_state = 0;
            btumil(usrnum, 127);
            if (SESSION->level > 0) {
                SESSION->topic[--SESSION->level] = 0;
                show_topics();
                substate = EADTMENU;
            }
            else
                back_to_menu();
        }
        else if (margc == 0 && substate == LISTING && (SESSION->flags & AT_LAST_PAGE)) {
            SESSION->flags &= ~IN_LISTING;
            SESSION->flags &= ~AT_LAST_PAGE;
            if (SESSION->level > 0) {
                SESSION->topic[--SESSION->level] = 0;
                show_topics();
                substate = EADTMENU;
            }
            else
                back_to_menu();
        }
        else if (margc == 1 && toupper(margv[0][0]) == 'T' && (substate == LISTING || substate == EADTMENU)) {
            SESSION->flags &= ~IN_LISTING;
            cncchr();
            usrptr->flags &= ~X2MAIN;
            SESSION->level = 0;
            for (i = 0; i < TOPIC_DEPTH; i++)
                SESSION->topic[i] = 0;
            substate = EADTMENU;
            show_topics();
        }
        else if (usrptr->pfnacc > 12) {
            btuinj(usrnum, 1);
            return 1;
        }
        else if (pfnlvl > 2)
            show_error(EADPFN2, NULL);
        else if (pfnlvl == 2)
            show_error(EADPFN1, NULL);
        else {
            do {
                bgncnc();
                if (!SESSION->edit_state)
                    btumil(usrnum, 127);
                switch (substate) {
                case 0:
                    cncchr();
                    usrptr->flags &= ~X2MAIN;
                    SESSION->level = 0;
                    for (i = 0; i < TOPIC_DEPTH; i++)
                        SESSION->topic[i] = 0;
                    if (skip_main_menu) {
                        substate = EADTMENU;
                        show_topics();
                    }
                    else {
                        prfmsg(EADINTRO);
                        prfmsg(usrptr->flags & MASTER ? EADSMENU : EADMENU);
                        substate = EADRPRMT;
                    }
                    SESSION->flags &= ~ALERT_CHANGED;
                    dfaSetBlk(alert_db);
                    if (dfaAcqEQ(&SESSION->alert, usaptr->userid, 0))
                        SESSION->flags |= ALERT_SET;
                    break;
                case EADRPRMT:
                    main_menu_input();
                    break;
                case EADTMENU:
                    topic_input();
                    break;
                case EADRDA:
                    read_number_input();
                    break;
                case EADSCN:
                    scan_input();
                    break;
                case PMTDL:
                    download_name_input();
                    break;
                case EADRSQ:
                    reply_question_input();
                    break;
                case EADATT:
                case EADATT2:
                    attachment_question_input();
                    break;
                case PMTATT:
                    attachment_name_input();
                    break;
                case PMTATTDS:
                    attachment_description_input();
                    break;
                case EADMOD:
                    modify_input();
                    break;
                case EADDEL:
                case EADDEL2:
                    delete_input();
                    break;
                case HOW2MENU:
                    help_input();
                    break;
                case EADEXMPT:
                    exempt_input();
                    break;
                case TEMPLATE:
                    ad_form_input();
                    break;
                case RTEMPLAT:
                    reply_form_input();
                    break;
                case LISTING:
                    listing_input();
                    break;
                case ENDOFTXT:
                    list_page(0);
                    prompt_listing();
                    break;
                case KWPMT:
                    keyword_input();
                    break;
                case KWSRCH:
                    abort_search();
                    break;
                case CCTYPE:
                case CCNAME:
                case CCNUM:
                case CCEXPDAT:
                case CCCOMMT:
                    card_input();
                    break;
                default:
                    prf("SUBSTT ERROR\r");
                }
                if (transfer_started) {
                    outprf(usrnum);
                    cncall();
                    return 1;
                }
            } while (!endcnc());
        }
    }
    SESSION->default_char = getdft();
    if (!SESSION->edit_state) {
        outprf(usrnum);
        usrptr->substt = substate;
    }
    return 1;
}

#ifdef GCWINNT
/* 401e39 */
#else
/* 2:0E49 */
#endif
void main_menu_input(void)
{
    switch (cncchr()) {
    case 'H':
        prfmsg(substate = HOW2MENU);
        break;
    case 'S':
        substate = EADTMENU;
        show_topics();
        break;
    case 'M':
        prfmsg(substate = EADMOD);
        break;
    case 'D':
        prfmsg(substate = EADDEL);
        break;
    case 'E':
        if (usrptr->flags & MASTER)
            prfmsg(substate = EADEXMPT);
        break;
    case '!':
        dump_topics();
        break;
    case '?':
        prfmsg(EADMENU);
        break;
    default:
        show_error(EADNOOPT, NULL);
    }
}

#ifdef GCWINNT
/* 401ef9 */
#else
/* 2:0EEE */
#endif
void topic_input(void)
{
    int found;
    int i;
    int choice;
#ifdef GCWINNT
    if (sameas(margv[0], "?")) {
        prfmsg(EADCHLP);
        show_topics();
    }
    else if (isdigit(nxtcmd[0])) {
#else
    if (sameas(margv[0], "?"))
        goto help;
    if (isdigit(nxtcmd[0])) {
#endif
        choice = cncint();
#ifdef GCWINNT
        if (!SESSION->choices)
            show_error(EADNOOPT, NULL);
        else if (choice > SESSION->choices) {
            prfmsg(EADINRG, SESSION->choices);
            show_topics();
        }
        else {
            found = 0;
            SESSION->topic[SESSION->level++] = choice;
            for (i = 0; i < topic_count; i++) {
                if (topics[i].depth == SESSION->level && same_topic(topics[i].key, SESSION->topic, TOPIC_DEPTH)) {
                    found = 1;
                    break;
#else
        if (SESSION->choices) {
            if (SESSION->choices >= choice) {
                found = 0;
                SESSION->topic[SESSION->level++] = choice;
                for (i = 0; i < topic_count; i++) {
                    if (topics[i].depth == SESSION->level &&
                            same_topic(topics[i].key, SESSION->topic, TOPIC_DEPTH)) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    SESSION->topic[--SESSION->level] = 0;
                    prfmsg(EADINRG, SESSION->choices);
#endif
                }
            }
#ifdef GCWINNT
            if (!found) {
                SESSION->topic[--SESSION->level] = 0;
                prfmsg(EADINRG, SESSION->choices);
                show_topics();
            }
#endif
            else
#ifdef GCWINNT
                show_topics();
#else
                prfmsg(EADINRG, SESSION->choices);
        show_all:
            show_topics();
#endif
        }
#ifndef GCWINNT
        else
            show_error(EADNOOPT, NULL);
#endif
    }
    else {
        dfaSetBlk(ad_db);
        switch (cncchr()) {
        case 'R':
#ifdef GCWINNT
            if (has_access(ACCESS_READ)) {
#else
            if (!has_access(ACCESS_READ))
                goto no_access;
            else {
#endif
                if (go_to_text) {
                    if (!newest_ad()) {
                        substate = EADTMENU;
                        show_error(EADNOADS, NULL);
                    }
                    else {
                        dfaAbsRec(&AD, 1);
                        if (!same_topic(AD.topic, SESSION->topic, SESSION->level))
                            show_error(EADNOADS, NULL);
                        else {
                            show_ad(1);
                            if (prompt_for_reply) {
                                if (AD.flags & AD_ATTACHMENT)
                                    prompt_download(AD.id);
                                else
                                    prfmsg(substate = EADRSQ);
                            }
                            else
                                prfmsg(substate = EADSCN);
                        }
                    }
                }
                else
                    prfmsg(substate = EADRDA);
            }
#ifdef GCWINNT
            else
                show_error(EADNOACS, NULL);
#endif
            break;
        case 'L':
#ifdef GCWINNT
            if (has_access(ACCESS_LIST))
                begin_listing();
            else
                show_error(EADNOACS, NULL);
#else
            if (!has_access(ACCESS_LIST))
                goto no_access;
            begin_listing();
#endif
            break;
        case 'K':
#ifdef GCWINNT
            if (has_access(ACCESS_READ)) {
                prfmsg(substate = KWPMT);
                btumil(usrnum, KEYWORDS_SIZE - 1);
            }
            else
                show_error(EADNOACS, NULL);
#else
            if (!has_access(ACCESS_READ))
                goto no_access;
            prfmsg(substate = KWPMT);
            btumil(usrnum, KEYWORDS_SIZE - 1);
#endif
            break;
        case 'D':
#ifdef GCWINNT
            if (!SESSION->choices)
                prfmsg(substate = EADDEL2);
            else {
                prfmsg(EADCHLP);
                show_topics();
            }
#else
            if (SESSION->choices)
                goto help;
            prfmsg(substate = EADDEL2);
#endif
            break;
        case 'E':
            if (!has_access(ACCESS_WRITE))
#ifdef GCWINNT
                show_error(EADNOACS, NULL);
            else if (!SESSION->choices) {
                if (!hasmkey(PLACEKEY) || !tstcrd(ad_charge))
                    show_message(1, EADNOLIV, NULL);
                else {
                    SESSION->card_type = ' ';
                    if (accept_visa || accept_mastercard || accept_amex) {
                        prfmsg(CCBEGIN, card_charge);
                        prfmsg(CCTYPEH);
                        if (accept_visa)
                            prfmsg(CCTYPED, 'V', "Visa");
                        if (accept_mastercard)
                            prfmsg(CCTYPED, 'M', "Mastercard");
                        if (accept_amex)
                            prfmsg(CCTYPED, 'A', "American Express");
                        prfmsg(substate = CCTYPE);
                    }
                    else
                        begin_ad();
                }
#else
                goto no_access;
            if (SESSION->choices)
                goto help;
            if (!hasmkey(PLACEKEY) || !tstcrd(ad_charge)) {
                show_message(1, EADNOLIV, NULL);
                break;
#endif
            }
#ifdef GCWINNT
            else {
                prfmsg(EADCHLP);
                show_topics();
#else
            SESSION->card_type = ' ';
            if (accept_visa || accept_mastercard || accept_amex) {
                prfmsg(CCBEGIN, card_charge);
                prfmsg(CCTYPEH);
                if (accept_visa)
                    prfmsg(CCTYPED, 'V', "Visa");
                if (accept_mastercard)
                    prfmsg(CCTYPED, 'M', "Mastercard");
                if (accept_amex)
                    prfmsg(CCTYPED, 'A', "American Express");
                prfmsg(substate = CCTYPE);
#endif
            }
#ifdef GCWINNT
            break;
        case 'A':
            if (has_access(ACCESS_ALERT))
                toggle_alert();
#endif
            else
#ifdef GCWINNT
                show_error(EADNOACS, NULL);
#else
                begin_ad();
            break;
        help:
            prfmsg(EADCHLP);
            goto show_all;
        case 'A':
            if (has_access(ACCESS_ALERT)) {
                toggle_alert();
                break;
            }
        no_access:
            show_error(EADNOACS, NULL);
#endif
            break;
        case 'M':
            prfmsg(substate = EADMOD);
            break;
        case 'O':
            search_key.id = 0;
            for (i = 0; i < TOPIC_DEPTH; i++)
                search_key.topic[i] = SESSION->topic[i];
            found = dfaAcqGT(&AD, &search_key, 8);
            while (found) {
                show_subject();
                search_key.id = AD.id;
                found = dfaAcqGT(&AD, &search_key, 8);
                if (!same_topic(AD.topic, search_key.topic, TOPIC_DEPTH))
                    break;
            }
            break;
        default:
            show_error(EADNOOPT, NULL);
        }
    }
}

#ifdef GCWINNT
/* 40247a */
#else
/* 2:1426 */
#endif
void read_number_input(void)
{
    dfaSetBlk(ad_db);
#ifdef GCWINNT
    if (sameas(margv[0], "?")) {
#else
    if (sameas(margv[0], "?"))
#endif
        show_error(HOW2READ, NULL);
#ifdef GCWINNT
        return;
    }
    if (margc == 0 || !isdigit(nxtcmd[0])) {
        if (!newest_ad()) {
            substate = EADTMENU;
            show_error(EADNOADS, NULL);
            return;
#else
    else if (margc == 0 || !isdigit(nxtcmd[0])) {
        if (newest_ad()) {
            dfaAbsRec(&AD, 1);
            if (same_topic(AD.topic, SESSION->topic, SESSION->level))
                goto show;
#endif
        }
#ifdef GCWINNT
        dfaAbsRec(&AD, 1);
        if (!same_topic(AD.topic, SESSION->topic, SESSION->level)) {
            substate = EADTMENU;
            show_error(EADNOADS, NULL);
            return;
        }
#else
        substate = EADTMENU;
        show_error(EADNOADS, NULL);
#endif
    }
    else {
        AD.id = cnclon();
#ifdef GCWINNT
        if (!dfaAcqEQ(&AD, &AD, 0)) {
#else
        if (!dfaAcqEQ(&AD, &AD, 0))
#endif
            show_error(EADNONUM, NULL);
#ifdef GCWINNT
            return;
        }
        show_ad(0);
        if (prompt_for_reply) {
#else
        else {
            show_ad(0);
            if (!prompt_for_reply)
                goto scan;
#endif
            if (AD.flags & AD_ATTACHMENT)
                prompt_download(AD.id);
            else
                prfmsg(substate = EADRSQ);
        }
#ifdef GCWINNT
        else
            prfmsg(substate = EADSCN);
        return;
#endif
    }
#ifndef GCWINNT
    return;
show:
#endif
    show_subject();
#ifndef GCWINNT
scan:
#endif
    prfmsg(substate = EADSCN);
}

#ifdef GCWINNT
/* 402627 */
#else
/* 2:15D0 */
#endif
void scan_input(void)
{
    dfaSetBlk(ad_db);
    dfaGetAbs(&AD, SESSION->position, SESSION->level);
    switch (cncchr()) {
    case 'P':
        if (!dfaQueryNX())
            show_error(EADBEG, NULL);
        else {
            dfaAbsRec(&AD, 1);
            if (!same_topic(AD.topic, SESSION->topic, SESSION->level))
                show_error(EADBEG, NULL);
            else if (SESSION->flags & SEARCHING) {
                SESSION->flags &= ~TO_OLDER;
                begin_search();
            }
            else {
                if (go_to_text)
                    show_ad(1);
                else
                    show_subject();
                prfmsg(EADSCN);
            }
        }
        break;
    case 'N':
        if (!dfaQueryPR())
            show_error(EADEND, NULL);
        else {
            dfaAbsRec(&AD, 1);
            if (!same_topic(AD.topic, SESSION->topic, SESSION->level))
                show_error(EADEND, NULL);
            else if (SESSION->flags & SEARCHING) {
                SESSION->flags |= TO_OLDER;
                begin_search();
            }
            else {
                if (go_to_text)
                    show_ad(1);
                else
                    show_subject();
                prfmsg(EADSCN);
            }
        }
        break;
    case 'R':
        show_ad(go_to_text);
        if (!has_access(ACCESS_REPLY))
            prfmsg(EADSCN);
        else if (prompt_for_reply) {
            if (AD.flags & AD_ATTACHMENT)
                prompt_download(AD.id);
            else
                prfmsg(substate = EADRSQ);
        }
        else
            prfmsg(substate = EADSCN);
        break;
    case 'E':
        if (!has_access(ACCESS_REPLY))
            show_error(EADNOACS, NULL);
        else if (!hasmkey(RSPKEY) || !tstcrd(reply_charge)) {
            if (SESSION->flags & IN_LISTING) {
                prfmsg(EADNOLIV);
                list_page(0);
                prompt_listing();
            }
            else {
                prfmsg(EADNOLIV);
                prfmsg(substate = EADSCN);
            }
        }
        else
            begin_reply();
        break;
    case 'D':
        if (AD.flags & AD_ATTACHMENT)
            prompt_download(AD.id);
        else
            show_error(EADNOFIL, NULL);
        break;
    default:
        show_error(EADNOOPT, NULL);
    }
}

#ifdef GCWINNT
/* 402952 */
#else
/* 2:18D7 */
#endif
void download_name_input(void)
{
    AttachmentRecord attachment;
    dfaSetBlk(attachment_db);
    attachment.ad_id = AD.id;
    stzcpy(attachment.name, cncall(), GCMAXFNM);
    if (dfaAcqEQ(&attachment, &attachment, 1)) {
        dfaRstBlk();
        start_download(attachment.stored);
    }
    else {
        dfaRstBlk();
        show_error(PMTDLERR, NULL);
    }
}

#ifdef GCWINNT
/* 4029c9 */
#else
/* 2:196B */
#endif
void start_download(char *stored)
{
    stzcpy(AD.attachment, stored, GCMAXFNM);
    if (ftgnew()) {
        strcpy(ftgptr->tagspc, stored);
        ftgptr->flags = 0;
        ftgptr->tshndl = download_handler;
    }
    ftgsbm("?");
    transfer_started = 1;
    log_action("DL");
}

#ifdef GCWINNT
/* 402a40 */
#else
/* 2:1A06 */
#endif
void reply_question_input(void)
{
    switch (cncyesno()) {
    case 'Y':
        if (!hasmkey(RSPKEY) || !tstcrd(reply_charge)) {
            if (SESSION->flags & IN_LISTING) {
                prfmsg(EADNOLIV);
                list_page(0);
                prompt_listing();
                return;
            }
            prfmsg(EADNOLIV);
            prfmsg(substate = EADSCN);
            return;
        }
        begin_reply();
        return;
    case 'N':
        if (SESSION->flags & IN_LISTING) {
            list_page(0);
            prompt_listing();
            return;
        }
        prfmsg(substate = EADSCN);
        return;
    default:
        show_error(EADYORN, NULL);
    }
}

#ifdef GCWINNT
/* 402aeb */
#else
/* 2:1AAA */
#endif
void begin_reply(void)
{
    int skipped;
    int topic;
    int editor_flags = 0;
    char subject[TPCSIZ];
    SESSION->reply_ad = AD.id;
#ifdef GCWINNT
    movmem(AD.author, SESSION->reply_to, UIDSIZ);
    movmem(AD.subject, subject, TPCSIZ);
#else
    galmovmem(AD.author, SESSION->reply_to, UIDSIZ);
    galmovmem(AD.subject, subject, TPCSIZ);
#endif
    subject[TPCSIZ - 1] = '\0';
    topic = find_topic();
    if (topic_forms[topic].reply == NULL) {
        substate = ENTRSP;
        SESSION->edit_state = 1;
        SESSION->flags &= ~USING_FORM;
        cncall();
        if (quote_in_reply) {
            strcpy(vdatmp, AD.text + 1);
            strcpy(SESSION->reply_text, vdatmp);
        }
        else
            editor_flags = ED_CLRTXT;
        strcpy(MAIL.topic, subject);
        bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, editor_flags);
    }
    else {
        SESSION->flags |= USING_FORM;
        strcpy(MAIL.topic, subject);
        load_form(topic_forms[topic].reply, SESSION->reply_text);
        SESSION->reply_text[text_size] = '\0';
        SESSION->prompt = SESSION->field = SESSION->reply_text;
        skipped = strspn(SESSION->prompt, " \t\n\r");
        SESSION->prompt = SESSION->prompt + skipped;
        SESSION->field = SESSION->prompt;
        while (*SESSION->field != '\0' && *SESSION->field != '_')
            SESSION->field++;
        SESSION->field_length = strspn(SESSION->field, "_");
        if (!SESSION->field_length)
            prf("<Error no input field in string>");
        if (edit_in_form && (uacoff(usrnum)->ansifl & ANSON)) {
            substate = ENTRSP;
            SESSION->edit_state = 1;
            cncall();
            bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, 0);
        }
        else {
            prompt_field();
            cncall();
            substate = RTEMPLAT;
        }
    }
}

#ifdef GCWINNT
/* 402d72 */
#else
/* 2:1E2A */
#endif
void reply_form_input(void)
{
    int skipped;
    if (margc == 0 && answer_required) {
        prompt_field();
        cncall();
        return;
    }
    rstrin();
#ifdef GCWINNT
    movmem(input, SESSION->field, strlen(input));
#else
    galmovmem(input, SESSION->field, strlen(input));
#endif
    if (SESSION->flags & FIRST_FIELD) {
        strncpy(MAIL.topic, input, TPCSIZ - 1);
        SESSION->flags &= ~FIRST_FIELD;
    }
    SESSION->prompt = SESSION->field + SESSION->field_length;
    if (*SESSION->prompt == '\0') {
        blank_fields(SESSION->reply_text);
        substate = ENTRSP;
        SESSION->edit_state = 1;
        cncall();
#ifdef GCWINNT
        if (autosave) {
#else
        if (autosave)
#endif
            reply_edited(0);
#ifdef GCWINNT
            return;
        }
        bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, 0);
#else
        else
            bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, 0);
#endif
        return;
    }
    skipped = strspn(SESSION->prompt, " \t\n\r");
    SESSION->prompt = SESSION->prompt + skipped;
    SESSION->field = SESSION->prompt;
    while (*SESSION->field != '\0' && *SESSION->field != '_')
        SESSION->field++;
    SESSION->field_length = strspn(SESSION->field, "_");
    if (!SESSION->field_length) {
        blank_fields(SESSION->reply_text);
        substate = ENTRSP;
        SESSION->edit_state = 1;
        cncall();
#ifdef GCWINNT
        if (autosave) {
#else
        if (autosave)
#endif
            reply_edited(0);
#ifdef GCWINNT
            return;
        }
        bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, 0);
#else
        else
            bgnedt(text_size + 1, SESSION->reply_text, TPCSIZ, MAIL.topic, reply_edited, 0);
#endif
        return;
    }
    prompt_field();
    cncall();
}

#ifdef GCWINNT
/* 402f67 */
#else
/* 2:20C5 */
#endif
SHORT reply_edited(SHORT result)
{
    char subject[TPCSIZ];
    int code;
    setmbk(infib_messages);
    usrptr->state = module_number;
    substate = usrptr->substt;
    if (!(result & ED_QUITEX)) {
        log_action("REP");
        strcpy(subject, MAIL.topic);
        memset(&MAIL, 0, sizeof(struct message));
        blank_fields(SESSION->reply_text);
        inigmerq(SESSION->mail_work);
        MAIL.forum = 0;
        strcpy(MAIL.to, SESSION->reply_to);
        strcpy(MAIL.from, usaptr->userid);
        strcpy(MAIL.topic, subject);
        clrprf();
        prf("Response to ad # %s", l2as(SESSION->reply_ad));
        strcpy(MAIL.history, prfbuf);
        clrprf();
        code = valadr(SESSION->mail_work, MAIL.from, MAIL.to, 0);
        if (code == VALYES) {
            code = gmeSendMsg(SESSION->mail_work, &MAIL, SESSION->reply_text, NULL, NULL);
            if (code != 1)
                shocst("INFIBASE mail error", "incorrect send. rc=%d", code);
        }
        else
            shocst("INFIBASE mail error", "incorrect addressing. rc=%d", code);
        clsgmerq(SESSION->mail_work);
        odedcrd(usrnum, reply_charge, 0, 1);
        if (onsys(SESSION->reply_to)) {
            prfmsg(EADRSPO, usaptr->userid, l2as(SESSION->reply_ad));
            if (injoth() && !anonymous) {
                prfmsg(EADNOTIF, SESSION->reply_to);
                outprf(usrnum);
            }
        }
    }
    else
        prfmsg(EADABORT);
    SESSION->edit_state = 0;
    if (SESSION->flags & IN_LISTING) {
        list_page(0);
        prompt_listing();
    }
    else {
        prfmsg(EADAFR);
        SESSION->default_char = getdft();
        substate = EADSCN;
    }
    usrptr->substt = substate;
    outprf(usrnum);
    return 1;
}

#ifdef GCWINNT
/* 403227 */
#else
/* 2:245F */
#endif
void attachment_question_input(void)
{
    switch (cncyesno()) {
    case 'Y':
        prfmsg(substate = PMTATT);
        break;
    case 'N':
        back_to_menu();
        SESSION->default_char = getdft();
        if (!skip_main_menu)
            outprf(usrnum);
        break;
    default:
        show_error(EADYORN, NULL);
    }
}

#ifdef GCWINNT
/* 40327f */
#else
/* 2:24C9 */
#endif
void attachment_name_input(void)
{
    stzcpy(AD.attachment, cncall(), GCMAXFNM);
    prfmsg(substate = PMTATTDS);
}

#ifdef GCWINNT
/* 4032b0 */
#else
/* 2:2505 */
#endif
void attachment_description_input(void)
{
    char *description;
    char *extension;
    char name[GCMAXFNM];
    description = cncall();
    stzcpy(name, AD.attachment, GCMAXFNM);
    extension = file_name_part(name, PART_EXTENSION);
    strcpy(AD.attachment, new_attachment_name(AD.id, extension));
    log_action("UL");
    save_attachment(AD.id, name, AD.attachment, description);
    fileup(AD.attachment, "?", upload_handler);
    transfer_started = 1;
}

#ifdef GCWINNT
/* 40336f */
#else
/* 2:2604 */
#endif
void modify_input(void)
{
    dfaSetBlk(ad_db);
    AD.id = cnclon();
    if (!dfaAcqEQ(&AD, &AD, 0))
        show_message(1, EADNONUM, NULL);
    else if (!sameas(AD.author, usaptr->userid) && !(usrptr->flags & MASTER))
        show_message(1, EADNOMOD, NULL);
    else if (ad_in_use())
        show_message(1, EADUSING, NULL);
    else {
        prf("");
        outprf(usrnum);
        substate = EADEDITA;
        SESSION->edit_state = 1;
        SESSION->position = dfaAbs();
        bgnedt(text_size + 1, AD.text, SUBJECT_SIZE, AD.subject, ad_modified, 0);
    }
}

#ifdef GCWINNT
/* 403487 */
#else
/* 2:2761 */
#endif
SHORT ad_modified(SHORT result)
{
    setmbk(infib_messages);
    usrptr->state = module_number;
    substate = usrptr->substt;
    if (!(result & ED_QUITEX)) {
        dfaSetBlk(ad_db);
        dfaGetEQ(NULL, &AD, 0);
#ifdef GCWINNT
        dfaUpdateV(&AD, AD_SIZE(&AD));
#else
        dfaUpdateV(&AD, sizeof(AdRecord) + strlen(AD.text));
#endif
        log_action("MOD");
    }
    else
        prfmsg(EADABORT);
    if (allow_attachments)
        prfmsg(substate = EADATT);
    else
        back_to_menu();
    SESSION->edit_state = 0;
    SESSION->default_char = getdft();
    usrptr->substt = substate;
    outprf(usrnum);
    return 1;
}

#ifdef GCWINNT
/* 403590 */
#else
/* 2:288D */
#endif
void delete_input(void)
{
    dfaSetBlk(ad_db);
    AD.id = cnclon();
    if (!dfaAcqEQ(&AD, &AD, 0))
        show_message(substate == EADDEL2 ? 0 : 1, EADNONUM, NULL);
    else if (!sameas(AD.author, usaptr->userid) && !(usrptr->flags & MASTER))
        show_message(substate == EADDEL2 ? 0 : 1, EADNODEL, NULL);
    else if (ad_in_use())
        show_message(substate == EADDEL2 ? 0 : 1, EADUSING, NULL);
    else {
        if (AD.flags & AD_ATTACHMENT) {
            strcpy(file_path, attachment_path);
            strcat(file_path, spr("\\%s", AD.attachment));
            unlink(file_path);
        }
        log_action("DEL");
        dfaDelete();
        show_message(substate == EADDEL2 ? 0 : 1, EADOKDEL, NULL);
    }
}

#ifdef GCWINNT
/* 4036e8 */
#else
/* 2:2A04 */
#endif
void card_input(void)
{
    char type;
    int card;
    switch (substate) {
    case CCTYPE:
        type = toupper(cncchr());
        if ((accept_visa && type == 'V') || (accept_mastercard && type == 'M') || (accept_amex && type == 'A')) {
            SESSION->card_type = type;
        }
        else {
            rstrin();
            prfmsg(CCINVTYP);
            prfmsg(substate);
            return;
        }
        prfmsg(substate = CCNAME);
        break;
    case CCNAME:
        stzcpy(SESSION->card_name, cncall(), 30);
        prfmsg(substate = CCNUM);
        break;
    case CCNUM:
        if (SESSION->card_type == 'V')
            card = find_card("VISA");
        else if (SESSION->card_type == 'M')
            card = find_card("MASTERCARD");
        else if (SESSION->card_type == 'A')
            card = find_card("AMEX");
        if (!card_number_ok(keep_digits(nxtcmd), card)) {
            cncall();
            prfmsg(CCINVNUM);
            prfmsg(substate);
        }
        else {
            strncpy(SESSION->card_number, cncall(), 20);
            prfmsg(substate = CCEXPDAT);
        }
        break;
    case CCEXPDAT:
        if (!isdigit(nxtcmd[0])) {
            cncall();
            prfmsg(CCINVEXP);
            prfmsg(substate);
        }
        else {
            strncpy(SESSION->card_expires, cncall(), 4);
            begin_ad();
        }
        break;
    default:
        prf("Lost order state! type X to exit\n");
    }
}

#ifdef GCWINNT
/* 4038e9 */
#else
/* 2:2BCC */
#endif
void begin_ad(void)
{
    int skipped;
    int topic;
    int editor_flags = 0;
    if (!hasmkey(PLACEKEY) || !tstcrd(ad_charge)) {
        show_message(1, EADNOLIV, NULL);
        return;
    }
    AD.id = next_ad_id();
    AD.flags = 0;
    AD.bid = 0;
    AD.client_date = 0;
    AD.client_time = 0;
    topic = find_topic();
    prfmsg(ENTAD);
    if (topic_forms[topic].entry == NULL) {
        substate = ENTAD;
        SESSION->edit_state = 1;
        SESSION->flags &= ~USING_FORM;
        editor_flags |= ED_CLRTOP | ED_CLRTXT;
        bgnedt(text_size + 1, AD.text, SUBJECT_SIZE, AD.subject, ad_edited, editor_flags);
    }
    else {
        SESSION->flags |= USING_FORM;
        load_form(topic_forms[topic].entry, AD.text);
        AD.text[text_size] = '\0';
        SESSION->prompt = SESSION->field = AD.text;
        skipped = strspn(SESSION->prompt, " \t\n\r");
        SESSION->prompt = SESSION->prompt + skipped;
        SESSION->field = SESSION->prompt;
        while (*SESSION->field != '\0' && *SESSION->field != '_')
            SESSION->field++;
        SESSION->field_length = strspn(SESSION->field, "_");
        if (!SESSION->field_length)
            prf("Error no input field in string");
        if (edit_in_form && (uacoff(usrnum)->ansifl & ANSON)) {
            substate = ENTAD;
            memset(AD.subject, ' ', SUBJECT_SIZE);
            SESSION->edit_state = 1;
            bgnedt(text_size + 1, AD.text, SUBJECT_SIZE, AD.subject, ad_edited, 0);
        }
        else {
            prompt_field();
            cncall();
            memset(AD.subject, 0, SUBJECT_SIZE);
            SESSION->field_number = 1;
            if (is_subject_field(topic, SESSION->field_number))
                SESSION->flags |= FIRST_FIELD;
            substate = TEMPLATE;
        }
    }
}

#ifdef GCWINNT
/* 403b69 */
#else
/* 2:2F3A */
#endif
void ad_form_input(void)
{
    int i;
    int length;
    if (margc == 0 && answer_required) {
        prompt_field();
        cncall();
        return;
    }
    rstrin();
#ifdef GCWINNT
    movmem(input, SESSION->field, strlen(input));
#else
    galmovmem(input, SESSION->field, strlen(input));
#endif
    if (SESSION->flags & FIRST_FIELD) {
        if (strlen(AD.subject) + SESSION->field_length < SUBJECT_SIZE - 1) {
            strcat(AD.subject, input);
            length = strlen(AD.subject);
            for (i = 0; i < SESSION->field_length - strlen(input); i++)
                AD.subject[length + i] = ' ';
        }
        SESSION->flags &= ~FIRST_FIELD;
    }
    SESSION->prompt = SESSION->field + SESSION->field_length;
    if (*SESSION->prompt == '\0') {
        blank_fields(AD.text);
        substate = ENTAD;
        SESSION->edit_state = 1;
        cncall();
        if (autosave)
            ad_edited(0);
        else
            bgnedt(text_size + 1, AD.text, SUBJECT_SIZE, AD.subject, ad_edited, 0);
        return;
    }
    i = strspn(SESSION->prompt, " \t\n\r");
    SESSION->prompt = SESSION->prompt + i;
    SESSION->field = SESSION->prompt;
    while (*SESSION->field != '\0' && *SESSION->field != '_')
        SESSION->field++;
    SESSION->field_length = strspn(SESSION->field, "_");
    if (!SESSION->field_length) {
        blank_fields(AD.text);
        substate = ENTAD;
        SESSION->edit_state = 1;
        cncall();
        if (autosave)
            ad_edited(0);
        else
            bgnedt(text_size + 1, AD.text, SUBJECT_SIZE, AD.subject, ad_edited, 0);
        return;
    }
    prompt_field();
    SESSION->field_number++;
    if (is_subject_field(find_topic(), SESSION->field_number))
        SESSION->flags |= FIRST_FIELD;
    cncall();
}

#ifdef GCWINNT
/* 403dfc */
#else
/* 2:32A9 */
#endif
SHORT ad_edited(SHORT result)
{
    setmbk(infib_messages);
    usrptr->state = module_number;
    substate = usrptr->substt;
    SESSION->edit_state = 0;
    if (!(result & ED_QUITEX)) {
        blank_fields(AD.text);
        save_ad();
        outprf(usrnum);
        notify_moderators();
        if (allow_attachments)
            prfmsg(substate = EADATT);
        else
            back_to_menu();
    }
    else {
        prfmsg(EADABORT);
        back_to_menu();
    }
    SESSION->default_char = getdft();
    usrptr->substt = substate;
    outprf(usrnum);
    clrprf();
    return 1;
}

#ifdef GCWINNT
/* 403ed4 */
#else
/* 2:3394 */
#endif
void save_ad(void)
{
    char *p;
    int i;
    dfaSetBlk(ad_db);
    AD.date = today();
    for (i = 0; i < TOPIC_DEPTH; i++)
        AD.topic[i] = SESSION->topic[i];
#ifdef GCWINNT
    movmem(usaptr->userid, AD.author, UIDSIZ);
#else
    galmovmem(usaptr->userid, AD.author, UIDSIZ);
#endif
    if (edit_in_form && (SESSION->flags & USING_FORM) && (uacoff(usrnum)->ansifl & ANSON)) {
#ifdef GCWINNT
        movmem(SESSION->field, AD.subject,
                SESSION->field_length >= SUBJECT_SIZE ? SUBJECT_SIZE : SESSION->field_length);
#else
        galmovmem(SESSION->field, AD.subject,
                SESSION->field_length >= SUBJECT_SIZE ? SUBJECT_SIZE : SESSION->field_length);
#endif
        p = AD.subject;
        for (i = 0; i < SUBJECT_SIZE; i++) {
            if (*p == '_')
                *p = ' ';
            p++;
        }
    }
#ifdef GCWINNT
    dfaInsertV(&AD, AD_SIZE(&AD));
#else
    dfaInsertV(&AD, sizeof(AdRecord) + strlen(AD.text));
#endif
    usaptr->csicnt++;
    odedcrd(usrnum, ad_charge, 0, 1);
    log_action("ADD");
    if (SESSION->card_type != ' ')
        log_card_order(l2as(AD.id), SESSION->card_type, SESSION->card_name, SESSION->card_number,
                SESSION->card_expires, card_charge);
    prfmsg(EADSAVE, l2as(AD.id));
}

#ifdef GCWINNT
/* 404076 */
#else
/* 2:3603 */
#endif
void notify_moderators(void)
{
    int channel;
    char *key = rawmsg(NTFYKEY);
    for (channel = 0; channel < nterms; channel++) {
        othuap = uacoff(channel);
        if (channel != usrnum && onsysn(othuap->userid, 1) && othkey(key)) {
            prfmsg(ONLNTFY, usaptr->userid, l2as(AD.id));
            injoth();
        }
    }
    belper(entry_beep);
    printf("\7");
    clrprf();
}

#ifdef GCWINNT
/* 404112 */
#else
/* 2:36E9 */
#endif
void prompt_field(void)
{
    int saved = *SESSION->field;
    *SESSION->field = '\0';
    prfmsg(TMPLPRMT, SESSION->prompt);
    *SESSION->field = saved;
    btumil(usrnum, SESSION->field_length);
}

#ifdef GCWINNT
/* 40416e */
#else
/* 2:3772 */
#endif
int is_subject_field(int topic, int number)
{
    int i;
    for (i = 0; i < PAGE_LINES; i++) {
        if (topic_fields[topic].subject_field[i] == number)
            return 1;
    }
    return 0;
}

#ifdef GCWINNT
/* 4041a3 */
#else
/* 2:37AC */
#endif
void begin_listing(void)
{
    dfaSetBlk(ad_db);
    if (newest_first ? newest_ad() : oldest_ad()) {
        dfaAbsRec(&AD, SESSION->level);
        if (same_topic(AD.topic, SESSION->topic, SESSION->level)) {
            SESSION->position = SESSION->page_top = dfaAbs();
            list_page(0);
            prompt_listing();
#ifndef GCWINNT
            return;
#endif
        }
#ifdef GCWINNT
        else
            show_error(EADNOADS, NULL);
#endif
    }
#ifdef GCWINNT
    else
        show_error(EADNOADS, NULL);
#else
    show_error(EADNOADS, NULL);
#endif
}

#ifdef GCWINNT
/* 40426d */
#else
/* 2:3897 */
#endif
void listing_input(void)
{
    char c;
    if (margc == 0)
        list_page(1);
    else if (sameas(margv[0], "?"))
        prfmsg(EADCHLP);
    else if (isdigit(nxtcmd[0])) {
        AD.id = cnclon();
        if (!dfaAcqEQ(&AD, &AD, 0)) {
            show_error(EADNONUM, NULL);
            return;
        }
        show_ad(0);
        if (has_access(ACCESS_REPLY)) {
#ifdef GCWINNT
            if (prompt_for_reply) {
                if (allow_attachments && (AD.flags & AD_ATTACHMENT))
                    prompt_download(AD.id);
                else
                    prfmsg(substate = EADRSQ);
            }
            else
#else
            if (!prompt_for_reply) {
#endif
                prompt_listing();
#ifndef GCWINNT
                return;
            }
            if (allow_attachments && (AD.flags & AD_ATTACHMENT))
                prompt_download(AD.id);
            else
                prfmsg(substate = EADRSQ);
#endif
        }
        else
            prfmsg(substate = ENDOFTXT);
        return;
    }
    else {
        if ((c = cncchr()) == 'B') {
            previous_page();
            list_page(0);
        }
        else if (c == 'D') {
            dfaGetAbs(&AD, SESSION->position, SESSION->level);
            if (AD.flags & AD_ATTACHMENT)
                prompt_download(AD.id);
            else
                show_error(EADNOFIL, NULL);
            return;
        }
        else if (c == 'E') {
            if (!has_access(ACCESS_REPLY))
                show_error(EADNOACS, NULL);
            else if (!hasmkey(RSPKEY) || !tstcrd(reply_charge)) {
                prfmsg(EADNOLIV);
                prompt_listing();
            }
            else {
                begin_reply();
                return;
            }
        }
    }
    prompt_listing();
}

#ifdef GCWINNT
/* 404461 */
#else
/* 2:3A9D */
#endif
void list_page(int next)
{
    int line;
    int last = 0;
    int more;
    dfaSetBlk(ad_db);
    SESSION->flags |= IN_LISTING;
    if (next)
        SESSION->page_top = SESSION->page_next;
    dfaGetAbs(&AD, SESSION->page_top, SESSION->level);
    prfmsg(anonymous && !(usrptr->flags & MASTER) ? LISTHEA2 : LISTHEAD, topic_name());
    for (line = 0; line < PAGE_LINES; line++) {
        if (AD.flags & AD_EXEMPT) {
            if (anonymous && !(usrptr->flags & MASTER))
                prfmsg(LISDIS2X, l2as(AD.id), AD.subject);
            else
                prfmsg(LISDISPX, l2as(AD.id), AD.author, AD.subject);
        }
        else {
            if (anonymous && !(usrptr->flags & MASTER))
                prfmsg(LISDIS2, l2as(AD.id), AD.subject);
            else
                prfmsg(LISDISP, l2as(AD.id), AD.author, AD.subject);
        }
        outprf(usrnum);
        more = newest_first ? dfaQueryPR() : dfaQueryNX();
#ifdef GCWINNT
        if (!more) {
            last = 1;
            break;
#else
        if (more) {
            dfaAbsRec(&AD, SESSION->level);
            if (!same_topic(AD.topic, SESSION->topic, SESSION->level)) {
                last = 1;
                break;
            }
#endif
        }
#ifdef GCWINNT
        dfaAbsRec(&AD, SESSION->level);
        if (!same_topic(AD.topic, SESSION->topic, SESSION->level)) {
#else
        else {
#endif
            last = 1;
            break;
        }
    }
    if (last) {
        prfmsg(LASTPAGE);
        SESSION->page_next = SESSION->page_top;
        SESSION->flags |= AT_LAST_PAGE;
    }
    else {
        SESSION->page_next = dfaAbs();
        SESSION->flags &= ~AT_LAST_PAGE;
    }
}

#ifdef GCWINNT
/* 4046a6 */
#else
/* 2:3DCE */
#endif
void previous_page(void)
{
    int line;
    dfaGetAbs(&AD, SESSION->page_top, SESSION->level);
    for (line = 0; line < PAGE_LINES; line++) {
        if (newest_first ? dfaQueryNX() : dfaQueryPR()) {
            dfaAbsRec(&AD, SESSION->level);
            if (same_topic(AD.topic, SESSION->topic, SESSION->level))
                SESSION->page_top = dfaAbs();
        }
    }
}

#ifdef GCWINNT
/* 404754 */
#else
/* 2:3ECC */
#endif
void prompt_listing(void)
{
    substate = LISTING;
    prfmsg(LISTING);
}

#ifdef GCWINNT
/* 404767 */
#else
/* 2:3EE6 */
#endif
void module_status(void)
{
    if (usrptr->substt == KWSRCH && status == CYCLE) {
        setmbk(infib_messages);
        dfaSetBlk(ad_db);
        dfaGetAbs(&AD, SESSION->position, SESSION->level);
        if (has_keywords(SESSION->keywords, AD.text) || has_keywords(SESSION->keywords, AD.subject)) {
            prf("\r");
            show_subject();
            prfmsg(usrptr->substt = EADSCN);
            SESSION->default_char = getdft();
            outprf(usrnum);
        }
        else {
            prf(".");
            outprf(usrnum);
            if (SESSION->flags & TO_OLDER ? dfaQueryPR() : dfaQueryNX()) {
                dfaAbsRec(&AD, SESSION->level);
                if (same_topic(AD.topic, SESSION->topic, SESSION->level)) {
                    SESSION->position = dfaAbs();
                    btuinj(usrnum, CYCLE);
                }
                else {
                    usrptr->substt = EADTMENU;
                    SESSION->flags &= ~SEARCHING;
                    prfmsg(KWEND);
                    outprf(usrnum);
                }
            }
            else {
                usrptr->substt = EADTMENU;
                SESSION->flags &= ~SEARCHING;
                prfmsg(KWEND);
                outprf(usrnum);
            }
        }
    }
    else
        dfsthn();
}

#ifdef GCWINNT
/* 404959 */
#else
/* 2:4168 */
#endif
void keyword_input(void)
{
    char *keywords;
    if (morcnc() == '?')
        prfmsg(KWHELP);
    else {
        if (*(keywords = cncall()) != '.')
#ifdef GCWINNT
            movmem(keywords, SESSION->keywords, KEYWORDS_SIZE - 1);
#else
            galmovmem(keywords, SESSION->keywords, KEYWORDS_SIZE - 1);
#endif
        dfaSetBlk(ad_db);
        if (newest_ad()) {
            dfaAbsRec(&AD, 1);
            if (same_topic(AD.topic, SESSION->topic, SESSION->level)) {
                SESSION->flags |= TO_OLDER;
                begin_search();
#ifdef GCWINNT
            }
            else {
                substate = EADTMENU;
                show_error(EADNOADS, NULL);
#else
                return;
#endif
            }
        }
#ifdef GCWINNT
        else {
            substate = EADTMENU;
            show_error(EADNOADS, NULL);
        }
#else
        substate = EADTMENU;
        show_error(EADNOADS, NULL);
#endif
    }
}

#ifdef GCWINNT
/* 404a42 */
#else
/* 2:426B */
#endif
void begin_search(void)
{
    SESSION->flags |= SEARCHING;
    prfmsg(substate = KWSRCH, SESSION->keywords);
    SESSION->position = dfaAbs();
    btumil(usrnum, 127);
    cncall();
    btuinj(usrnum, CYCLE);
}

#ifdef GCWINNT
/* 404aa9 */
#else
/* 2:42EC */
#endif
void abort_search(void)
{
    btuclo(usrnum);
    btumil(usrnum, 127);
    prfmsg(KWABORT);
    back_to_menu();
}

#ifdef GCWINNT
/* 404ad6 */
#else
/* 2:4329 */
#endif
void exempt_input(void)
{
    dfaSetBlk(ad_db);
    if (margc == 0 || !isdigit(nxtcmd[0]))
        show_error(EADNOOPT, NULL);
    else {
        AD.id = cnclon();
        if (!dfaAcqEQ(&AD, &AD, 0))
            show_error(EADNONUM, NULL);
        else if (ad_in_use())
            show_message(1, EADUSING, NULL);
        else {
            if (dfaAcqEQ(&AD, &AD, 0)) {
                if (AD.flags & AD_EXEMPT) {
                    AD.flags &= ~AD_EXEMPT;
                    prfmsg(EADEXOFF);
                }
                else {
                    AD.flags |= AD_EXEMPT;
                    prfmsg(EADEXON);
                }
#ifdef GCWINNT
                dfaUpdateV(&AD, AD_SIZE(&AD));
#else
                dfaUpdateV(&AD, sizeof(AdRecord) + strlen(AD.text));
#endif
            }
            back_to_menu();
            SESSION->default_char = getdft();
        }
    }
}

#ifdef GCWINNT
/* 404c12 */
#else
/* 2:44BD */
#endif
void help_input(void)
{
    int c = cncchr();
    if (c >= '1' && c <= '6') {
        prfmsg(HOW2TOP1 + c - '1');
        prfmsg(HOW2SHT);
    }
    else
        prfmsg(HOW2MENU);
}

#ifdef GCWINNT
/* 404c42 */
#else
/* 2:44F4 */
#endif
void toggle_alert(void)
{
    long last_ad;
    int i;
    int j;
    last_ad = newest_ad();
    dfaSetBlk(alert_db);
    if ((SESSION->flags & ALERT_SET) && same_topic(SESSION->alert.topic, SESSION->topic, TOPIC_DEPTH) &&
            dfaQueryEQ(usaptr->userid, 0)) {
        dfaAbsRec(NULL, 0);
        dfaDelete();
        SESSION->flags &= ~ALERT_SET;
        SESSION->flags &= ~ALERT_CHANGED;
        prfmsg(EADAOFF);
#ifdef GCWINNT
        show_topics();
#endif
    }
    else {
        if (!SESSION->flags & ALERT_SET) {
            SESSION->flags |= ALERT_SET;
            if (!dfaAcqEQ(&SESSION->alert, usaptr->userid, 0)) {
#ifdef GCWINNT
                movmem(usaptr->userid, SESSION->alert.userid, UIDSIZ);
#else
                galmovmem(usaptr->userid, SESSION->alert.userid, UIDSIZ);
#endif
                SESSION->alert.level = SESSION->level;
                for (j = 0; j < TOPIC_DEPTH; j++)
                    SESSION->alert.topic[j] = SESSION->topic[j];
                SESSION->alert.last_ad = last_ad;
                dfaInsert(&SESSION->alert);
            }
        }
        else {
            SESSION->alert.level = SESSION->level;
            for (j = 0; j < TOPIC_DEPTH; j++)
                SESSION->alert.topic[j] = SESSION->topic[j];
            SESSION->alert.last_ad = last_ad;
            SESSION->flags |= ALERT_CHANGED;
        }
        for (i = 0; i < topic_count; i++) {
            if (topics[i].depth == SESSION->level && same_topic(topics[i].key, SESSION->topic, TOPIC_DEPTH)) {
                prfmsg(EADAON, topics[i].name);
                break;
            }
        }
#ifdef GCWINNT
        show_topics();
#endif
    }
#ifndef GCWINNT
    show_topics();
#endif
}

#ifdef GCWINNT
/* 404e2c */
#else
/* 2:47D8 */
#endif
INT download_handler(INT code)
{
    int result = 0;
    FILE *file;
    setmbk(infib_messages);
    dfaSetBlk(ad_db);
    switch (code) {
    case TSHDSC:
        sprintf(tshmsg, "item image");
        break;
    case TSHVIS:
        strcpy(tshmsg, attachment_path);
        strcat(tshmsg, spr("\\%s", AD.attachment));
        if ((file = fopen(tshmsg, "rb")) != NULL) {
            fread(tshmsg, 1, TSHLEN, file);
            fclose(file);
            result = 1;
        }
        break;
    case TSHSCN:
        catastro("Got to TSHSCN!");
        break;
    case TSHNXT:
        catastro("Got to TSHNXT!");
        break;
    case TSHBEG:
        strcpy(tshmsg, attachment_path);
        strcat(tshmsg, spr("\\%s", AD.attachment));
        strcpy(ftfscb->fname, AD.attachment);
        result = 1;
        break;
    case TSHEND:
        break;
    case TSHSKP:
        break;
    case TSHFIN:
        usrptr->state = module_number;
        if (prompt_for_reply) {
            prompt_download(AD.id);
            usrptr->substt = substate;
        }
        else if (SESSION->flags & IN_LISTING) {
            list_page(0);
            usrptr->substt = LISTING;
            prompt_listing();
        }
        else {
            prfmsg(usrptr->substt = EADSCN);
        }
        SESSION->default_char = getdft();
        result = 1;
        break;
    case TSHHUP:
        break;
    }
    return result;
}

#ifdef GCWINNT
/* 405040 */
#else
/* 2:4A05 */
#endif
INT upload_handler(INT code)
{
    int result = 0;
    setmbk(infib_messages);
    switch (code) {
    case FUPBEG:
        strcpy(ftfbuf, attachment_path);
        strcat(ftfbuf, spr("\\%s", AD.attachment));
        result = 1;
        break;
    case FUPEND:
        strcpy(ftfbuf, ftfscb->fname);
        dfaSetBlk(ad_db);
        AD.flags |= AD_ATTACHMENT;
        dfaGetEQ(NULL, &AD, 0);
#ifdef GCWINNT
        dfaUpdateV(&AD, AD_SIZE(&AD));
#else
        dfaUpdateV(&AD, sizeof(AdRecord) + strlen(AD.text));
#endif
        break;
    case FUPSKP:
        unlink(ftfscb->fname);
        break;
    case FUPFIN:
        usrptr->state = module_number;
        prfmsg(usrptr->substt = EADATT2);
        SESSION->default_char = getdft();
        result = 1;
        break;
    case FUPHUP:
        break;
    }
    return result;
}

#ifdef GCWINNT
/* 40519d */
#else
/* 2:4BA7 */
#endif
void module_midnight(void)
{
    int day = cofdat(today());
    dfaSetBlk(ad_db);
    if (dfaQueryLO(0)) {
        do {
            dfaAbsRec(&((Session *)vdatmp)->u.ad, 0);
            if (ad_lifetime >= 0 && day - cofdat(((Session *)vdatmp)->u.ad.date) > ad_lifetime &&
                    !(((Session *)vdatmp)->u.ad.flags & AD_EXEMPT))
                dfaDelete();
        } while (dfaQueryNX());
    }
}

#ifdef GCWINNT
/* 40523f */
#else
/* 2:4C5B */
#endif
void module_delete_user(char *userid)
{
    dfaSetBlk(alert_db);
    if (dfaAcqEQ(NULL, userid, 0))
        dfaDelete();
}

#ifdef GCWINNT
/* 40526d */
#else
/* 2:4C9C */
#endif
void module_shutdown(void)
{
    clsmsg(infib_messages);
    dfaClose(ad_db);
    dfaClose(alert_db);
    dfaClose(attachment_db);
}

#ifdef GCWINNT
/* 40529e */
#else
/* 2:4CE8 */
#endif
void *allocate(unsigned size)
{
    void *block;
    if ((block = malloc(size)) == NULL)
        ;
    return block;
}

#ifdef GCWINNT
/* 4052b4 */
#else
/* 2:4D10 */
#endif
void *allocate_zeroed(unsigned size)
{
    void *block = allocate(size);
    memset(block, 0, size);
    return block;
}

#ifdef GCWINNT
/* 4052d7 */
#else
/* 2:4D48 */
#endif
int same_text(char *a, char *b)
{
    if (stricmp(a, b) == 0)
        return 1;
    return 0;
}

#ifdef GCWINNT
/* 4052f7 */
#else
/* 2:4D77 */
#endif
int same_start(char *beginning, char *text)
{
    return !strnicmp(beginning, text, strlen(beginning));
}

#ifdef GCWINNT
/* 40531c */
#else
/* 2:4DAF */
#endif
int same_end(char *text, char *ending)
{
    int ending_length;
    int text_length;
#ifdef GCWINNT
    return (ending_length = strlen(ending)) <= (text_length = strlen(text)) &&
            same_text(ending, text + text_length - ending_length);
#else
    if ((ending_length = strlen(ending)) <= (text_length = strlen(text)) &&
            same_text(ending, text + text_length - ending_length))
        return 1;
    return 0;
#endif
}

#ifdef GCWINNT
/* 405364 */
#else
/* 2:4E0D */
#endif
char *copy_filled(char *target, char *source, int size)
{
    char *start = target;
    int i = 0;
    while (i < size - 1 && *source != '\0') {
        *target++ = *source++;
        i++;
    }
    for (; i < size; i++)
        *target++ = '\0';
    return start;
}

#ifdef GCWINNT
/* 4053a0 */
#else
/* 2:4E64 */
#endif
char *append_filled(char *target, char *source, int size)
{
    int used = strlen(target);
    copy_filled(target + used, source, size - used);
    return target;
}

#ifdef GCWINNT
/* 4053c7 */
#else
/* 2:4EA6 */
#endif
void strip_spaces(char *text)
{
    char *p = text;
    while (*p != '\0') {
        if (!isspace(*p))
            *text++ = *p;
        p++;
    }
    *text = '\0';
}

#ifdef GCWINNT
/* 4053f4 */
#else
/* 2:4EFB */
#endif
char *keep_digits(char *text)
{
    char *start;
    char *out;
    start = out = text;
    while (*text != '\0') {
        if (*text >= '0' && *text <= '9')
            *out++ = *text;
        text++;
    }
    *out = '\0';
    return start;
}

#ifdef GCWINNT
/* 40541e */
#else
/* 2:4F53 */
#endif
char *right_justify(char *text, int width)
{
#ifdef GCWINNT
    static char justified[256];
#else
    static char justified[256] = {0};
#endif
    int length;
    int blanks;
    char copy[256];
    char filling[256];
    int i;
    strcpy(copy, text);
    length = strlen(copy);
    i = length - 1;
    if (copy[i] == ' ') {
        do {
            i--;
        } while (copy[i] == ' ');
        copy[++i] = '\0';
    }
    blanks = width - strlen(copy);
    memset(filling, ' ', blanks);
    filling[blanks] = '\0';
    sprintf(justified, "%s%s", filling, copy);
    return justified;
}

static int number_index = 0;
static char number_text[4][16];

#ifdef GCWINNT
/* 4054bc */
#else
/* 2:5006 */
#endif
char *long_text(long value)
{
    number_index = (number_index + 1) & 3;
    sprintf(number_text[number_index], "%ld", value);
    return number_text[number_index];
}

#ifdef GCWINNT
/* 4054fd */
#else
/* 2:5048 */
#endif
char *unsigned_text(unsigned long value)
{
    number_index = (number_index + 1) & 3;
    sprintf(number_text[number_index], "%lu", value);
    return number_text[number_index];
}

#ifdef GCWINNT
/* 40553e */
#else
/* 2:508A */
#endif
char *comma_text(long value)
{
#ifdef GCWINNT
    static char comma_texts[4][15];
#else
    static char comma_texts[4][15] = {""};
#endif
    static int index = 0;
    char *digits;
    char *in;
    char *out;
#ifdef GCWINNT
    int length;
#endif
    int groups;
    int count;
    int i;
    index = (index + 1) & 3;
    digits = l2as(value);
    in = digits;
    out = comma_texts[index];
#ifdef GCWINNT
    length = strlen(digits);
#else
    count = strlen(digits);
#endif
    if (*digits == '-') {
        *out++ = *in++;
#ifdef GCWINNT
        length--;
#else
        count--;
#endif
    }
#ifdef GCWINNT
    groups = (length - 1) / 3;
    count = (length + 2) % 3 + 1;
#else
    groups = (count - 1) / 3;
    count = (count + 2) % 3 + 1;
#endif
    while (count--)
        *out++ = *in++;
    while (groups--) {
        *out++ = ',';
        for (i = 0; i < 3; i++)
            *out++ = *in++;
    }
    *out = '\0';
    return comma_texts[index];
}

#ifdef GCWINNT
/* 4055f3 */
#else
/* 2:5177 */
#endif
char *money_text(long cents)
{
#ifdef GCWINNT
    static char money_texts[4][15];
#else
    static char money_texts[4][15] = {""};
#endif
    static int index = 0;
    index = (index + 1) % 4;
    sprintf(money_texts[index], "$%ld.%02ld", cents / 100, (cents < 0 ? -cents : cents) % 100);
    return money_texts[index];
}

#ifdef GCWINNT
/* 405666: in hundredths of a percent, as exact as fits in a long */
#else
/* 2:51F8: in hundredths of a percent, as exact as fits in a long */
#endif
long percentage(long rate, long amount)
{
    long result = (rate + 5000) / 10000 * amount;
    if (result < 200000L)
        result = (rate * amount + 5000) / 10000;
    else if (result < 20000000L)
        result = ((rate + 50) / 100 * amount + 50) / 100;
    return result;
}

#ifdef GCWINNT
/* 4056be */
#else
/* 2:52B3 */
#endif
char *file_name_part(char *path, int part)
{
#ifdef GCWINNT
    static char drive[MAXDRIVE];
    static char directory[MAXDIR];
    static char name[MAXFILE];
    static char extension[MAXEXT];
    static char file[MAXFILE + MAXEXT];
#else
    static char drive[MAXDRIVE] = {0};
    static char directory[MAXDIR] = {0};
    static char name[MAXFILE] = {0};
    static char extension[MAXEXT] = {0};
    static char file[MAXFILE + MAXEXT] = {0};
#endif
    memset(drive, 0, sizeof(drive));
    memset(directory, 0, sizeof(directory));
    memset(name, 0, sizeof(name));
    memset(extension, 0, sizeof(extension));
    memset(file, 0, sizeof(file));
    fnsplit(path, drive, directory, name, extension);
    strcpy(file, name);
    strcat(file, extension);
    switch (part) {
    case PART_DRIVE:
        return drive;
    case PART_DIRECTORY:
        return directory;
#ifdef GCWINNT
    case PART_NAME:
        return name;
#endif
    case PART_EXTENSION:
        return extension;
    case PART_FILE:
        return file;
    default:
        return name;
    }
}

#ifdef GCWINNT
/* 4057b6 */
GBOOL file_exists(char *path)
#else
/* 2:538C */
int file_exists(char *path)
#endif
{
    struct ffblk found;
    return fnd1st(&found, path, 0);
}

#ifdef GCWINNT
/* 4057d7 */
#else
/* 2:53B2 */
#endif
void drop_backslash(char *path)
{
    int last;
    if (path[last = strlen(path) - 1] == '\\')
        path[last] = '\0';
}

#ifdef GCWINNT
/* 4057f7 */
#else
/* 2:53ED */
#endif
int card_is_valid(char *expires)
{
    int month;
    int year;
    month = year = -1;
    sscanf(expires, "%d/%d", &month, &year);
    if (ddyear(today()) > year + 1900 || (ddyear(today()) == year + 1900 && ddmon(today()) > month))
        return 0;
    return 1;
}

CardType card_types[CARD_TYPES] = {
    {"VISA",       13, 16, 4},
    {"MASTERCARD", 16, 16, 5},
    {"AMEX",       15, 15, 37}};

#ifdef GCWINNT
/* 40587e */
#else
/* 2:546C */
#endif
int card_number_ok(char *number, int card)
{
    int length;
    if (same_text(number, "121693"))
        return 1;
    length = strlen(number);
    if ((card_types[card].length == length || card_types[card].other_length == length) &&
            same_start(spr("%d", card_types[card].prefix), number) && check_digit_ok(number))
        return 1;
    return 0;
}

#ifdef GCWINNT
/* 4058ff */
#else
/* 2:54F5 */
#endif
int check_digit_ok(char *number)
{
    char *p;
    char digits[46];
    int sum;
    memset(digits, 0, sizeof(digits));
    for (p = number; *p != '\0'; p++) {
        if ((p - number + (strlen(number) & 1)) % 2 == 0)
            strcat(digits, spr("%d", (*p - '0') * 2));
        else
            strcat(digits, spr("%c", *p));
    }
    sum = 0;
    for (p = digits; *p != '\0'; p++)
        sum += *p - '0';
#ifdef GCWINNT
    return sum % 10 == 0;
#else
    if (sum % 10 == 0)
        return 1;
    return 0;
#endif
}

#ifdef GCWINNT
/* 4059b6 */
#else
/* 2:55D3 */
#endif
int find_card(char *name)
{
    int i;
    for (i = 0; i < CARD_TYPES; i++) {
        if (same_text(name, card_types[i].name))
            return i;
    }
    return -1;
}
