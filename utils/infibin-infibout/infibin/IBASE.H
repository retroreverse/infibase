/* IBASE.H: records of InfiBase, and the helpers in IBTEXT.C that INFIBIN.C uses.
 *
 * The names are ours. */
#ifndef IBASE_H
#define IBASE_H

#define TOPIC_DEPTH    7            /* levels of the topic tree */
#define UIDSIZ         31           /* a User-ID and the 0 */
#define SUBJECT_SIZE   65
#define LINE_SIZE      120
#define TEXT_SIZE      16384
#define CARD_TYPES     3

/* AdRecord.flags */
#define AD_EXEMPT      1            /* the clean-up at midnight keeps it */
#define AD_ATTACHMENT  2

/* file_type */
#define TYPE_DBASE     1            /* announced, never written */
#define TYPE_ASCII     2

/* file_name_part() */
#define PART_DRIVE     1
#define PART_DIRECTORY 2
#define PART_NAME      3
#define PART_EXTENSION 4
#define PART_FILE      5            /* name and extension */

typedef struct {                    /* INFIB.DAT */
/* 00 */ long id;
/* 04 */ SHORT topic[TOPIC_DEPTH];
/* 12 */ char subject[SUBJECT_SIZE];
/* 53 */ char author[UIDSIZ];
/* 72 */ USHORT date;
/* 74 */ SHORT flags;
/* 76 */ char attachment[13];
/* 83 */ char mark;                 /*   a return: the text begins on a new line */
/* 84 */ char text[TEXT_SIZE+16];
} AdRecord;

typedef struct {                    /* INFIBATT.DAT, 116 bytes */
/* 00 */ long ad_id;
/* 04 */ char name[13];             /*   as the user called it */
/* 11 */ char stored[13];           /*   as it is on the disk */
/* 1e */ char description[65];
/* 5f */ char unused[20];
} AttachmentRecord;

typedef struct {
/* 00 */ char *name;
/* 04 */ int length;
/* 08 */ int other_length;
/* 0c */ int prefix;
} CardType;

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

#endif
