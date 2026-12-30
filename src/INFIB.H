#ifdef GCWINNT
/* INFIB.H: records, variables and functions of InfiBase 9.00 for Worldgroup NT (infib.DLL).
 *
 * The structures have the natural alignment of a 32-bit system; the number in front of a member is its offset.
 * The names are ours: they come from the texts of the module (INFIBASE.MSG), its dynapak names and what the code
 * does with a field.
 * An "ad" is one message of the database, whatever the BBS uses it for.
 * Something called `unused...` is given a value by no function of the DLL.
 */
#ifndef INFIB_H
#define INFIB_H

#include "gcspsrv.h"
#include "gme.h"

#define TOPIC_DEPTH    7            /* levels of the topic tree */
#define TOPIC_FLDS     5
#define SUBJECT_SIZE   65
#define PATH_SIZE      80
#define KEYWORDS_SIZE  16
#define PAGE_LINES     18           /* ads on one page of the list */
#define MENU_LINE      800
#define CARD_TYPES     3

/* TopicInfo.access; a topic without a SECR: letter is closed */
#define ACCESS_LIST    1            /* L */
#define ACCESS_READ    2            /* R */
#define ACCESS_REPLY   4            /* Y */
#define ACCESS_ALERT   8            /* A */
#define ACCESS_WRITE   16           /* W */
#define ACCESS_ALL     31

/* AdRecord.flags */
#define AD_EXEMPT      1            /* the clean-up at midnight keeps it */
#define AD_ATTACHMENT  2

/* Session.flags */
#define ALERT_SET      1            /* the user has a record in INFIBUSR.DAT */
#define ALERT_CHANGED  2            /*   and it must be written */
#define FIRST_FIELD    4            /* the field being filled in is also the subject */
#define USING_FORM     8
#define IN_LISTING     16
#define AT_LAST_PAGE   32
#define SEARCHING      64           /* a keyword search is on */
#define TO_OLDER       128          /*   and it goes to older ads */

/* ClientParameters.flags */
#define PARM_AUCTION   2

/* what "sau:keys" answers */
#define MAY_PLACE_ADS  1
#define MAY_REPLY      2

/* file_name_part() */
#define PART_DRIVE     1
#define PART_DIRECTORY 2
#define PART_NAME      3
#define PART_EXTENSION 4
#define PART_FILE      5            /* name and extension */

typedef struct {                    /* one topic of INFIBASE.MNU, or of the MNU options */
/* 00 */ SHORT key[TOPIC_DEPTH];    /*   its number at each level, 0 below its own */
/* 10 */ char *name;
/* 14 */ SHORT depth;
/* 16 */ SHORT access;
} TopicInfo;

typedef struct {
/* 00 */ char owner[UIDSIZ];        /*   has every kind of access */
/* 1e */ SHORT subject_field[TOPIC_FLDS]; /* fields of the form that make up the subject */
} TopicFields;

typedef struct {                    /* files with the forms to fill in */
/* 00 */ char *entry;
/* 04 */ char *reply;
} TopicForms;

typedef struct {                    /* INFIB.DAT, 174 bytes and the text */
/* 00 */ long id;
/* 04 */ SHORT topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE];
/* 53 */ char author[UIDSIZ];
/* 72 */ USHORT date;
/* 74 */ SHORT flags;
/* 76 */ char attachment[GCMAXFNM];
/* 84 */ int client_date;           /*   set by the client only */
/* 88 */ int client_time;
/* 8c */ int bid;
/* 90 */ char bidder[UIDSIZ];
/* ae */ char text[1];
} AdRecord;

typedef struct {                    /* INFIBUSR.DAT, 52 bytes: tell this user about new ads */
/* 00 */ char userid[UIDSIZ];
/* 1e */ SHORT level;
/* 20 */ SHORT topic[TOPIC_DEPTH];
/* 30 */ long last_ad;
} AlertRecord;

typedef struct {                    /* INFIBATT.DAT, 116 bytes */
/* 00 */ long ad_id;
/* 04 */ char name[GCMAXFNM];       /*   as the user called it */
/* 11 */ char stored[GCMAXFNM];     /*   as it is on the disk */
/* 1e */ char description[65];
/* 5f */ char unused[20];
} AttachmentRecord;

typedef struct {                    /* highest ad number, in the BBS's generic database */
/* 00 */ char userid[UIDSIZ];
/* 1e */ char module[MNMSIZ];
/* 38 */ long highest_id;
/* 3c */ char unused[100];
} HighestRecord;

typedef struct {
/* 00 */ SHORT topic[TOPIC_DEPTH];
/* 10 */ long id;
} TopicKey;

typedef struct {
/* 00 */ SHORT topic[TOPIC_DEPTH];
/* 0e */ SHORT date;
/* 10 */ long id;
} TopicDateKey;

typedef struct {                    /* vdaptr, one per channel */
/* 000 */ SHORT edit_state;         /*   1: the BBS's editor has the user */
/* 004 */ long position;            /*   of the current ad in INFIB.DAT */
/* 008 */ long page_top;
/* 00c */ long page_next;
/* 010 */ char default_char;
/* 012 */ SHORT level;              /*   depth of the current topic */
/* 014 */ SHORT topic[TOPIC_DEPTH];
/* 022 */ SHORT choices;            /*   topics below the current one */
/* 024 */ SHORT field_number;
/* 028 */ char *prompt;             /*   text of the form in front of the field */
/* 02c */ char *field;
/* 030 */ SHORT field_length;
/* 034 */ int flags;
/* 038 */ char keywords[KEYWORDS_SIZE];
/* 048 */ long reply_ad;
/* 04c */ char reply_to[UIDSIZ];
/* 06c */ AlertRecord alert;
/* 0a0 */ char card_name[30];
/* 0be */ char card_type;
/* 0bf */ char card_number[20];
/* 0d3 */ char card_expires[5];
/* 0d8 */ char mail_work[GMEWRKSZ];
          union {
/* 6d8 */     AdRecord ad;          /*   its text runs into reply_text */
/* 6d8 */     struct message mail;
          } u;
/* 978 */ char reply_text[1];
} Session;

#define SESSION ((Session *)vdaptr)
#define AD      (SESSION->u.ad)
#define MAIL    (SESSION->u.mail)

typedef struct {
/* 00 */ char *name;
/* 04 */ int length;
/* 08 */ int other_length;
/* 0c */ int prefix;
} CardType;

/* ---- client/server ---- */
typedef struct {                    /* one per channel */
/* 00 */ SHORT searching;
/* 02 */ char keywords[KEYWORDS_SIZE];
} ClientState;

typedef struct {                    /* mrqptr, one per request */
/* 00 */ long unused;
/* 04 */ char path[MAXPATH];
/* 108 */ USHORT time;
/* 10a */ USHORT date;
/* 10c */ int direction;
/* 110 */ struct saunam name;
} RequestState;

#define REQUEST ((RequestState *)mrqptr)

typedef struct {                    /* answer to "sau:fi", 16 bytes */
/* 00 */ long size;
/* 04 */ short minutes;             /*   to download it */
/* 08 */ double date;
} FileInfo;

typedef struct {                    /* answer to "sau:parms" */
/* 00 */ long flags;
} ClientParameters;

typedef struct {                    /* an ad as the client knows it; the texts are padded with blanks */
/* 00 */ long id;
/* 04 */ short topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE - 1];
/* 52 */ char author[UIDSIZ - 1];
/* 70 */ double date;
/* 78 */ short flags;
/* 7c */ long position;
/* 80 */ char attachment[GCMAXFNM - 1];
/* 90 */ double client_date;
/* 98 */ short bid;
/* 9a */ char bidder[UIDSIZ - 1];
/* b7 */ char text[1];
} ClientAd;

typedef struct {
/* 00 */ char *name;
/* 04 */ char *description;
/* 08 */ char matrix[10][10];
} ActivationRecord;

/* what an ad takes up in INFIB.DAT */
#define AD_SIZE(ad)    (offsetof(AdRecord, text) + strlen((ad)->text) + 1)

/* ---- INFIB.C ---- */
extern int topic_count;
extern struct module infib_module;
extern int registered;
extern long highest_id;
extern TopicInfo *topics;
extern TopicFields *topic_fields;
extern TopicForms *topic_forms;
extern int module_number;
extern int substate;
extern DFAFILE *ad_db;
extern DFAFILE *alert_db;
extern DFAFILE *attachment_db;
extern int ad_lifetime;
extern int answer_required;
extern int newest_first;
extern int indent_width;
extern int edit_in_form;
extern int ad_charge;
extern int reply_charge;
extern int credit_rate;
extern int allow_attachments;
extern int anonymous;
extern int skip_main_menu;
extern int go_to_text;
extern int autosave;
extern int entry_beep;
extern int allow_form_exit;
extern int prompt_for_reply;
extern int quote_in_reply;
extern int accept_visa;
extern int accept_mastercard;
extern int accept_amex;
extern int unused_option;
extern int auction;
extern char *attachment_path;
extern char *log_file;
extern char *card_charge;
extern char *card_file;
extern char *reply_appid;
extern char *reply_command;
extern HMCVFILE infib_messages;
extern int text_size;
extern char file_path[PATH_SIZE];
extern int transfer_started;
extern char *activation_code;
extern char *data_path;
extern TopicKey search_key;

void EXPORT init__infib(void);
void prepare_ad_numbers(void);
INT getem_command(void);
void strip_backslash(char *path);
GBOOL module_logon(void);
GBOOL module_input(void);
void main_menu_input(void);
void topic_input(void);
void read_number_input(void);
void scan_input(void);
void download_name_input(void);
void start_download(char *stored);
void reply_question_input(void);
void begin_reply(void);
void reply_form_input(void);
SHORT reply_edited(SHORT result);
void attachment_question_input(void);
void attachment_name_input(void);
void attachment_description_input(void);
void modify_input(void);
SHORT ad_modified(SHORT result);
void delete_input(void);
void card_input(void);
void begin_ad(void);
void ad_form_input(void);
SHORT ad_edited(SHORT result);
void save_ad(void);
void notify_moderators(void);
void prompt_field(void);
int is_subject_field(int topic, int number);
void begin_listing(void);
void listing_input(void);
void list_page(int next);
void previous_page(void);
void prompt_listing(void);
void module_status(void);
void keyword_input(void);
void begin_search(void);
void abort_search(void);
void exempt_input(void);
void help_input(void);
void toggle_alert(void);
INT download_handler(INT code);
INT upload_handler(INT code);
void module_midnight(void);
void module_delete_user(char *userid);
void module_shutdown(void);
void *allocate(unsigned size);
void *allocate_zeroed(unsigned size);
int same_text(char *a, char *b);
int same_start(char *beginning, char *text);
int same_end(char *text, char *ending);
char *copy_filled(char *target, char *source, int size);
char *append_filled(char *target, char *source, int size);
void strip_spaces(char *text);
char *keep_digits(char *text);
char *right_justify(char *text, int width);
char *long_text(long value);
char *unsigned_text(unsigned long value);
char *comma_text(long value);
char *money_text(long cents);
long percentage(long rate, long amount);
char *file_name_part(char *path, int part);
GBOOL file_exists(char *path);
void drop_backslash(char *path);
int card_is_valid(char *expires);
int card_number_ok(char *number, int card);
int check_digit_ok(char *number);
int find_card(char *name);

/* ---- INFIBUTL.C ---- */
void load_topic_options(void);
void load_topics(void);
void expand_line_breaks(char *text);
void load_form(char *file, char *text);
int same_topic(SHORT *a, SHORT *b, SHORT count);
int has_keywords(char *keywords, char *text);
void show_subject(void);
void show_ad(int with_subject);
int find_topic(void);
char *topic_name(void);
int count_subtopics(void);
void show_topics(void);
int has_access(int access);
int ad_in_use(void);
void show_error(int message, char *parameter);
void show_message(SHORT to_menu, SHORT message, char *parameter);
void back_to_menu(void);
void blank_fields(char *text);
char *line_feeds_to_returns(char *text);
long next_ad_id(void);
void find_highest_id(void);
void save_highest_id(void);
long oldest_ad(void);
long newest_ad(void);
void save_attachment(long ad_id, char *name, char *stored, char *description);
char *new_attachment_name(long ad_id, char *extension);
void prompt_download(long ad_id);
void delete_attachment(long ad_id, char *name, char *stored);
void log_card_order(char *ad, char type, char *name, char *number, char *expires, char *charge);
void log_action(char *action);
void dump_topics(void);

/* ---- INFIBCS.C ---- */
void init_agent(void);
void agent_read(INT direction, struct saunam *packet_name);
void agent_write(struct saunam *packet_name, USHORT length, VOID *value);
void agent_transfer_done(void);
void agent_abort(void);
int send_topics(struct saunam *packet_name);
int send_attachment_list(struct saunam *packet_name);
int send_file_info(struct saunam *packet_name, char *path);
int send_file(struct saunam *packet_name, char *path);
int list_by_number(int direction, struct saunam *packet_name);
void list_by_number_cycle(void);
int list_by_date(int direction, struct saunam *packet_name);
void list_by_date_cycle(void);
int send_ad(struct saunam *packet_name, long id);
int send_next_ad(struct saunam *packet_name, char *parameters);
void send_next_ad_cycle(void);
int receive_file(struct saunam *packet_name, USHORT length, VOID *value);
int describe_attachment(struct saunam *packet_name, USHORT length, VOID *value);
int place_bid(struct saunam *packet_name);
int delete_ad(struct saunam *packet_name, long id);
int remove_attachment(struct saunam *packet_name, USHORT length, VOID *value);
int set_keywords(char *keywords);
int send_card_types(void);
int send_rights(void);
int send_reply_app(void);
char *add_item(char *list, char *item);
int card_order(char *order);
int add_ad(struct saunam *packet_name, ClientAd *received);
int modify_ad(struct saunam *packet_name, long id, ClientAd *received);
ClientAd *to_client(AdRecord *ad, ClientAd *sent);
AdRecord *from_client(AdRecord *ad, ClientAd *received);
int download_minutes(long size);
void log_client_action(char *action);

/* ---- ACTVCODE.C ---- */
int check_activation(char *name, char *password);
char *decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count);
#endif
#else
/* INFIB.H: records, variables and functions of InfiBase 9.00 for Worldgroup 3 DOS (INFIB.DLL).
 *
 * Every structure is byte-packed; the number in front of a member is its offset.  The names are ours: they
 * come from the texts of the module (INFIBASE.MSG), its dynapak names and what the code does with a field.
 * An "ad" is one message of the database, whatever the BBS uses it for.
 * Something called `unused...` is given a value by no function of the DLL.
 */
#ifndef INFIB_H
#define INFIB_H

#include "gcspsrv.h"
#include "gme.h"

#define TOPIC_DEPTH    7            /* levels of the topic tree */
#define TOPIC_FLDS     5
#define SUBJECT_SIZE   65
#define PATH_SIZE      80
#define KEYWORDS_SIZE  16
#define PAGE_LINES     18           /* ads on one page of the list */
#define MENU_LINE      800
#define CARD_TYPES     3

/* TopicInfo.access; a topic without a SECR: letter is closed */
#define ACCESS_LIST    1            /* L */
#define ACCESS_READ    2            /* R */
#define ACCESS_REPLY   4            /* Y */
#define ACCESS_ALERT   8            /* A */
#define ACCESS_WRITE   16           /* W */
#define ACCESS_ALL     31

/* AdRecord.flags */
#define AD_EXEMPT      1            /* the clean-up at midnight keeps it */
#define AD_ATTACHMENT  2

/* Session.flags */
#define ALERT_SET      1            /* the user has a record in INFIBUSR.DAT */
#define ALERT_CHANGED  2            /*   and it must be written */
#define FIRST_FIELD    4            /* the field being filled in is also the subject */
#define USING_FORM     8
#define IN_LISTING     16
#define AT_LAST_PAGE   32
#define SEARCHING      64           /* a keyword search is on */
#define TO_OLDER       128          /*   and it goes to older ads */

/* ClientParameters.flags */
#define PARM_AUCTION   2

/* what "sau:keys" answers */
#define MAY_PLACE_ADS  1
#define MAY_REPLY      2

/* file_name_part() */
#define PART_DRIVE     1
#define PART_DIRECTORY 2
#define PART_EXTENSION 4
#define PART_FILE      5            /* name and extension */

typedef struct {                    /* one topic of INFIBASE.MNU, or of the MNU options */
/* 00 */ int key[TOPIC_DEPTH];      /*   its number at each level, 0 below its own */
/* 0e */ char *name;
/* 12 */ int depth;
/* 14 */ int access;
} TopicInfo;

typedef struct {
/* 00 */ char owner[UIDSIZ];        /*   has every kind of access */
/* 1e */ int subject_field[TOPIC_FLDS]; /* fields of the form that make up the subject */
} TopicFields;

typedef struct {                    /* files with the forms to fill in */
/* 00 */ char *entry;
/* 04 */ char *reply;
} TopicForms;

typedef struct {                    /* INFIB.DAT, 167 bytes and the text */
/* 00 */ long id;
/* 04 */ int topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE];
/* 53 */ char author[UIDSIZ];
/* 71 */ USHORT date;
/* 73 */ int flags;
/* 75 */ char attachment[GCMAXFNM];
/* 82 */ USHORT client_date;        /*   set by the client only */
/* 84 */ USHORT client_time;
/* 86 */ int bid;
/* 88 */ char bidder[UIDSIZ];
/* a6 */ char text[1];
} AdRecord;

typedef struct {                    /* INFIBUSR.DAT, 50 bytes: tell this user about new ads */
/* 00 */ char userid[UIDSIZ];
/* 1e */ int level;
/* 20 */ int topic[TOPIC_DEPTH];
/* 2e */ long last_ad;
} AlertRecord;

typedef struct {                    /* INFIBATT.DAT, 115 bytes */
/* 00 */ long ad_id;
/* 04 */ char name[GCMAXFNM];       /*   as the user called it */
/* 11 */ char stored[GCMAXFNM];     /*   as it is on the disk */
/* 1e */ char description[65];
/* 5f */ char unused[20];
} AttachmentRecord;

typedef struct {                    /* highest ad number, in the BBS's generic database */
/* 00 */ char userid[UIDSIZ];
/* 1e */ char module[MNMSIZ];
/* 37 */ long highest_id;
/* 3b */ char unused[100];
} HighestRecord;

typedef struct {
/* 00 */ int topic[TOPIC_DEPTH];
/* 0e */ long id;
} TopicKey;

typedef struct {
/* 00 */ int topic[TOPIC_DEPTH];
/* 0e */ int date;
/* 10 */ long id;
} TopicDateKey;

typedef struct {                    /* vdaptr, one per channel */
/* 000 */ int edit_state;           /*   1: the BBS's editor has the user */
/* 002 */ long position;            /*   of the current ad in INFIB.DAT */
/* 006 */ long page_top;
/* 00a */ long page_next;
/* 00e */ char default_char;
/* 00f */ int level;                /*   depth of the current topic */
/* 011 */ int topic[TOPIC_DEPTH];
/* 01f */ int choices;              /*   topics below the current one */
/* 021 */ int field_number;
/* 023 */ char *prompt;             /*   text of the form in front of the field */
/* 027 */ char *field;
/* 02b */ int field_length;
/* 02d */ int flags;
/* 02f */ char keywords[KEYWORDS_SIZE];
/* 03f */ long reply_ad;
/* 043 */ char reply_to[UIDSIZ];
/* 061 */ AlertRecord alert;
/* 093 */ char card_name[30];
/* 0b1 */ char card_type;
/* 0b2 */ char card_number[20];
/* 0c6 */ char card_expires[5];
/* 0cb */ char mail_work[GMEWRKSZ];
          union {
/* 2d1 */     AdRecord ad;          /*   its text runs into reply_text */
/* 2d1 */     struct message mail;
          } u;
/* 56e */ char reply_text[1];
} Session;

#define SESSION ((Session *)vdaptr)
#define AD      (SESSION->u.ad)
#define MAIL    (SESSION->u.mail)

typedef struct {
/* 00 */ char *name;
/* 04 */ int length;
/* 06 */ int other_length;
/* 08 */ int prefix;
} CardType;

/* ---- client/server ---- */
typedef struct {                    /* one per channel */
/* 00 */ int searching;
/* 02 */ char keywords[KEYWORDS_SIZE];
} ClientState;

typedef struct {                    /* mrqptr, one per request */
/* 00 */ long unused;
/* 04 */ char path[PATH_SIZE];
/* 54 */ USHORT time;
/* 56 */ USHORT date;
/* 58 */ int direction;
/* 5a */ struct saunam name;
} RequestState;

#define REQUEST ((RequestState *)mrqptr)

typedef struct {                    /* answer to "sau:fi", 14 bytes */
/* 00 */ long size;
/* 04 */ short minutes;             /*   to download it */
/* 06 */ double date;
} FileInfo;

typedef struct {                    /* answer to "sau:parms" */
/* 00 */ long flags;
} ClientParameters;

typedef struct {                    /* an ad as the client knows it; the texts are padded with blanks */
/* 00 */ long id;
/* 04 */ short topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE - 1];
/* 52 */ char author[UIDSIZ - 1];
/* 6f */ double date;
/* 77 */ short flags;
/* 79 */ long position;
/* 7d */ char attachment[GCMAXFNM - 1];
/* 89 */ double client_date;
/* 91 */ short bid;
/* 93 */ char bidder[UIDSIZ - 1];
/* b0 */ char text[1];
} ClientAd;

typedef struct {
/* 00 */ char *name;
/* 04 */ char *description;
/* 08 */ char matrix[10][10];
} ActivationRecord;

/* ---- INFIB.C ---- */
#ifndef INFIB_GLOBALS                       /* INFIB.C defines them, and must not see them as extern first */
extern int topic_count;
extern struct module infib_module;
extern int registered;
extern long highest_id;
extern TopicInfo *topics;
extern TopicFields *topic_fields;
extern TopicForms *topic_forms;
extern int module_number;
extern int substate;
extern DFAFILE *ad_db;
extern DFAFILE *alert_db;
extern DFAFILE *attachment_db;
extern int ad_lifetime;
extern int answer_required;
extern int newest_first;
extern int indent_width;
extern int edit_in_form;
extern int ad_charge;
extern int reply_charge;
extern int credit_rate;
extern int allow_attachments;
extern int anonymous;
extern int skip_main_menu;
extern int go_to_text;
extern int autosave;
extern int entry_beep;
extern int allow_form_exit;
extern int prompt_for_reply;
extern int quote_in_reply;
extern int accept_visa;
extern int accept_mastercard;
extern int accept_amex;
extern int unused_option;
extern int auction;
extern char *attachment_path;
extern char *log_file;
extern char *card_charge;
extern char *card_file;
extern char *reply_appid;
extern char *reply_command;
extern HMCVFILE infib_messages;
extern int text_size;
extern char file_path[PATH_SIZE];
extern int transfer_started;
extern char *activation_code;
extern char *data_path;
extern TopicKey search_key;
#endif

void EXPORT init__infib(void);
void prepare_ad_numbers(void);
INT getem_command(void);
void strip_backslash(char *path);
GBOOL module_logon(void);
GBOOL module_input(void);
void main_menu_input(void);
void topic_input(void);
void read_number_input(void);
void scan_input(void);
void download_name_input(void);
void start_download(char *stored);
void reply_question_input(void);
void begin_reply(void);
void reply_form_input(void);
SHORT reply_edited(SHORT result);
void attachment_question_input(void);
void attachment_name_input(void);
void attachment_description_input(void);
void modify_input(void);
SHORT ad_modified(SHORT result);
void delete_input(void);
void card_input(void);
void begin_ad(void);
void ad_form_input(void);
SHORT ad_edited(SHORT result);
void save_ad(void);
void notify_moderators(void);
void prompt_field(void);
int is_subject_field(int topic, int number);
void begin_listing(void);
void listing_input(void);
void list_page(int next);
void previous_page(void);
void prompt_listing(void);
void module_status(void);
void keyword_input(void);
void begin_search(void);
void abort_search(void);
void exempt_input(void);
void help_input(void);
void toggle_alert(void);
INT download_handler(INT code);
INT upload_handler(INT code);
void module_midnight(void);
void module_delete_user(char *userid);
void module_shutdown(void);
void *allocate(unsigned size);
void *allocate_zeroed(unsigned size);
int same_text(char *a, char *b);
int same_start(char *beginning, char *text);
int same_end(char *text, char *ending);
char *copy_filled(char *target, char *source, int size);
char *append_filled(char *target, char *source, int size);
void strip_spaces(char *text);
char *keep_digits(char *text);
char *right_justify(char *text, int width);
char *long_text(long value);
char *unsigned_text(unsigned long value);
char *comma_text(long value);
char *money_text(long cents);
long percentage(long rate, long amount);
char *file_name_part(char *path, int part);
int file_exists(char *path);
void drop_backslash(char *path);
int card_is_valid(char *expires);
int card_number_ok(char *number, int card);
int check_digit_ok(char *number);
int find_card(char *name);

/* ---- INFIBUTL.C ---- */
void load_topic_options(void);
void load_topics(void);
void expand_line_breaks(char *text);
void load_form(char *file, char *text);
int same_topic(int *a, int *b, int count);
int has_keywords(char *keywords, char *text);
void show_subject(void);
void show_ad(int with_subject);
int find_topic(void);
char *topic_name(void);
int count_subtopics(void);
void show_topics(void);
int has_access(int access);
int ad_in_use(void);
void show_error(int message, char *parameter);
void show_message(int to_menu, int message, char *parameter);
void back_to_menu(void);
void blank_fields(char *text);
char *line_feeds_to_returns(char *text);
long next_ad_id(void);
void find_highest_id(void);
void save_highest_id(void);
long oldest_ad(void);
long newest_ad(void);
void save_attachment(long ad_id, char *name, char *stored, char *description);
char *new_attachment_name(long ad_id, char *extension);
void prompt_download(long ad_id);
void delete_attachment(long ad_id, char *name, char *stored);
void log_card_order(char *ad, char type, char *name, char *number, char *expires, char *charge);
void log_action(char *action);
void dump_topics(void);

/* ---- INFIBCS.C ---- */
void init_agent(void);
void agent_read(INT direction, struct saunam *packet_name);
void agent_write(struct saunam *packet_name, USHORT length, VOID *value);
void agent_transfer_done(void);
void agent_abort(void);
int send_topics(struct saunam *packet_name);
int send_attachment_list(struct saunam *packet_name);
int send_file_info(struct saunam *packet_name, char *path);
int send_file(struct saunam *packet_name, char *path);
int list_by_number(int direction, struct saunam *packet_name);
void list_by_number_cycle(void);
int list_by_date(int direction, struct saunam *packet_name);
void list_by_date_cycle(void);
int send_ad(struct saunam *packet_name, long id);
int send_next_ad(struct saunam *packet_name, char *parameters);
void send_next_ad_cycle(void);
int receive_file(struct saunam *packet_name, USHORT length, VOID *value);
int describe_attachment(struct saunam *packet_name, USHORT length, VOID *value);
int place_bid(struct saunam *packet_name);
int delete_ad(struct saunam *packet_name, long id);
int remove_attachment(struct saunam *packet_name, USHORT length, VOID *value);
int set_keywords(char *keywords);
int send_card_types(void);
int send_rights(void);
int send_reply_app(void);
char *add_item(char *list, char *item);
int card_order(char *order);
int add_ad(struct saunam *packet_name, ClientAd *received);
int modify_ad(struct saunam *packet_name, long id, ClientAd *received);
ClientAd *to_client(AdRecord *ad, ClientAd *sent);
AdRecord *from_client(AdRecord *ad, ClientAd *received);
int download_minutes(long size);
void log_client_action(char *action);

/* ---- ACTVCODE.C ---- */
int check_activation(char *name, char *password);
char *decode_activation(ActivationRecord *record, unsigned char *key);
ActivationRecord *find_activation(char *name, ActivationRecord *records, int count);
#endif
#endif
